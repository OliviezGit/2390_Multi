"""Isolated-bench TTC2038 DST recovery, independent of any installed Downloader.

Protocol reference: Downloader_ARQ_2XXX d13b89a, DirectTargetBackend and
UdsClient; TTControl D-TTCSW-G-20-006 sections 3.3, 5.4 and 8.5/8.8/8.9.
Reuse the existing Vector/ISO-TP and USB relay implementations.
No arbitrary memory operation, MSW, BRBL, UCB, DFlash or bootloader write.
"""
import json
import time
import threading
from pathlib import Path
from hashlib import sha256
import BenchImage as image

FDR_RANGE = (0x70104000, 0x70108000)
BOOT_CONNECT_SECONDS = 6.0
CONNECT_INTERVAL = 0.050
PROGRAM_TIMEOUT = 120.0
BRBL = Path(__file__).resolve().parents[2] / "Brbl"


def sha(path):
    return sha256(Path(path).read_bytes()).hexdigest()


def select_fdr(directory, explicit=None):
    """Use exactly one current TTC2038 FDR under Brbl, never an external checkout."""
    directory = Path(directory).resolve()
    if explicit is None:
        candidates = sorted(p for p in directory.rglob("*.hex")
                            if ("2038" in p.name.lower() and
                                ("flash_driver" in p.name.lower() or "fdr" in p.name.lower()))
                            and p.resolve().is_relative_to(directory))
        if len(candidates) != 1:
            raise ValueError("Expected one current TTC2038 FDR in Brbl; select --fdr explicitly")
        path = candidates[0].resolve()
    else:
        path = Path(explicit).resolve()
    if not path.is_file() or not path.is_relative_to(directory) or path.suffix.lower() != ".hex":
        raise ValueError("FDR must be an existing HEX inside current Brbl")
    return path


def complete_image(path, ranges, label):
    data, entry = image.read_hex(path)
    image.require_ranges(data, ranges, label)
    if entry is not None or len(data) != sum(hi-lo for lo,hi in ranges):
        raise ValueError(label + ": must cover exactly the complete approved regions")
    return tuple((lo, bytes(data[a] for a in range(lo,hi))) for lo,hi in ranges)


def load_boot_profile(path):
    """Use boot level 1; probe only the exact CAN pair configured in the BRBL.

    Dynamic addressing is supported for a target responding at the JSON base
    address. Never guess modifier pins, scan other nodes, or fall back to keys.
    Positive F518, FD00, FD03 and F186 remain mandatory before programming.
    """
    try:
        cfg=json.loads(Path(path).read_text(encoding="utf-8-sig"))
    except (OSError,ValueError):
        raise ValueError("BRBL: cannot read JSON") from None
    if not isinstance(cfg,dict):
        raise ValueError("BRBL: expected JSON object")
    sec=cfg.get("secure_acc_settings") or {}
    if not isinstance(sec,dict):
        raise ValueError("BRBL: secure_acc_settings must be an object")
    seed=sec.get("req_seed_sub_func",0x61)
    key=sec.get("send_key_sub_func",0x62)
    if (type(seed) is not int or type(key) is not int or
            not 1<=seed<=0x7d or seed%2!=1 or seed==0x63 or key!=seed+1):
        raise ValueError("BRBL: invalid boot SecurityAccess level 1 subfunctions")
    if sec.get("seed_key_len",8)!=8:
        raise ValueError("BRBL: boot SecurityAccess requires seed_key_len=8")
    try:
        words=tuple(cfg["sec_key_table"][1]["sec_key"])
        if len(words)!=4 or any(type(w) is not int or not 0<=w<=0xffffffff for w in words):
            raise ValueError()
    except (ValueError,TypeError,KeyError,IndexError):
        raise ValueError("BRBL: invalid boot level 1 key entry (sec_key_table index 1; four uint32 words)") from None
    can=cfg.get("can_config")
    if not isinstance(can,dict):
        raise ValueError("BRBL: can_config missing or invalid")
    if can.get("can_fd_enable"):
        raise ValueError("BRBL: CAN FD enabled; this runner supports classical CAN only")
    dynamic=bool(cfg.get("dynamic_addr_enable") or can.get("dynamic_addr_enable"))
    def identifier(name):
        item=can.get(name)
        if not isinstance(item,dict) or item.get("extended")!=1:
            raise ValueError("BRBL: "+name+" must configure extended CAN")
        value=item.get("id")
        if type(value) is not int or not 0<=value<=0x1fffffff:
            raise ValueError("BRBL: invalid "+name+" identifier")
        return value
    tx=identifier("uds_on_can_rx_id")
    rx=identifier("uds_on_can_tx_id")
    if tx==rx:
        raise ValueError("BRBL: boot RX/TX identifiers must differ")
    connect=cfg.get("uds_connect_msg") or {}
    if not isinstance(connect,dict) or connect.get("rid",0xF518)!=0xF518:
        raise ValueError("BRBL: unsupported connect RID; expected F518")
    return dict(words=words,seed=seed,key=key,tx=tx,rx=rx,rid=0xF518,dynamic=dynamic)


