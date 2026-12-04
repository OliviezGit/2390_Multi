"""TTC2038 interruption characterization on an isolated sacrificial bench.

Reuse the verified autonomous boot transport, local BRBL/FDR and exact
native HEX. Never erase bootloader, BRBL, UCB, NvMem or a peer FDS for MSW.
A host/relay observation is NOT proof that a physical FLASH write was busy.
"""
import time
from hashlib import sha256
import BenchImage as image
from UdsDstRecovery import (DstBootProgrammer, FDR_RANGE, be32, block_length,
                            require_outputs)

CUTS=("fdr","erase_request","10","50","90","before_validation")


class IntentionalCut(RuntimeError):
    """Stop the complete transport immediately after a deliberate power cut."""


def msw_plan(path):
    data,_=image.read_hex(path)
    image.validate_msw(data)
    image.validate_apdb_code_crc(data)
    # Keep sparse native HEX semantics. Never read or write unaddressed holes.
    addresses=sorted(data)
    segments=[]
    start=previous=addresses[0]
    buf=bytearray([data[start]])
    for a in addresses[1:]:
        if a!=previous+1:
            segments.append((start,bytes(buf)))
            start=a
            buf.clear()
        buf.append(data[a])
        previous=a
    segments.append((start,bytes(buf)))
    for a,b in segments:
        if a%32 or len(b)%32 or not any(lo<=a<a+len(b)<=hi for lo,hi in image.MSW):
            raise ValueError("Native MSW segment not 32-byte aligned or outside MSW")
    pages=sorted({a&~0x3fff for a in addresses})
    if any(not any(lo<=a and a+0x4000<=hi for lo,hi in image.MSW) for a in pages):
        raise ValueError("MSW erase page overlaps a protected region")
    return tuple(segments),tuple((a,0x4000) for a in pages)


