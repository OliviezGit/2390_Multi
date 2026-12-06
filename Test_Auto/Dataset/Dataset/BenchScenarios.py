"""Offline fixtures for a subset of the reference BMSD v2 bench matrix."""
import hashlib
from pathlib import Path
import re
import struct
import zlib

from Dataset.DatasetAudit import BLOCK_SIZE, HEADER_SIZE, audited_blocks
from MATCH.HexParser import read_hex


def _with_crc(sector):
    struct.pack_into('<I', sector, 0, zlib.crc32(sector[4:BLOCK_SIZE]))
    return bytes(sector)


def _empty_sectors(path, applications, regions):
    """Require the native, fully programmed zero image for the selected FDS."""
    image, entry = read_hex(path)
    declared = set()
    for name, region in regions.items():
        if re.fullmatch(r'pflash_fds\d+', name):
            declared.update(range(region['start'], region['end']))
    if entry is not None or not declared.issuperset(image) or any(image.values()):
        raise ValueError('Native empty FDS contains data outside declared FDS or nonzero bytes')
    sectors = []
    for app in applications:
        region = regions[app['fds']]
        start, end = region['start'], region['end']
        if end - start < BLOCK_SIZE or any(image.get(a) != 0 for a in range(start, end)):
            raise ValueError(f"{app['application']}: native empty FDS does not cover the zeroed sector")
        sectors.append(bytes(end - start))
    return tuple(sectors)


def scenarios(applications, nominal, empty):
    """Yield the fixture bytes in owner order and TTC2038 reference expectations."""
    def case(name, sectors, statuses=(1, 1), sync=1):
        first, second = statuses
        # The reference consumer only reads following a valid publication.
        effective = (first, second if first == 1 else 0)
        sync = sync if effective == (1, 1) else 0
        return name, tuple(sectors), dict(local_status=effective, synchronization=sync,
                                          ready=effective == (1, 1) and sync == 1)

    yield case('nominal_excel', nominal)
    for owner, app in enumerate(applications):
        for kind, offset, status in (
            ('crc', HEADER_SIZE, 4), ('schema', 24, 5), ('compat_id', 88, 5),
            ('blank', None, 2),
        ):
            sectors = list(nominal)
            if offset is None:
                sectors[owner] = empty[owner]
            else:
                sector = bytearray(sectors[owner])
                if kind == 'compat_id':
                    ident = app['compatibility_id']
                    struct.pack_into('<I', sector, offset, ident % 0xffffffff + 1)
                else:
                    sector[offset] ^= 1
                sectors[owner] = bytes(sector) if kind == 'crc' else _with_crc(sector)
            statuses = [1, 1]
            statuses[owner] = status
            yield case(f"{app['application']}_{kind}", sectors, statuses)
    yield case('both_blank_blank', empty, (2, 2))

    revision = applications[0]['revision']
    next_revision = revision + 1 if revision < 0xffffffff else revision - 1
    pair = hashlib.sha256(b'BMSD-v2\0' + struct.pack(
        '<II', next_revision, applications[0]['compatibility_id']))
    for app, sector in zip(applications, nominal):
        pair.update(sector[24:56])
        pair.update(sector[HEADER_SIZE:HEADER_SIZE + 4 * app['slots']])
    for owner, name in enumerate(('revision_mismatch_reverse', 'revision_mismatch')):
        sectors = list(nominal)
        sector = bytearray(sectors[owner])
        struct.pack_into('<I', sector, 20, next_revision)
        sector[56:88] = pair.digest()
        sectors[owner] = _with_crc(sector)
        yield case(name, sectors, sync=4)

    different = bytearray(nominal[1])
    different[87] ^= 1
    yield case('pair_mismatch_same_revision', (nominal[0], _with_crc(different)), sync=4)


def plan_bench_scenarios(path, discovery):
    """Describe fixtures without exporting programming files or contacting a bench."""
    report, nominal = audited_blocks(path, discovery)
    root = Path(discovery['project_root'])
    empty_path = (root / 'C0_C/env/cenTtc2xxx/Hw/_fds_empty_hex'
                  / f"{report['target'].lower()}_emptyfds.hex")
    applications = report['applications']
    empty = _empty_sectors(empty_path, applications, discovery['flash_regions'])
    report['status'] = 'BENCH_SCENARIOS_OFFLINE'
    report['empty_fds_reference'] = empty_path.relative_to(root).as_posix()
    report['cases'] = [
        dict(name=name, status='NOT_TESTED', expected_ttc2038=expected, sectors=[
            dict(application=app['application'], start=app['start'], size=len(sector),
                 sha256=hashlib.sha256(sector).hexdigest())
            for app, sector in zip(applications, sectors)
        ])
        for name, sectors, expected in scenarios(applications, nominal, empty)
    ]
    return report
