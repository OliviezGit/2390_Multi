"""Read native extended MATCH MAP files without touching hardware."""
import argparse
import hashlib
import json
from pathlib import Path
import re

ECU_TYPES = frozenset('TTC2038 TTC2310 TTC2380 TTC2385 TTC2390 TTC2740 TTC2785'.split())
PACKAGE = re.compile(r'cenTtc2xxx[/\\]Hw[/\\](V_\d+_\d+)[/\\](ttc\d+)[/\\]dist[/\\]', re.I)
ROW = re.compile(r'^([\w*]+)\s+(0x[\da-f]+)\s+(0x[\da-f]+)\s+(0x[\da-f]+)\s+(0x[\da-f]+)(?:\s+(.*))?$', re.I)
LOAD = re.compile(r'^LOAD\s+.*[/\\]APP_([\w]+)\.lib\s*$', re.M)
SYMBOL = re.compile(r'^0x[\da-f]+\s+0x[\da-f]+\s+\d+\s+\w\s+\S+\s+(\S+)\s+(\S+).*[/\\]APP_([\w]+)\.lib\s*$', re.I)


def inspect_map(path, expected_ecu=None):
    """Return observed link evidence, not an authorized FLASH manifest."""
    path = Path(path)
    raw = path.read_bytes()
    text = raw.decode('utf-8-sig', errors='strict')
    lines = text.splitlines()
    packages = {(v.upper(), ecu.upper()) for v, ecu in PACKAGE.findall(text)}
    if len(packages) != 1:
        raise ValueError('Missing or ambiguous target/package in MAP')
    version, ecu = next(iter(packages))
    if ecu not in ECU_TYPES or (expected_ecu and ecu != expected_ecu.upper()):
        raise ValueError('Unknown or conflicting ECU_TYPE')
    if lines.count('Memory Configuration') != 1 or lines.count('List of aliases') != 1:
        raise ValueError('Unsupported or ambiguous MAP format')
    start = lines.index('Memory Configuration')
    stop = lines.index('List of aliases')
    if stop <= start:
        raise ValueError('Invalid memory table')
    regions = {}
    for line in lines[start+1:stop]:
        if not line.strip() or line.startswith('Name '):
            continue
        m = ROW.fullmatch(line.strip())
        if not m:
            raise ValueError('Unrecognized memory table row')
        name, origin, length, used, free, attrs = m.groups()
        origin, length, used, free = map(lambda x: int(x, 16), (origin, length, used, free))
        if name in regions:
            raise ValueError('Duplicate region: ' + name)
        regions[name] = dict(start=origin, end=origin+length, size=length, used=used, attributes=attrs or '')
    banks = {k: v for k,v in regions.items() if re.fullmatch(r'pflash\d+', k) and v['size']}
    if not banks or any(not 0 <= v['start'] < v['end'] <= 2**32 for v in banks.values()):
        raise ValueError('Missing or invalid PFLASH banks')
    ordered = sorted(banks.values(), key=lambda v: v['start'])
    if any(a['end'] > b['start'] for a,b in zip(ordered, ordered[1:])):
        raise ValueError('Overlapping PFLASH banks')
    flash = {}
    excluded = []
    for name, region in regions.items():
        if not name.startswith('pflash_'):
            continue
        if region['size'] and any(b['start'] <= region['start'] < region['end'] <= b['end'] for b in banks.values()):
            flash[name] = region
        else:
            excluded.append(name)
    linked = set(LOAD.findall(text))
    if not linked:
        raise ValueError('No linked application libraries')
    placements = {app: set() for app in linked}
    for line in lines:
        m = SYMBOL.match(line)
        if not m:
            continue
        region, section, app = m.groups()
        if app in placements and section == '.APPTASK_'+app+'.text' and re.fullmatch(r'pflash_app\d+', region):
            placements[app].add(region)
    apps = []
    for app, found in sorted(placements.items()):
        if len(found) != 1:
            raise ValueError('Missing or ambiguous PFLASH placement: ' + app)
        region = next(iter(found))
        if region not in flash:
            raise ValueError('Application outside available PFLASH: ' + app)
        slot = int(region.removeprefix('pflash_app'))
        apps.append(dict(name=app, flash_region=region, flash_slot=slot,
                         candidate_fds='pflash_fds'+str(slot) if 'pflash_fds'+str(slot) in flash else None))
    return dict(status='MAP_EVIDENCE_ONLY', target=ecu, hardware_package=version,
                expected_ecu=expected_ecu, map_sha256=hashlib.sha256(raw).hexdigest(),
                banks=banks, flash_regions=flash, excluded_flash_regions=sorted(excluded),
                applications=apps, hardware_allowed=False)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('map', type=Path)
    parser.add_argument('--ecu-type', choices=sorted(ECU_TYPES))
    args = parser.parse_args()
    try:
        print(json.dumps(inspect_map(args.map, args.ecu_type), indent=2))
    except (OSError, ValueError) as exc:
        print(json.dumps(dict(status='BLOCKED', reason=str(exc), hardware_allowed=False)))
        return 2
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