class InterruptProgrammer(DstBootProgrammer):
    def __init__(self,can,profile,fdr,dst,msw,record,persist,serial,relay,kind,cut=None):
        super().__init__(can,profile,fdr,dst,record,persist,expected_serial=serial)
        if kind not in ("DST","MSW") or cut not in (None,*CUTS):
            raise ValueError("Invalid interruption plan")
        self.relay,self.kind,self.cut=relay,kind,cut
        self.segments=dst if kind=="DST" else msw[0]
        self.pages=tuple((a,len(b)) for a,b in dst) if kind=="DST" else msw[1]
        self.transferred=0
        self.total=sum(len(b) for _,b in self.segments)
        self.record["plan"]=dict(kind=kind,cut=cut,total_bytes=self.total,
                                 segments=len(self.segments),erase_pages=len(self.pages))
        # Protocol evidence only; FDR is loaded in RAM before target erase.
        self.record["target_progress"]=dict(erase_attempted=0,erase_submitted=0,
            erase_acknowledged=0,transfer_acknowledged_bytes=0,
            validation_attempted=False,validation_acknowledged=False,
            physical_flash_busy="NOT_MEASURED")

    def power_cut(self,stage):
        if self.cut!=stage:
            return
        rec=self.record["cut"]=dict(stage=stage,transferred=self.transferred,
            total=self.total,host_at=time.time(),status="REQUESTED",
            physical_flash_busy="NOT_MEASURED",target_progress=dict(self.record["target_progress"]))
        # No disk flush on the time-critical path. The containing trial
        # is already persisted as RUNNING before arming any cut.
        # K30 is the injected fault. Then remove independent K15 to prevent
        # continued wake-up/backfeed; do not send more diagnostic requests.
        self.relay.set("K30",False,rec)
        self.relay.set("K15",False,rec)
        require_outputs(rec,False,False)
        rec["status"]="RELAY_OFF_CONFIRMED"
        self.persist()
        raise IntentionalCut(stage)

    def transfer_segment(self,start,data):
        if not any(start==a and data==b for a,b in self.segments):
            raise ValueError("Transfer not in validated plan")
        reply=self.request(b"\x34\x00\x45\x00"+be32(start)+be32(len(data)),b"\x74")
        count=block_length(reply,32)
        seq=1
        for offset in range(0,len(data),count):
            chunk=data[offset:offset+count]
            self.request(bytes((0x36,seq))+chunk,bytes((0x76,seq)))
            before=self.transferred*100//self.total
            self.transferred+=len(chunk)
            self.record["target_progress"]["transfer_acknowledged_bytes"]=self.transferred
            after=self.transferred*100//self.total
            if after//10>before//10 or self.transferred==self.total:
                print(f"{self.kind}: {self.transferred}/{self.total} octets ({after} %)",flush=True)
            if self.cut in ("10","50","90") and self.transferred*100>=int(self.cut)*self.total:
                self.power_cut(self.cut)
            seq=(seq+1)&255
        self.request(b"\x37",b"\x77")

    def program(self):
        self.identify_and_unlock()
        a,b=self.fdr[0]
        self.erase(a,len(b))
        self.download(a,b,1)
        self.request(b"\x31\x01\xff\x01",b"\x71\x01\xff\x01")
        self.record["fdr_validation"]="PASS"
        self.persist()
        self.power_cut("fdr")
        progress=self.record["target_progress"]
        for i,(a,n) in enumerate(self.pages):
            req=b"\x31\x01\xff\x00\x45\x00"+be32(a)+be32(n)
            progress["erase_attempted"]+=1
            self.persist()
            def hook(payload):
                if payload==req:
                    progress["erase_submitted"]+=1
                    # Legacy flag means target request submitted, not physical BUSY.
                    self.record["flash_started"]=True
                    if i==0:
                        self.power_cut("erase_request")
            self.can.boot_sent_hook=hook
            try:
                self.request(req,b"\x71\x01\xff\x00")
            finally:
                self.can.boot_sent_hook=None
            progress["erase_acknowledged"]+=1
            self.record["operations"][-1].update(address=f"{a:08X}",size=n)
        for a,b in self.segments:
            self.transfer_segment(a,b)
        self.power_cut("before_validation")
        progress["validation_attempted"]=True
        self.request(b"\x31\x01\xff\x01",b"\x71\x01\xff\x01")
        progress["validation_acknowledged"]=True
        self.record["image_validation"]="PASS"
        self.persist()

    def compare_segments(self,segments):
        """Read only bytes present in the exact reference image; never ECC holes."""
        results=[]
        for start,expected in segments:
            if not any(lo<=start<start+len(expected)<=hi for lo,hi in (*image.MSW,*image.FDS)):
                raise ValueError("Read outside MSW/FDS")
            h=sha256()
            mismatch=0
            first=None
            for offset in range(0,len(expected),2048):
                size=min(2048,len(expected)-offset)
                reply=self.request(b"\x35\x00\x45\x00"+be32(start+offset)+be32(size),b"\x75")
                maxdata=block_length(reply,1,service=0x75)
                buf=bytearray()
                seq=1
                while len(buf)<size:
                    r=self.request(bytes((0x36,seq)),bytes((0x76,seq)))[2:]
                    if not 0<len(r)<=min(maxdata,size-len(buf)):
                        raise RuntimeError("Invalid upload length")
                    buf.extend(r)
                    seq=(seq+1)&255
                self.request(b"\x37",b"\x77")
                h.update(buf)
                for j,(x,y) in enumerate(zip(buf,expected[offset:offset+size])):
                    if x!=y:
                        mismatch+=1
                        if first is None:
                            first=start+offset+j
                # Avoid unbounded raw CAN retention for large MSW uploads.
                self.can.frames.clear()
            results.append(dict(address=f"{start:08X}",bytes_read=len(expected),
                expected_sha256=sha256(expected).hexdigest(),actual_sha256=h.hexdigest(),
                mismatches=mismatch,first_mismatch=None if first is None else f"{first:08X}",
                status="PASS" if mismatch==0 else "FAIL"))
        return dict(status="PASS" if all(x["status"]=="PASS" for x in results) else "FAIL",
                    bytes_read=sum(x["bytes_read"] for x in results),segments=results)
