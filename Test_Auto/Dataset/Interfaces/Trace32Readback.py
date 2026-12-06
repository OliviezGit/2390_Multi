"""Read native SCU_CHIPID and compare an audited MSW to target PFLASH.

No commands, resets, core selection, FLASH writes or FDS access.
Chip geometry and MSW equality are evidence, not ECU product identity.
"""
import argparse
import hashlib
import json
from pathlib import Path
import re

from Interfaces.Trace32Probe import probe
from MATCH.ArtifactInspection import inspect_artifacts
from MATCH.HexParser import read_hex

# Native tc36x/tc39x CMM ReadChipId and FLASH Declaration, V_01_04.
FLASH_MIB = {'TTC2038': {4:2, 6:3, 7:4}, 'TTC2390': {12:10, 13:12, 15:16}}


def decode_integer(raw):
    """Decode numeric RCL results without silently substituting zero."""
    if type(raw) is int:
        return raw
    if isinstance(raw, str):
        value = raw.strip()
        if value.endswith('.'):
            return int(value[:-1], 10)
        if value.lower().endswith('h'):
            return int(value[:-1], 16)
        return int(value, 0)
    raise ValueError('Invalid RCL integer: '+repr(raw))


def read_chip(dbg):
    """Read the exact SFR used by both native MATCH flash scripts."""
    raw = decode_integer(dbg.fnc('Data.Long(D:0xF0036140)'))
    if not 0 < raw < 0xFFFFFFFF:
        raise ValueError('Invalid SCU_CHIPID')
    return {'scu_chipid':f'0x{raw:08X}', 'chrev':raw & 0x3F,
            'fsize':(raw >> 24) & 0xF}


def runs(data):
    """Yield half-open contiguous ranges; never fill HEX holes."""
    addresses = sorted(data)
    if not addresses:
        return
    lo = prev = addresses[0]
    for address in addresses[1:]:
        if address != prev+1:
            yield lo, prev+1
            lo = address
        prev = address
    yield lo, prev+1


def prepare(directory):
    """Require a coherent, APDB/TASKCFG-audited MSW-only artifact set."""
    root = Path(directory).resolve()
    audit = inspect_artifacts(root)
    if audit['status'] != 'ARTIFACT_EVIDENCE_ONLY':
        raise ValueError('Artifact audit not clean: '+str(audit.get('review_reasons')))
    path = root/audit['artifacts']['hex']
    expected_hash = audit['artifacts']['hex_sha256']
    def digest():
        return hashlib.sha256(path.read_bytes()).hexdigest()
    if digest() != expected_hash:
        raise ValueError('HEX changed since artifact audit')
    image, _ = read_hex(path)
    if digest() != expected_hash:
        raise ValueError('HEX changed during parsing')
    return audit, image


def validate_ranges(audit, image, chip):
    """Check all reads against native PFLASH size and exclude all FDS."""
    target = audit['target']
    banks = list(audit['banks'].values())
    size = sum(b['end']-b['start'] for b in banks)
    mib = FLASH_MIB.get(target, {}).get(chip['fsize'])
    if mib is None or size != mib*1024*1024:
        raise ValueError('Silicon FSIZE incompatible with reference MAP PFLASH')
    fds = [r for k,r in audit['flash_regions'].items()
           if re.fullmatch(r'pflash_fds\d+',k)]
    if not fds or not image:
        raise ValueError('Missing FDS exclusion or MSW bytes')
    for lo,hi in runs(image):
        if not 0x80000000 <= lo < hi <= 0x81000000:
            raise ValueError('Read outside cached PFLASH address window')
        if not any(b['start']<=lo<hi<=b['end'] for b in banks):
            # A contiguous run may cross adjacent banks; individual chunks
            # are not permitted to cross such boundaries in this version.
            raise ValueError('MSW range outside a single reference PFLASH bank')
        if any(lo<r['end'] and r['start']<hi for r in fds):
            raise ValueError('MSW read overlaps FDS')
    return mib


def check_state(dbg):
    result = probe(dbg)
    if result['status'] != 'TRACE32_STATUS_EVIDENCE_ONLY':
        raise RuntimeError(result['reason'])
    return result['observations']


def verify(dbg, audit=None, image=None):
    """Report partial evidence; never authorize target changes."""
    report = dict(status='BLOCKED', physical_identity='NOT_VERIFIED',
                  hardware_allowed=False, bytes_compared=0)
    try:
        report['before'] = check_state(dbg)
        chip = report['silicon'] = read_chip(dbg)
        if audit is not None:
            report['reference_target'] = audit['target']
            report['reference_hex_sha256'] = audit['artifacts']['hex_sha256']
            report['pflash_mib'] = validate_ranges(audit,image,chip)
            for lo,hi in runs(image):
                for a in range(lo,hi,4096):
                    length = min(4096,hi-a)
                    if report['bytes_compared'] % 65536 == 0:
                        check_state(dbg)
                    actual = bytes(dbg.memory.read(dbg.address.from_string(
                        f'D:0x{a+0x20000000:08X}'),length=length))
                    if len(actual)!=length:
                        raise RuntimeError(f'Short FLASH read at {a:#010x}')
                    expected = bytes(image[i] for i in range(a,a+length))
                    if actual != expected:
                        offset = next(i for i,(x,y) in enumerate(zip(actual,expected)) if x!=y)
                        report['first_mismatch'] = dict(address=f'0x{a+offset:08X}',
                            actual=f'0x{actual[offset]:02X}',expected=f'0x{expected[offset]:02X}')
                        report['bytes_compared'] += offset
                        raise RuntimeError('MSW readback mismatch')
                    report['bytes_compared'] += length
        report['after'] = check_state(dbg)
        if read_chip(dbg) != chip:
            raise RuntimeError('Silicon observation changed')
        report['status'] = 'SILICON_EVIDENCE_ONLY' if audit is None else 'MSW_READBACK_EVIDENCE_ONLY'
        report['reason'] = 'Product identity and hardware qualification remain unresolved'
    except Exception as exc:
        report['reason'] = str(exc) or type(exc).__name__
    return report


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    modes = parser.add_mutually_exclusive_group(required=True)
    modes.add_argument('--silicon',action='store_true')
    modes.add_argument('--artifacts',type=Path)
    parser.add_argument('--port',type=int,default=20000)
    parser.add_argument('--protocol',choices=('TCP','UDP'),default='TCP')
    args = parser.parse_args(argv)
    if not 1<=args.port<=65535:
        parser.error('Invalid RCL port')
    try:
        audit,image = prepare(args.artifacts) if args.artifacts else (None,None)
        import lauterbach.trace32.rcl as t32
        dbg=t32.connect(node='127.0.0.1',port=args.port,protocol=args.protocol)
        report=verify(dbg,audit,image)
    except Exception as exc:
        report=dict(status='BLOCKED',physical_identity='NOT_VERIFIED',hardware_allowed=False,
                    reason=str(exc) or type(exc).__name__)
    print(json.dumps(report,indent=2))
    return 2 if report['status']=='BLOCKED' else 0


if __name__=='__main__':
    raise SystemExit(main())
