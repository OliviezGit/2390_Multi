"""TTC2038 Intel HEX and native APDB validation for bench tests."""
import hashlib
import os
from pathlib import Path
import struct
import tempfile
import zlib

APPS = ('App01', 'App02')
FORMAT = 2
HEADER = 96
BLOCK_SIZE = 0x1000


# End addresses are exclusive. Source: BSP V_01_04/BspMemoryFlashApp.ld,
# BspMemory.ld and main_cen_ttc2xxx_hw.mk (TTC2038).
FDS = ((0x801FC000, 0x80200000), (0x804FC000, 0x80500000))
DST_RANGES = tuple((start, start + BLOCK_SIZE) for start, _ in FDS)
MSW = ((0x80060000, 0x801FC000), (0x80300000, 0x804FC000))
TASKCFG = ((0x801F8000, 0x801FC000), (0x804F8000, 0x804FC000))
APDB = (0x80060000, 0x80064000)


def in_ranges(address, ranges):
    return any(start <= address < end for start, end in ranges)


def read_hex(path):
    """Read Intel HEX, rejecting overlaps, bad checksums and malformed records."""
    data, entry, base, eof = {}, None, 0, False
    with Path(path).open(encoding='ascii') as stream:
        for number, line in enumerate(stream, 1):
            line = line.strip()
            if not line:
                continue
            try:
                if eof or not line.startswith(':') or any(c not in '0123456789abcdefABCDEF' for c in line[1:]):
                    raise ValueError('unexpected record or character')
                rec = bytes.fromhex(line[1:])
                if len(rec) < 5 or len(rec) != rec[0] + 5 or sum(rec) & 255:
                    raise ValueError('invalid length/checksum')
                count, offset, kind = rec[0], int.from_bytes(rec[1:3], 'big'), rec[3]
                payload = rec[4:-1]
                if kind == 0:
                    if not count or offset + count > 0x10000 or base + offset + count > 0x100000000:
                        raise ValueError('invalid data address/length')
                    for i, byte in enumerate(payload):
                        address = base + offset + i
                        if address in data:
                            raise ValueError(f'duplicate address 0x{address:08X}')
                        data[address] = byte
                elif kind == 1 and count == 0 and offset == 0:
                    eof = True
                elif kind in (2, 4) and count == 2 and offset == 0:
                    base = int.from_bytes(payload, 'big') << (4 if kind == 2 else 16)
                elif kind in (3, 5) and count == 4 and offset == 0 and entry is None:
                    entry = (kind, payload)
                else:
                    raise ValueError(f'unsupported or malformed record {kind:02X}')
            except ValueError as exc:
                raise ValueError(f'{path}:{number}: {exc}') from exc
    if not eof or not data:
        raise ValueError(f'{path}: missing EOF or data')
    return data, entry


def record(kind, offset, payload):
    raw = bytes([len(payload)]) + offset.to_bytes(2, 'big') + bytes([kind]) + payload
    return ':' + (raw + bytes([-sum(raw) & 255])).hex().upper()


def encode_hex(data, entry=None):
    """Write sparse linear addresses in records of up to 32 bytes, one EOF."""
    addresses = sorted(data)
    lines, i, high = [], 0, None
    while i < len(addresses):
        start = addresses[i]
        if start >> 16 != high:
            high = start >> 16
            lines.append(record(4, 0, high.to_bytes(2, 'big')))
        block = bytearray([data[start]])
        i += 1
        while (i < len(addresses) and len(block) < 32
               and addresses[i] == start + len(block) and addresses[i] >> 16 == high):
            block.append(data[addresses[i]])
            i += 1
        lines.append(record(0, start & 0xFFFF, block))
    if entry is not None:
        lines.append(record(entry[0], 0, entry[1]))
    lines.append(record(1, 0, b''))
    return '\n'.join(lines) + '\n'


def require_ranges(data, ranges, name):
    for address in data:
        if not in_ranges(address, ranges):
            raise ValueError(f'{name}: address 0x{address:08X} outside allowed ranges')


def validate_msw(data):
    require_ranges(data, MSW, 'MSW')
    # Native make fills both complete TaskCfg sectors and generates their CRCs.
    for start, end in TASKCFG:
        if any(address not in data for address in range(start, end)):
            raise ValueError(f'MSW: incomplete TaskCfg at 0x{start:08X}')
    if any(address not in data for address in range(APDB[0], APDB[0] + 4)):
        raise ValueError('MSW: APDB start missing')
    for start, end in ((APDB[1], TASKCFG[0][0]), (MSW[1][0], TASKCFG[1][0])):
        if not any(start <= address < end for address in data):
            raise ValueError(f'MSW: application data missing at bank 0x{start:08X}')


