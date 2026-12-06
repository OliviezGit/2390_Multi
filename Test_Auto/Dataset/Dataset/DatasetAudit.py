"""Read-only validation of the nominal BMSD v2 dataset against MATCH FDS regions."""
import hashlib
from pathlib import Path
import struct
import zlib

from MATCH.HexParser import read_hex

BLOCK_SIZE = 4096
HEADER_SIZE = 96


def audit_dataset(path, discovery):
    """Check the wire layout and paired identity without connecting to the ECU."""
    report, _ = audited_blocks(path, discovery)
    return report


def audited_blocks(path, discovery):
    """Return audit evidence and the exact sector bytes validated by the audit."""
    if discovery['status'] != 'ARTIFACT_EVIDENCE_ONLY':
        raise ValueError('Dataset audit requires clean native MATCH artifact evidence')
    apps = sorted(discovery['applications'], key=lambda app: app['flash_slot'])
    if len(apps) != 2:
        raise ValueError('The current BMSD v2 paired format requires two applications')

    path = Path(path)
    digest = hashlib.sha256(path.read_bytes()).hexdigest()
    image, entry = read_hex(path)
    if hashlib.sha256(path.read_bytes()).hexdigest() != digest:
        raise ValueError('Dataset HEX changed during audit')
    if entry is not None:
        raise ValueError('Unexpected entry point in Dataset HEX')

    records = []
    sectors = []
    accepted_bytes = 0
    pair_input = bytearray()
    for owner, app in enumerate(apps):
        region = discovery['flash_regions'][app['candidate_fds']]
        start, end = region['start'], region['end']
        addresses = sorted(address for address in image if start <= address < end)
        size = len(addresses)
        if size not in (BLOCK_SIZE, end - start) or addresses != list(range(start, start + size)):
            raise ValueError(f"{app['name']}: incomplete or sparse Dataset block")
        accepted_bytes += size
        raw = bytes(image[address] for address in addresses)
        sectors.append(raw)
        block = raw[:BLOCK_SIZE]
        crc, magic, version, block_owner, count, revision = struct.unpack_from('<I4s4I', block)
        if crc != zlib.crc32(block[4:]):
            raise ValueError(f"{app['name']}: invalid Dataset CRC")
        if (magic, version, block_owner) != (b'BMSD', 2, owner):
            raise ValueError(f"{app['name']}: unexpected BMSD format or owner")
        payload_end = HEADER_SIZE + 4 * count
        compatibility, reserved = struct.unpack_from('<2I', block, 88)
        if not (0 < count and payload_end <= BLOCK_SIZE and revision and compatibility):
            raise ValueError(f"{app['name']}: invalid Dataset count, revision or compatibility")
        if reserved or any(raw[payload_end:]):
            raise ValueError(f"{app['name']}: nonzero Dataset padding")
        if owner == 0:
            pair_input.extend(b'BMSD-v2\0' + struct.pack('<2I', revision, compatibility))
        elif (revision, compatibility) != (records[0]['revision'], records[0]['compatibility_id']):
            raise ValueError('Dataset applications disagree on revision or compatibility')
        schema = block[24:56]
        pair_input.extend(schema)
        pair_input.extend(block[HEADER_SIZE:payload_end])
        records.append(dict(application=app['name'], fds=app['candidate_fds'], start=start,
                            owner=owner, slots=count, revision=revision, compatibility_id=compatibility,
                            crc32=f'{crc:08x}', schema_sha256=schema.hex(), pair_sha256=block[56:88].hex()))

    if accepted_bytes != len(image):
        raise ValueError('Dataset contains bytes outside the selected FDS regions')
    pair = hashlib.sha256(pair_input).hexdigest()
    if any(record['pair_sha256'] != pair for record in records):
        raise ValueError('Dataset pair SHA256 does not match the two payloads')
    report = dict(status='DATASET_ARTIFACT_EVIDENCE_ONLY', target=discovery['target'],
                  dataset=str(path.resolve()), dataset_sha256=digest,
                  applications=records, hardware_allowed=False)
    return report, tuple(sectors)