def boot_xtea(seed, words):
    """TTControl boot XTEA, little-endian seed/result words, 32 cycles."""
    if len(seed)!=8 or len(words)!=4:
        raise ValueError("Invalid boot seed/key dimensions")
    mask=0xffffffff
    left,right=int.from_bytes(seed[:4],"little"),int.from_bytes(seed[4:],"little")
    total=0
    for _ in range(32):
        left=(left+(((((right<<4)&mask)^(right>>5))+right)^(total+words[total&3])))&mask
        total=(total+0x9e3779b9)&mask
        right=(right+(((((left<<4)&mask)^(left>>5))+left)^(total+words[(total>>11)&3])))&mask
    return left.to_bytes(4,"little")+right.to_bytes(4,"little")


def be32(value):
    return value.to_bytes(4,"big")


def block_length(reply,page,service=0x74):
    if len(reply)<3 or reply[0]!=service or reply[1]&15 or not 1<=reply[1]>>4<=4:
        raise ValueError("Invalid transfer length response")
    n=reply[1]>>4
    if len(reply)!=2+n:
        raise ValueError("Invalid maximum block length encoding")
    maximum=int.from_bytes(reply[2:],"big")
    count=((min(maximum,4095)-2)//page)*page
    if count<page:
        raise ValueError("Boot block length smaller than write page")
    return count


class DstBootProgrammer:
    """Fixed FDR and two complete DST sectors, validated before the first CAN request."""
    def __init__(self,can,profile,fdr,dst,record,persist,read_only=False,expected_serial=None):
        self.can,self.profile,self.record,self.persist=can,profile,record,persist
        self.fdr,self.dst=fdr,dst
        self.read_only,self.expected_serial=read_only,expected_serial
        if tuple((a,a+len(b)) for a,b in fdr)!=(() if read_only else (FDR_RANGE,)) or tuple(
                (a,a+len(b)) for a,b in dst)!=image.FDS:
            raise ValueError("Plan must contain exact FDS0/FDS1 and FDR only for programming")
        if read_only and not expected_serial:
            raise ValueError("Readback requires the serial from the successful recovery report")
        self.can.uds_verbose=False
        self.record["operations"]=[]
        self.record["flash_started"]=False
        self.record["boot_addressing"]={"tx":f"{profile['tx']:08X}","rx":f"{profile['rx']:08X}",
                                        "dynamic":profile.get("dynamic",False),
                                        "strategy":"exact JSON pair; no address scan"}
        print(f"Boot CAN TX={profile['tx']:08X} RX={profile['rx']:08X}; "
              f"dynamic={profile.get('dynamic',False)}",flush=True)

    def request(self,payload,prefix,timeout=PROGRAM_TIMEOUT,secret=False,record=True):
        """One strictly checked request; only connection timeouts may be retried."""
        if self.read_only:
            # Even an accidental call to program/erase/download cannot send
            # mutating memory services in the independent verification mode.
            allowed = (payload in (b"\x31\x01\xf5\x18",b"\x10\x03",b"\x10\x02",
                                   b"\x22\xfd\x00",b"\x22\xfd\x03",b"\x22\xf1\x86",
                                   b"\x22\xf1\x8c",b"\x37",b"\x11\x01")
                       or (secret and payload[0]==0x27 and len(payload) in (2,10))
                       or (payload[0]==0x36 and len(payload)==2)
                       or (len(payload)==12 and payload[:4]==b"\x35\x00\x45\x00"
                           and any(lo<=int.from_bytes(payload[4:8],"big")
                                   <int.from_bytes(payload[4:8],"big")+int.from_bytes(payload[8:12],"big")<=hi
                                   for lo,hi in image.FDS)))
            if not allowed:
                raise ValueError("Readback mode forbids this UDS request")
        before=self.can._redact_security
        self.can._redact_security=secret
        try:
            def check(reply):
                if reply[:len(prefix)]!=prefix:
                    if len(reply)==3 and reply[:2]==bytes((0x7f,payload[0])):
                        raise RuntimeError(f"Boot UDS {payload[0]:02X}: NRC {reply[2]:02X}")
                    raise RuntimeError(f"Boot UDS {payload[0]:02X}: unexpected response")
                return reply
            reply=self.can._exchange_payload(payload,check,timeout,boot_transfer=True)
            if self.can.error_count:
                raise RuntimeError("CAN error during boot programming; stop")
            if record:
                # Do not record raw 27 seed/key or any transferred data.
                self.record["operations"].append(dict(service=f"{payload[0]:02X}",
                    response=prefix.hex(),request_bytes=len(payload),
                    time=time.time()))
            return reply
        finally:
            self.can._redact_security=before

    def connect(self,relay):
        """Send connect messages before energizing; sole CAN reader in worker."""
        self.can.tx,self.can.rx=self.profile["tx"],self.profile["rx"]
        self.can.start_window()
        outcome={}
        ready=threading.Event()
        stop=threading.Event()
        def worker():
            deadline=time.monotonic()+BOOT_CONNECT_SECONDS
            try:
                while not stop.is_set() and time.monotonic()<deadline:
                    start=time.monotonic()
                    try:
                        self.request(b"\x31\x01\xf5\x18",b"\x71\x01\xf5\x18",
                                     min(CONNECT_INTERVAL,max(.001,deadline-start)),record=False)
                        outcome["connected"]=True
                        ready.set()
                        return
                    except TimeoutError:
                        # The first connect attempt has been transmitted
                        # before the main thread enables the supplies.
                        ready.set()
                        stop.wait(max(0,CONNECT_INTERVAL-(time.monotonic()-start)))
                raise TimeoutError("Boot connect F518 not acknowledged in 6 s at JSON CAN pair"
                                   + ("; check dynamic node modifier and actual boot IDs"
                                      if self.profile.get("dynamic") else ""))
            except Exception as exc:
                outcome["error"]=exc
                ready.set()
        power=self.record.setdefault("power",{})
        relay.set("K15",False,power)
        relay.set("K30",False,power)
        require_outputs(power,False,False)
        time.sleep(1.0)
        t=threading.Thread(target=worker,daemon=True)
        print("Connexion boot F518 : K30/K15 ON pendant la fenetre 6 s.",flush=True)
        t.start()
        try:
            if not ready.wait(2):
                raise RuntimeError("Boot CAN worker did not start")
            if outcome.get("error"):
                raise outcome["error"]
            if outcome.get("connected"):
                raise RuntimeError("Unexpected boot response before K30/K15 ON")
            relay.set("K30",True,power)
            require_outputs(power,True,False)
            relay.set("K15",True,power)
            require_outputs(power,True,True)
            t.join(BOOT_CONNECT_SECONDS+2)
            if t.is_alive() or not outcome.get("connected"):
                raise outcome.get("error",TimeoutError("Boot connect not confirmed"))
        finally:
            stop.set()
            t.join(2)
        self.record["connect"]="PASS"
        self.persist()

    def identify_and_unlock(self):
        for session in (3,2):
            self.request(bytes((0x10,session)),bytes((0x50,session)),10)
        product=self.request(b"\x22\xfd\x00",b"\x62\xfd\x00",10)[3:]
        boot=self.request(b"\x22\xfd\x03",b"\x62\xfd\x03",10)[3:]
        session=self.request(b"\x22\xf1\x86",b"\x62\xf1\x86",10)[3:]
        serial=self.request(b"\x22\xf1\x8c",b"\x62\xf1\x8c",10)[3:]
        if not product.upper().startswith(b"TTC-2038") or not boot or session!=b"\x02" or not serial:
            raise RuntimeError("TTC2038 boot/programming session identification failed")
        if self.expected_serial is not None and serial.hex()!=self.expected_serial:
            raise RuntimeError("ECU serial differs from successful recovery; no memory operation")
        self.record["boot_identity"]=dict(product=product.decode("ascii","replace"),fd03=boot.hex(),
                                            serial=serial.hex(),session=2)
        self.persist()
        print("TTC2038 boot confirme; SecurityAccess niveau 1.",flush=True)
        seed=self.profile["seed"]
        key=self.profile["key"]
        reply=self.request(bytes((0x27,seed)),bytes((0x67,seed)),10,secret=True)
        challenge=reply[2:]
        if len(challenge)!=8 or not any(challenge):
            raise RuntimeError("Fresh boot authentication required; invalid/zero seed")
        result=self.request(bytes((0x27,key))+boot_xtea(challenge,self.profile["words"]),
                            bytes((0x67,key)),10,secret=True)
        if len(result)!=2:
            raise RuntimeError("Invalid SendKey acknowledgement")
        self.record["security"]="PASS"
        self.persist()

    def erase(self,start,size):
        if self.read_only:
            raise ValueError("Readback mode forbids erase")
        if (start,start+size) not in (FDR_RANGE,*image.FDS):
            raise ValueError("Erase outside exact FDR/DST regions")
        if (start,start+size) in image.FDS:
            self.record["flash_started"]=True
            self.persist()
        self.request(b"\x31\x01\xff\x00\x45\x00"+be32(start)+be32(size),b"\x71\x01\xff\x00")
        self.record["operations"][-1].update(address=f"{start:08X}",size=size)
        self.persist()

    def download(self,start,data,page):
        if self.read_only:
            raise ValueError("Readback mode forbids download")
        if ((start,start+len(data))==FDR_RANGE and page!=1 or
                (start,start+len(data)) in image.FDS and page!=32 or
                (start,start+len(data)) not in (FDR_RANGE,*image.FDS)):
            raise ValueError("Download outside exact approved region or wrong write geometry")
        reply=self.request(b"\x34\x00\x45\x00"+be32(start)+be32(len(data)),b"\x74")
        count=block_length(reply,page)
        self.record["operations"][-1].update(address=f"{start:08X}",size=len(data),chunk=count)
        self.persist()
        seq=1
        for offset in range(0,len(data),count):
            chunk=data[offset:offset+count]
            self.request(bytes((0x36,seq))+chunk,bytes((0x76,seq)))
            self.record["operations"][-1].update(offset=offset,bytes=len(chunk),sequence=seq)
            print(f"UDS {start:08X}: {offset+len(chunk)}/{len(data)} octets",flush=True)
            seq=(seq+1)&255
        self.request(b"\x37",b"\x77")
        self.persist()

    def upload(self,start,size):
        """Read only FDS, using bounded 2 KiB requests to stay below ISO-TP 4095."""
        if not any(lo<=start<start+size<=hi for lo,hi in image.FDS) or size>2048:
            raise ValueError("Upload outside approved FDS or above 2 KiB")
        reply=self.request(b"\x35\x00\x45\x00"+be32(start)+be32(size),b"\x75")
        count=block_length(reply,1,service=0x75)
        self.record["operations"][-1].update(address=f"{start:08X}",size=size)
        data=bytearray()
        seq=1
        while len(data)<size:
            response=self.request(bytes((0x36,seq)),bytes((0x76,seq)))
            block=response[2:]
            if not 0<len(block)<=min(count,size-len(data)):
                raise RuntimeError("Invalid UDS upload block length")
            data.extend(block)
            seq=(seq+1)&255
        self.request(b"\x37",b"\x77")
        return bytes(data)

    def verify_flash(self):
        """Compare every byte, not only the dataset payload or ECU CRC."""
        self.record["flash_readback"]={"status":"RUNNING","sectors":[]}
        results=self.record["flash_readback"]["sectors"]
        for start,expected in self.dst:
            actual=b"".join(self.upload(start+offset,min(2048,len(expected)-offset))
                            for offset in range(0,len(expected),2048))
            count=sum(a!=b for a,b in zip(actual,expected))
            first=next((start+i for i,(a,b) in enumerate(zip(actual,expected)) if a!=b),None)
            result=dict(address=f"{start:08X}",size=len(expected),bytes_read=len(actual),
                        expected_sha256=sha256(expected).hexdigest(),
                        actual_sha256=sha256(actual).hexdigest(),mismatches=count,
                        first_mismatch=None if first is None else f"{first:08X}",
                        status="PASS" if actual==expected else "FAIL")
            results.append(result)
            print(f"FDS {start:08X}: {result['status']} {len(actual)}/{len(expected)} octets, "
                  f"{count} differences.",flush=True)
            self.persist()
        status="PASS" if len(results)==2 and all(r["status"]=="PASS" for r in results) else "FAIL"
        self.record["flash_readback"].update(status=status,bytes_read=sum(r["bytes_read"] for r in results))
        self.persist()
        return status

    def reset(self):
        self.request(b"\x11\x01",b"\x51\x01",10)
        self.record["reset_ack"]="PASS"
        self.persist()

    def program(self):
        if self.read_only:
            raise ValueError("Readback mode forbids programming")
        self.identify_and_unlock()
        print("FDR : chargement RAM et validation TTControl.",flush=True)
        a,b=self.fdr[0]
        self.erase(a,len(b))
        self.download(a,b,1)
        self.request(b"\x31\x01\xff\x01",b"\x71\x01\xff\x01")
        self.record["fdr_validation"]="PASS"
        self.persist()
        print("DST : effacement des deux secteurs FDS uniquement.",flush=True)
        for a,b in self.dst:
            self.erase(a,len(b))
        for a,b in self.dst:
            self.download(a,b,32)
        self.request(b"\x31\x01\xff\x01",b"\x71\x01\xff\x01")
        self.record["dst_validation"]="PASS"
        self.persist()
        self.reset()


def require_outputs(record,k30,k15):
    if record["relay"][-1]["relay_readback"]!={"K30":k30,"K15":k15}:
        raise RuntimeError("Relay readback mismatch")