def _apdb_varint(data, offset):
    """Bounded unsigned protobuf-style varint, rejecting truncated input."""
    value = 0
    for shift in range(0, 70, 7):
        if offset >= len(data):
            raise ValueError('APDB: truncated varint')
        byte = data[offset]
        offset += 1
        if shift == 63 and byte > 1:
            raise ValueError('APDB: varint overflow')
        value |= (byte & 127) << shift
        if byte < 128:
            return value, offset
    raise ValueError('APDB: varint overflow')


def _apdb_fields(data):
    """Decode bounded wire fields without a vendor-format dependency."""
    offset = 0
    while offset < len(data):
        tag, offset = _apdb_varint(data, offset)
        number, wire = tag >> 3, tag & 7
        if not 0 < number < (1 << 29):
            raise ValueError('APDB: invalid field number')
        if wire == 0:
            value, offset = _apdb_varint(data, offset)
        elif wire in (1, 2, 5):
            if wire == 2:
                length, offset = _apdb_varint(data, offset)
            else:
                length = 8 if wire == 1 else 4
            if length > len(data) - offset:
                raise ValueError('APDB: truncated field')
            value = data[offset:offset + length]
            offset += length
        else:
            raise ValueError('APDB: unsupported wire type')
        yield number, wire, value


def validate_apdb_code_crc(data):
    """Audit the TTC2038 AddAPDB 5.1.0.31373 format observed on the bench.

    Validate the observed message SHA-256, two code range descriptors, CRC32
    (zero-filled holes), and exclusion of APDB, TaskCfg and FDS. Reject unknown
    layouts. This is not a vendor APDB signature/header CRC, TaskCfg CRC,
    bootloader erase-policy, or hardware qualification.
    """
    validate_msw(data)
    start, end = APDB
    if any(a not in data for a in range(start, start + 44)):
        raise ValueError('APDB: incomplete observed header')
    header = bytes(data[a] for a in range(start, start + 44))
    length = int.from_bytes(header[8:12], 'little')
    if header[4:8] != bytes(4) or not 0 < length <= end - start - 44:
        raise ValueError('APDB: unrecognized envelope')
    if any(a not in data for a in range(start + 44, start + 44 + length)):
        raise ValueError('APDB: incomplete message')
    payload = bytes(data[a] for a in range(start + 44, start + 44 + length))
    if hashlib.sha256(payload).digest() != header[12:44]:
        raise ValueError('APDB: message SHA256 mismatch')
    ranges = []
    for field, wire, value in _apdb_fields(payload):
        if field != 9:
            continue
        if wire != 2:
            raise ValueError('APDB: unknown CRC descriptor encoding')
        fields = list(_apdb_fields(value))
        if (len(fields) != 3 or {n for n, _, _ in fields} != {1, 2, 3}
                or any(w != 0 or not 0 <= v <= 0xffffffff for _, w, v in fields)):
            raise ValueError('APDB: unknown CRC descriptor layout')
        values = {n: v for n, _, v in fields}
        ranges.append((values[1], values[2], values[3]))
    ranges.sort()
    code = ((APDB[1], TASKCFG[0][0]), (MSW[1][0], TASKCFG[1][0]))
    if len(ranges) != len(code):
        raise ValueError('APDB: expected two code CRC descriptors')
    for (address, length, expected), (lo, hi) in zip(ranges, code):
        if address != lo or not 0 < length <= hi - lo:
            raise ValueError('APDB: CRC range outside code (APDB/TaskCfg/FDS overlap)')
        calculated = zlib.crc32(bytes(data.get(a, 0) for a in range(address, address + length)))
        if calculated != expected:
            raise ValueError(f'APDB: code CRC mismatch at 0x{address:08X}')
    covered = tuple((address, address + length) for address, length, _ in ranges)
    if any(not in_ranges(a, covered + (APDB,) + TASKCFG) for a in data):
        raise ValueError('APDB: MSW code byte outside declared CRC ranges')
    return ranges


def write_hex(path, data, entry=None):
    """Write and verify a temporary file before replacing the destination."""
    path = Path(path)
    path.parent.mkdir(parents=True, exist_ok=True)
    temp = None
    try:
        with tempfile.NamedTemporaryFile(mode='w', encoding='ascii', newline='\n', dir=path.parent, delete=False) as stream:
            temp = Path(stream.name)
            stream.write(encode_hex(data, entry))
        if read_hex(temp) != (data, entry):
            raise ValueError('HEX round-trip mismatch')
        os.replace(temp, path)
    finally:
        if temp is not None:
            temp.unlink(missing_ok=True)

