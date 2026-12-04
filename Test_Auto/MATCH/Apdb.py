"""Offline APDB message and code CRC audit for observed MATCH layouts."""
import hashlib
import re
import zlib

from Legacy.BMS_MultiC.Test_Auto.Dataset.BenchImage import _apdb_fields


def verify_apdb(image, regions, target):
    """Reuse the legacy wire decoder; derive ranges from MAP, not app count.

    Only the observed TTC2038/TTC2390 layout is supported. This is not
    verification of header CRC, signature, authenticity or flash permission.
    """
    if target not in ('TTC2038', 'TTC2390'):
        raise ValueError('APDB layout not verified for this target')
    apdb = regions['pflash_apdb']
    start, end = apdb['start'], apdb['end']
    if end-start <= 44:
        raise ValueError('APDB: invalid region')
    try:
        header = bytes(image[a] for a in range(start, start+44))
        length = int.from_bytes(header[8:12], 'little')
        if header[4:8] != bytes(4) or not 0 < length <= end-start-44:
            raise ValueError('APDB: unrecognized envelope')
        payload = bytes(image[a] for a in range(start+44, start+44+length))
    except KeyError as exc:
        raise ValueError('APDB: incomplete header/message') from exc
    if hashlib.sha256(payload).digest() != header[12:44]:
        raise ValueError('APDB: message SHA256 mismatch')
    code = sorted((r['start'], r['end']) for k,r in regions.items()
                  if re.fullmatch(r'pflash_app\d+', k))
    tasks = [(r['start'], r['end']) for k,r in regions.items()
             if re.fullmatch(r'pflash_taskcfg\d+', k)]
    protected = [(r['start'], r['end']) for k,r in regions.items()
                 if k in ('pflash_bl','pflash_bldb','pflash_pdb','pflash_apdb')
                 or re.fullmatch(r'pflash_(fds|taskcfg)\d+', k)]
    if not code or len(code) != len(tasks):
        raise ValueError('APDB: incomplete code/TASKCFG layout')
    if any(lo >= hi for lo,hi in code) or any(a[1]>b[0] for a,b in zip(code,code[1:])):
        raise ValueError('APDB: overlapping or invalid code regions')
    if any(lo < b and a < hi for lo,hi in code for a,b in protected):
        raise ValueError('APDB: code overlaps reserved region')
    descriptors = []
    for field, wire, value in _apdb_fields(payload):
        if field != 9:
            continue
        if wire != 2:
            raise ValueError('APDB: unknown CRC descriptor encoding')
        fields = list(_apdb_fields(value))
        if (len(fields)!=3 or {n for n,_,_ in fields}!={1,2,3}
                or any(w!=0 or not 0<=v<=0xffffffff for _,w,v in fields)):
            raise ValueError('APDB: unknown CRC descriptor layout')
        values = {n:v for n,_,v in fields}
        descriptors.append((values[1],values[2],values[3]))
    descriptors.sort()
    if len(descriptors)!=len(code):
        raise ValueError('APDB: descriptor count differs from MAP code regions')
    covered, checks = [], []
    for (address,size,expected),(lo,hi) in zip(descriptors,code):
        if address!=lo or not 0<size<=hi-lo:
            raise ValueError('APDB: CRC range outside code')
        calculated = zlib.crc32(bytes(image.get(a,0) for a in range(address,address+size)))
        if calculated!=expected:
            raise ValueError(f'APDB: code CRC mismatch at 0x{address:08X}')
        covered.append((address,address+size))
        checks.append(dict(start=address,end=address+size,size=size,
                           stored=f'0x{expected:08X}',calculated=f'0x{calculated:08X}',
                           status='PASS'))
    allowed = covered + [(start,end)] + tasks
    if any(not any(a<=address<b for a,b in allowed) for address in image):
        raise ValueError('APDB: HEX byte outside declared code CRC/APDB/TASKCFG ranges')
    return dict(status='PASS',scope='MESSAGE_SHA256_AND_CODE_CRC_ONLY',
                start=start,end=end,message_length=length,message_sha256=header[12:44].hex(),
                code_crc=checks,header_crc='NOT_VERIFIED',signature='NOT_VERIFIED',
                hardware_allowed=False)
