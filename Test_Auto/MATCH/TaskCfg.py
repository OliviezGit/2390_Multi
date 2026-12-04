"""Verify the native MATCH SREC little-endian TASKLIST CRC32 offline."""
import re
import zlib


def verify_taskcfg(image, flash_regions):
    """Return each TASKCFG CRC result and byte addresses explained by valid CRCs.

    MATCH fills the tasklist, computes CRC32 over bytes after the four-byte
    CRC field through the end of the tasklist, and stores it little-endian.
    Require all bytes explicitly present; do not silently substitute holes.
    """
    results, explained = {}, set()
    for name, region in sorted(flash_regions.items()):
        if not re.fullmatch(r'pflash_taskcfg\d+', name):
            continue
        start, end = region['start'], region['end']
        missing = sum(a not in image for a in range(start, end))
        result = {'start':start, 'end':end, 'missing':missing, 'stored':None,
                  'calculated':None, 'status':'REVIEW'}
        if end-start > 4 and not missing:
            stored = int.from_bytes(bytes(image[a] for a in range(start,start+4)), 'little')
            calculated = zlib.crc32(bytes(image[a] for a in range(start+4,end)))
            result.update(stored=f'0x{stored:08X}', calculated=f'0x{calculated:08X}')
            if stored == calculated:
                result['status'] = 'PASS'
                explained.update(range(start,start+4))
        results[name] = result
    return results, explained
