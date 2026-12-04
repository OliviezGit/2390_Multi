"""Read-only inspection of a native MATCH MAP/ELF/HEX artifact set."""
import hashlib
from pathlib import Path
import struct
import re

from .MapParser import inspect_map
from .HexParser import read_hex
from .TaskCfg import verify_taskcfg
from .Apdb import verify_apdb


def inspect_elf(path):
    """Read ELF32 little-endian TriCore headers and file-backed load segments."""
    raw = Path(path).read_bytes()
    if len(raw) < 52 or raw[:7] != b'\x7fELF\x01\x01\x01':
        raise ValueError('Expected ELF32 little-endian version 1')
    typ, machine, version, entry, phoff, shoff, flags, ehsize, phsize, phnum, shsize, shnum, shstr = struct.unpack_from('<HHIIIIIHHHHHH', raw, 16)
    if (typ, machine, version, ehsize, phsize, shsize) != (2, 44, 1, 52, 32, 40):
        raise ValueError('Expected TriCore executable with standard ELF32 headers')
    if not (0 < phnum and 0 < shnum and 0 < shstr < shnum and phoff >= 52 and shoff >= 52 and phoff+phnum*phsize <= len(raw) and shoff+shnum*shsize <= len(raw)):
        raise ValueError('Invalid ELF table bounds')
    sections = [struct.unpack_from('<10I', raw, shoff+i*shsize) for i in range(shnum)]
    names = sections[shstr]
    if names[1] != 3 or names[4]+names[5] > len(raw):
        raise ValueError('Invalid ELF section name table')
    strings = raw[names[4]:names[4]+names[5]]
    apps = {}
    for name, kind, attrs, addr, off, size, *_ in sections:
        end = strings.find(b'\0', name)
        if end < 0:
            raise ValueError('Invalid ELF section name')
        label = strings[name:end].decode('ascii')
        match = re.fullmatch(r'\.APPTASK_(\w+)\.text', label)
        if match and size:
            app = match.group(1)
            if app in apps or kind != 1 or attrs & 6 != 6 or off+size > len(raw) or addr+size > 2**32:
                raise ValueError('Invalid or ambiguous ELF app text: '+app)
            apps[app] = {'start':addr,'end':addr+size,'size':size}
    segments = []
    for i in range(phnum):
        kind, off, virt, phys, filesz, memsz, perms, align = struct.unpack_from('<8I',raw,phoff+i*phsize)
        if kind != 1 or not filesz:
            continue
        if filesz > memsz or off+filesz > len(raw) or phys+filesz > 2**32:
            raise ValueError('Invalid ELF load segment')
        segments.append((phys,raw[off:off+filesz]))
    segments.sort(key=lambda x:x[0])
    if not segments or any(a+len(data)>b for (a,data),(b,_) in zip(segments,segments[1:])):
        raise ValueError('Missing or overlapping file-backed ELF load segments')
    return {'entry':entry,'machine':'TriCore','apps':apps,'segments':segments,'sha256':hashlib.sha256(raw).hexdigest()}


def inspect_artifacts(directory, expected_ecu=None):
    """Require exactly one complete same-stem artifact set. Never authorize hardware."""
    root = Path(directory).resolve()
    if not root.is_dir():
        raise ValueError('Artifact directory not found')
    maps = sorted(p for p in root.iterdir() if p.is_file() and p.suffix.lower()=='.map')
    if len(maps)!=1:
        raise ValueError('Select a directory with exactly one hardware MAP')
    mp = maps[0]
    elf_path, hex_path = mp.with_suffix('.elf'), mp.with_suffix('.hex')
    report = inspect_map(mp, expected_ecu)
    elf = inspect_elf(elf_path)
    raw_hex = hex_path.read_bytes()
    image, _ = read_hex(hex_path)
    if set(elf['apps']) != {a['name'] for a in report['applications']}:
        raise ValueError('MAP/ELF application set mismatch')
    for app in report['applications']:
        section = elf['apps'][app['name']]
        region = report['flash_regions'][app['flash_region']]
        if not region['start'] <= section['start'] < section['end'] <= region['end']:
            raise ValueError('MAP/ELF placement mismatch: '+app['name'])
        app['elf_text'] = section
    banks = list(report['banks'].values())
    def contained(address, size=1):
        return any(b['start'] <= address and address+size <= b['end'] for b in banks)
    if not contained(elf['entry']) or any(not contained(a,len(data)) for a,data in elf['segments']):
        raise ValueError('ELF load address outside MAP PFLASH')
    outside = sum(not contained(a) for a in image)
    fds = {k:sum(r['start']<=a<r['end'] for a in image) for k,r in report['flash_regions'].items() if re.fullmatch(r'pflash_fds\d+',k)}
    taskcfg = [r for k,r in report['flash_regions'].items() if re.fullmatch(r'pflash_taskcfg\d+',k)]
    taskcfg_crc, verified_crc_addresses = verify_taskcfg(image, report['flash_regions'])
    missing = changed = taskcfg_changed = explained = compared = 0
    for start,data in elf['segments']:
        for i,value in enumerate(data):
            a = start+i
            if a not in image:
                missing += 1
            else:
                compared += 1
                if image[a]!=value:
                    changed += 1
                    explained += a in verified_crc_addresses
                    taskcfg_changed += any(r['start']<=a<r['start']+4 for r in taskcfg)
    reasons = []
    try:
        apdb = verify_apdb(image, report['flash_regions'], report['target'])
    except (ValueError, KeyError) as exc:
        apdb = {'status':'REVIEW','reason':str(exc),'hardware_allowed':False}
        reasons.append('APDB: '+str(exc))
    if outside: reasons.append('HEX outside MAP PFLASH')
    if any(fds.values()): reasons.append('HEX contains FDS data; not a verified MSW-only image')
    if missing: reasons.append('HEX lacks file-backed ELF bytes')
    if not taskcfg_crc or any(r['status'] != 'PASS' for r in taskcfg_crc.values()):
        reasons.append('Missing or invalid TASKCFG CRC evidence')
    if changed != explained: reasons.append('Unexplained ELF/HEX differences')
    report.update(status='REVIEW' if reasons else 'ARTIFACT_EVIDENCE_ONLY',
                  artifacts={'map':mp.name,'elf':elf_path.name,'hex':hex_path.name,'elf_sha256':elf['sha256'],'hex_sha256':hashlib.sha256(raw_hex).hexdigest()},
                  elf_entry=elf['entry'],elf_machine=elf['machine'],hex_bytes=len(image),hex_outside_pflash=outside,hex_fds_bytes=fds,
                  taskcfg_crc=taskcfg_crc, apdb=apdb,
                  elf_hex={'explained_taskcfg_crc_bytes':explained,'unexplained_bytes':changed-explained,'compared':compared,'missing':missing,'different':changed,'different_first_four_taskcfg_bytes':taskcfg_changed,'hex_only_bytes':len(image)-compared},
                  review_reasons=reasons,hardware_allowed=False)
    return report
