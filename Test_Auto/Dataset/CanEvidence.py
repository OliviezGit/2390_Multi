"""Independent CAN0 evidence using Vector XL (CANalyzer logical channel 3).

Default evidence uses read-only UDS service 22, ISO-TP and passive DM1.
Explicit isolated-bench tests may use the two allowlisted U8 write DIDs
or the FD10 RO probe with exactly the previously read bytes. Authentication
is handled by the existing native bench security workflow.
"""
import json
import time

DATASET_SPNS = set(range(9000, 9019)) | {9088, 9089}
TX_ID = 0x18DA1AF4
RX_ID = 0x18DAF41A
SOURCE = 0x1A
# Experimental bench pacing: allow MATCH/ISO-TP to finish the previous service.
# This is not a protocol timeout or a delay applied to ISO-TP Flow Control.
UDS_INTER_REQUEST_SECONDS = 0.200

def decode_dm1(payload):
    """Return all SPN/FMI pairs in a complete J1939 DM1 payload."""
    if len(payload)<2:
        raise ValueError("Short DM1")
    out=set()
    for i in range(2,len(payload)-3,4):
        a,b,c,d=payload[i:i+4]
        if (a,b,c,d) in ((0,0,0,0),(255,255,255,255)):
            continue
        if d&0x80:
            raise ValueError("Unsupported legacy DTC encoding")
        out.add((a | (b<<8) | ((c&0xe0)<<11), c&31))
    return out

def business_can_observed(frames):
    """Match the CAN0 Message_02 definition in Cfg_CSnd.c."""
    return any(frame.get("id") == "18FF001A" and frame.get("direction") == "RX"
               and frame.get("extended") and not frame.get("error")
               and not frame.get("remote") for frame in frames)


class CanEvidence:
    def __init__(self, bus, message, tx=TX_ID, rx=RX_ID, source=SOURCE, timeout=3.0, pad=0xCC, max_errors=8, passive_seconds=3.0, allow_quiet=False):
        self.bus,self.message,self.tx,self.rx,self.source=bus,message,tx,rx,source
        self.timeout,self.pad=timeout,pad
        self._last_uds_end=None
        self.uds_inter_request_seconds=UDS_INTER_REQUEST_SECONDS
        self.uds_verbose=True
        self.last_uds_timing=None
        self.max_errors,self.passive_seconds,self.allow_quiet=max_errors,passive_seconds,allow_quiet
        self.error_count=0
        self.closed=False
        self.frames=[]
        self.bam=None
        self.dm1=[]
        self._redact_security=False

    def close(self):
        if not self.closed:
            self.closed=True
            self.bus.shutdown()

    def send(self,data):
        if self.closed:
            raise RuntimeError("CAN port closed")
        payload=bytes(data).ljust(8,bytes([self.pad]))
        self.bus.send(self.message(arbitration_id=self.tx,is_extended_id=True,data=payload),timeout=1)
        self.frames.append(dict(direction="TX",id=f"{self.tx:08X}",
                                data="REDACTED" if self._redact_security else payload.hex(),time=time.time()))

    def receive(self,timeout):
        msg=self.bus.recv(max(0,timeout))
        if msg is None:
            return None
        a,b=msg.arbitration_id,bytes(msg.data)
        self.frames.append(dict(direction="RX",id=f"{a:08X}",
                                data="REDACTED" if self._redact_security and a==self.rx else b.hex(),time=msg.timestamp,
                                extended=msg.is_extended_id,error=msg.is_error_frame,remote=msg.is_remote_frame))
        if msg.is_error_frame:
            self.error_count+=1
            if self.error_count>=self.max_errors:
                self.close()
                raise RuntimeError(f"CAN error limit reached; port closed: {self.summary()}")
            return None
        if not msg.is_extended_id or msg.is_remote_frame:
            return None
        pgn=(a>>8)&0x3ffff
        if (a&255)==self.source:
            if pgn==0xFECA:
                self.dm1.append(decode_dm1(b))
            elif pgn==0xECFF and len(b)==8 and b[0]==0x20:
                size=int.from_bytes(b[1:3],"little")
                if b[5:8]==b"\xca\xfe\x00" and 8<size<=1785 and b[3]==(size+6)//7:
                    self.bam=[size,1,bytearray()]
                else:
                    self.bam=None
            elif pgn==0xEBFF and self.bam and len(b)==8:
                size,seq,buf=self.bam
                if b[0]!=seq:
                    self.bam=None
                else:
                    buf.extend(b[1:])
                    if len(buf)>=size:
                        self.dm1.append(decode_dm1(bytes(buf[:size])))
                        self.bam=None
                    else:
                        self.bam[1]+=1
        return (a,b)

    def pump(self,seconds):
        until=time.monotonic()+seconds
        while time.monotonic()<until:
            self.receive(until-time.monotonic())

    def summary(self):
        from collections import Counter
        ids=Counter(f["id"] for f in self.frames if f["direction"]=="RX" and not f.get("error") and not f.get("remote"))
        errors=sum(bool(f.get("error")) for f in self.frames)
        tx=[f["id"]+":"+f["data"] for f in self.frames if f["direction"]=="TX"]
        return f"TX={tx}; valid RX={sum(ids.values())}; RX IDs={dict(ids.most_common(20))}; error frames={errors}"

    def read_did(self,did,timeout=None):
        """Space independent UDS transactions, including failed transactions.

        The delay is outside the response timeout; it never delays Flow Control
        or retries a failed request. Keep recording CAN during the gap.
        The interval starts at the end of the previous transaction, whether
        successful or failed, rather than at its initial request.
        """
        previous=self._last_uds_end
        if previous is not None:
            remaining=self.uds_inter_request_seconds-(time.monotonic()-previous)
            if remaining>0:
                self.pump(remaining)
        started=time.monotonic()
        try:
            return self._read_did(did,timeout)
        finally:
            self._last_uds_end=time.monotonic()
            self.last_uds_timing=dict(
                host_gap_ms=None if previous is None else (started-previous)*1000,
                transaction_ms=(self._last_uds_end-started)*1000)

    def write_u8_did(self,did,value,timeout=10.0):
        """Explicit bench-only service 2E; use the existing ISO-TP receiver."""
        if did not in (0x0016,0x0022) or type(value) is not int or not 0<=value<=255:
            raise ValueError("Only the two generated bench scalar U8 DIDs are permitted")
        if self._last_uds_end is not None:
            remaining=self.uds_inter_request_seconds-(time.monotonic()-self._last_uds_end)
            if remaining>0:
                self.pump(remaining)
        try:
            return self._exchange_did(did,0x2E,bytes([value]),timeout)
        finally:
            self._last_uds_end=time.monotonic()

    def write_trap_did_probe(self,observed_response,timeout=10.0):
        """Bench RO check: only FD10, same 20 previously read bytes, no arbitrary write."""
        if (not isinstance(observed_response,bytes) or len(observed_response)!=23
                or observed_response[:3]!=b"\x62\xfd\x10"):
            raise ValueError("FD10 RO probe requires an exact positive 20-byte read response")
        if self._last_uds_end is not None:
            remaining=self.uds_inter_request_seconds-(time.monotonic()-self._last_uds_end)
            if remaining>0:
                self.pump(remaining)
        try:
            return self._exchange_did(0xFD10,0x2E,observed_response[3:],timeout)
        finally:
            self._last_uds_end=time.monotonic()

    def _read_did(self,did,timeout=None):
        return self._exchange_did(did,0x22,b"",timeout)

    def _exchange_did(self,did,service,data,timeout):
        request=bytes([service,did>>8,did&255])+data
        def check(payload):
            if service==0x22:
                return self.check_did(did,payload)
            if payload==bytes([0x6E,did>>8,did&255]) or (
                    len(payload)==3 and payload[:2]==bytes([0x7F,service])):
                return payload
            raise ValueError(f"Unexpected write response: {payload.hex()}")
        return self._exchange_payload(request,check,timeout)

    def security_request(self,request,timeout=10.0):
        """Only extended session and configured native seed/key subfunctions.

        This explicit bench helper never logs raw authentication traffic.
        """
        if request!=b"\x10\x03" and not (
                request[:1]==b"\x27" and len(request) in (2,10)
                and (request[1] in (1,3,5,7,9,11,13) if len(request)==2
                     else request[1] in (2,4,6,8,10,12,14))):
            raise ValueError("Unsupported bench authentication request")
        if self._last_uds_end is not None:
            remaining=self.uds_inter_request_seconds-(time.monotonic()-self._last_uds_end)
            if remaining>0:
                self.pump(remaining)
        self._redact_security=True
        try:
            def check(payload):
                if payload[:2]==bytes([request[0]+0x40,request[1]]) or (
                        len(payload)==3 and payload[:2]==bytes([0x7f,request[0]])):
                    return payload
                raise ValueError("Unexpected authentication response")
            return self._exchange_payload(request,check,timeout)
        finally:
            self._redact_security=False
            self._last_uds_end=time.monotonic()

    def _send_allowed_multiframe(self,request,until):
        """ISO-TP FF/CF sender with receiver block size and STmin respected."""
        if not 8<=len(request)<=4095:
            raise ValueError("ISO-TP request length outside classical 12-bit range")
        self.send(bytes([0x10|(len(request)>>8),len(request)&255])+request[:6])
        offset,seq=6,1
        while offset<len(request):
            while time.monotonic()<until:
                frame=self.receive(until-time.monotonic())
                if not frame or frame[0]!=self.rx or not frame[1]:
                    continue
                fc=frame[1]
                if fc[0]==0x31:
                    continue
                if len(fc)<3 or fc[0]!=0x30:
                    raise RuntimeError("UDS ISO-TP Flow Control refused/invalid")
                block=fc[1]
                st=fc[2]
                if st<=0x7f:
                    delay=st/1000
                elif 0xf1<=st<=0xf9:
                    delay=(st-0xf0)/10000
                else:
                    raise ValueError("Invalid UDS ISO-TP STmin")
                break
            else:
                raise TimeoutError("No UDS Flow Control")
            sent=0
            while offset<len(request) and (block==0 or sent<block):
                if time.monotonic()+delay>=until:
                    raise TimeoutError("UDS ISO-TP send timeout")
                if delay:
                    time.sleep(delay)
                self.send(bytes([0x20|seq])+request[offset:offset+7])
                offset+=7
                seq=(seq+1)&15
                sent+=1

    def _exchange_payload(self,request,check,timeout,boot_transfer=False):
        service=request[0]
        response_timeout=self.timeout if timeout is None else timeout
        until=time.monotonic()+response_timeout
        if self.uds_verbose:
            print(f"UDS TX {self.tx:08X}: "
                  + (request[:2].hex(" ").upper()+" [redacted]" if self._redact_security
                     else request.hex(" ").upper())+
                  f"; expecting {self.rx:08X} (max {response_timeout:g} s)",flush=True)
        if len(request)<=7:
            self.send(bytes([len(request)])+request)
        elif ((len(request)==10 and self._redact_security)
                or (len(request)==23 and request[:3]==b"\x2e\xfd\x10")
                or (boot_transfer and request[0] in (0x31,0x34,0x35,0x36) and len(request)<=4095)):
            # Boot transfers are enabled only by the explicit DST recovery workflow.
            self._send_allowed_multiframe(request,until)
        else:
            raise ValueError("Unsupported multi-frame UDS request")
        # Explicit isolated-bench fault injection only, after the complete
        # request has been submitted to the CAN transport, before reading ACK.
        hook=getattr(self,"boot_sent_hook",None) if boot_transfer else None
        if hook is not None:
            hook(request)
        total=None
        buf=bytearray()
        seq=1
        while time.monotonic()<until:
            frame=self.receive(until-time.monotonic())
            if not frame or frame[0]!=self.rx:
                continue
            b=frame[1]
            if not b:
                continue
            kind=b[0]>>4
            if kind==0:
                n=b[0]&15
                if n==0 or n>len(b)-1:
                    raise ValueError("Invalid ISO-TP single frame")
                payload=b[1:1+n]
                if payload==bytes([0x7F,service,0x78]):
                    continue
                return check(payload)
            if kind==1:
                if len(b)<3:
                    raise ValueError("Short first frame")
                total=((b[0]&15)<<8)|b[1]
                if not 7<total<=(4095 if boot_transfer and service==0x36 and len(request)==2 else 256):
                    raise ValueError("Unexpected ISO-TP length")
                buf=bytearray(b[2:])
                seq=1
                self.send([0x30,0,0])
            elif kind==2:
                if total is None or (b[0]&15)!=seq:
                    raise ValueError("Invalid ISO-TP sequence")
                buf.extend(b[1:])
                seq=(seq+1)&15
            if total is not None and len(buf)>=total:
                return check(bytes(buf[:total]))
        if self.uds_verbose:
            print(f"UDS RX {self.rx:08X}: TIMEOUT ({response_timeout:g} s).",flush=True)
        raise TimeoutError("No complete authentication response" if self._redact_security
                           else f"No complete UDS response for {request[1:3].hex().upper()}; {self.summary()}")

    @staticmethod
    def check_did(did,payload):
        if payload[:3]==bytes([0x62,did>>8,did&255]) or (len(payload)==3 and payload[:2]==b"\x7f\x22"):
            return payload
        raise ValueError(f"Unexpected UDS response: {payload.hex()}")

    def start_window(self):
        # Discard stale frames from previous resets, never use them as evidence.
        deadline=time.monotonic()+0.5
        while time.monotonic()<deadline and self.bus.recv(0) is not None:
            pass
        self.frames=[]
        self.error_count=0
        self.dm1=[]
        self.bam=None

    def check_bus(self):
        self.start_window()
        self.pump(self.passive_seconds)
        print("CAN passive sample:",self.summary(),flush=True)
        if any(f.get("error") for f in self.frames):
            self.close()
            raise RuntimeError("CAN errors during passive sample; no UDS sent")
        if not self.allow_quiet and not any(f["direction"]=="RX" and not f.get("error") and not f.get("remote") for f in self.frames):
            self.close()
            raise RuntimeError("No valid CAN traffic; no UDS sent. Verify channel, wiring, bitrate and ECU running state")
        self.start_window()

    def preflight(self,msw):
        self.check_bus()
        boot=self.read_did(0xF180)
        if len(boot)!=19 or boot[:3]!=b"\x62\xf1\x80":
            raise RuntimeError(f"CAN0 F180 invalid: {boot.hex()}; no FLASH writes")
        response=self.read_did(0xF181)
        if response!=b"\x62\xf1\x81"+msw:
            raise RuntimeError(f"CAN0 F181 mismatch: {response.hex()}; no FLASH writes")
        self.boot_reference=boot
        print("F180 BRBL baseline:",boot[3:].hex(" ").upper(),flush=True)

    def capture(self,path,case,token,msw,seconds=3):
        self.start_window()
        expected_dm1 = set(map(tuple, case["expected_dm1"]))
        expected = {0xF180: self.boot_reference, 0xF181: b"\x62\xf1\x81" + msw,
                    0xF182: bytes.fromhex(case["expected_f182"])}
        actual={}
        errors=[]
        try:
            for did in (0xF180,0xF181,0xF182):
                try:
                    payload=self.read_did(did)
                    actual[f"{did:04X}"]=payload.hex()
                    print(f"{did:04X}: {payload.hex(' ').upper()}",flush=True)
                    if payload!=expected[did]:
                        errors.append(f"{did:04X}: expected {expected[did].hex()}, actual {payload.hex()}")
                except TimeoutError as exc:
                    errors.append(str(exc))
            # Use only DM1 captured AFTER UDS transactions, not earlier frames.
            self.dm1=[]
            self.bam=None
            self.pump(seconds)
            observed=[{(n,f) for n,f in snapshot if n in DATASET_SPNS} for snapshot in self.dm1]
            if not observed:
                errors.append("No complete DM1 from configured ECU source")
            elif any(snapshot!=expected_dm1 for snapshot in observed):
                errors.append("Dataset SPN/FMI mismatch in observed DM1")
            if business_can_observed(self.frames) != case["expected_f182"].startswith("62"):
                errors.append("CAN0 Message_02 disagrees with the dataset gate")
        except Exception as exc:
            errors.append(str(exc))
        finally:
            result=dict(version=2,token=token,case=path.parent.name,status="FAIL" if errors else "PASS",
                        expected_uds={f"{k:04X}":v.hex() for k,v in expected.items()},
                        actual_uds=actual,expected_dm1=sorted(expected_dm1),
                        dm1=[sorted(x) for x in self.dm1],errors=errors,frames=self.frames)
            path.write_text(json.dumps(result,indent=2)+"\n",encoding="utf-8")
        print(f"CAN0 {path.parent.name}: {result['status']} {errors}",flush=True)
        return not errors

# Keep directory registration and library handles alive for the entire process.
_vector_handles = []

def replay_dm1_timeline(frames,source=SOURCE):
    """Replay recorded RX frames through the existing DM1 decoder, without a CAN device."""
    from types import SimpleNamespace
    class RecordedBus:
        def __init__(self):
            self.message=None
        def recv(self,timeout):
            return self.message
    bus=RecordedBus()
    decoder=CanEvidence(bus,SimpleNamespace,source=source)
    timeline=[]
    for f in frames:
        if f.get("direction")!="RX" or f.get("error") or not f.get("extended") or f.get("remote"):
            continue
        a=int(f["id"],16)
        if a&255!=source or (a>>8)&0x3ffff not in (0xFECA,0xECFF,0xEBFF):
            continue
        bus.message=SimpleNamespace(arbitration_id=a,data=bytes.fromhex(f["data"]),
             timestamp=float(f["time"]),is_extended_id=True,is_error_frame=False,is_remote_frame=False)
        count=len(decoder.dm1)
        decoder.receive(0)
        if len(decoder.dm1)>count:
            timeline.append(dict(time=bus.message.timestamp,dtcs=sorted(decoder.dm1[-1])))
    return timeline


def vector_dll_directories(dll_dir=None, *, environ=None, script_dir=None):
    """Return deterministic candidates; an explicit override never falls back."""
    import os
    from pathlib import Path
    env = os.environ if environ is None else environ
    explicit = dll_dir or env.get("VECTOR_XL_DLL_DIR")
    if explicit:
        return [Path(explicit)]
    local = Path(__file__).resolve().parent if script_dir is None else Path(script_dir)
    candidates = []
    windows = env.get("SystemRoot") or env.get("WINDIR")
    if windows:
        candidates.extend((Path(windows) / "System32", Path(windows) / "SysWOW64"))
    for key in ("ProgramW6432", "ProgramFiles", "ProgramFiles(x86)"):
        if env.get(key):
            base = Path(env[key])
            for vendor in ("Vector", "Vector Informatik"):
                root = base / vendor
                candidates.extend((root, root / "XL Driver Library", root / "XL Driver Library" / "bin"))
                if root.is_dir():
                    candidates.extend(p.parent for p in sorted(root.rglob("vxlapi*.dll")))
    # Support the historical bench DLL if explicitly restored locally.
    candidates.extend((local, local.parents[1] / "Dataset" / "verification" / "TRACE32"))
    return list(dict.fromkeys(candidates))


def configure_vector_dll(dll_dir=None):
    """Load the architecture-matched XL library before importing python-can."""
    import os
    import ctypes
    if os.name != "nt":
        raise RuntimeError("Vector XL requires Windows")
    name = "vxlapi64.dll" if ctypes.sizeof(ctypes.c_void_p) == 8 else "vxlapi.dll"
    explicit = dll_dir or os.environ.get("VECTOR_XL_DLL_DIR")
    errors = []
    if not explicit:
        try:
            _vector_handles.append(ctypes.WinDLL(name))
            print(f"Vector XL: {name} already loadable", flush=True)
            return
        except OSError as exc:
            errors.append(f"Windows loader: {exc}")
    for directory in vector_dll_directories(dll_dir):
        directory = directory.resolve()
        path = directory / name
        if not path.is_file():
            errors.append(f"{path}: not found")
            continue
        handle = None
        try:
            handle = os.add_dll_directory(str(directory))
            lib = ctypes.WinDLL(str(path))
        except OSError as exc:
            if handle is not None:
                handle.close()
            errors.append(f"{path}: {exc}")
            continue
        os.environ["PATH"] = str(directory) + os.pathsep + os.environ.get("PATH", "")
        _vector_handles.extend([handle, lib])
        print(f"Vector XL DLL: {path}", flush=True)
        return
    raise RuntimeError(f"Cannot load {name}; install the matching Vector XL driver or use "
                       "--vector-dll-dir. Checked: " + "; ".join(errors))


def list_can(dll_dir=None):
    """Enumerate interfaces without activating a CAN port."""
    configure_vector_dll(dll_dir)
    import can
    configs=can.detect_available_configs(interfaces=["vector"])
    for cfg in configs:
        channel=cfg.get("vector_channel_config")
        print("Vector CAN:", {**{k:cfg.get(k) for k in ("channel_index","serial","hw_type","hw_index","hw_channel")},
                              "name":getattr(channel,"name",None),
                              "physical_channel":cfg["hw_channel"]+1,
                              "on_bus":getattr(channel,"is_on_bus",None),
                              "bus_params":str(getattr(channel,"bus_params",None))},flush=True)
    return configs

def check_shared_channel(config, bitrate):
    """Require an already active Classic CAN channel with matching bitrate."""
    if config is None or not config.is_on_bus:
        raise RuntimeError("Shared Vector mode requires an active CANalyzer measurement on the selected channel")
    params=getattr(config.bus_params,"can",None)
    actual=getattr(params,"bitrate",None)
    if actual is None or abs(actual-bitrate)>=bitrate/256:
        raise RuntimeError(f"Shared Vector bitrate mismatch: active={actual}, expected={bitrate}")
    # As in python-can, zero CAN operation mode is tolerated on VN1640.
    mode=getattr(params,"can_op_mode",0)
    if mode and not (int(mode) & 1):  # XL_BUS_PARAMS_CANOPMODE_CAN20
        raise RuntimeError("Shared Vector channel is not configured for Classic CAN")
    return actual


def open_can(channel,tx,rx,source,dll_dir=None,*,app_name="CANalyzer",global_index=None,
             bitrate=500000,timeout=3.0,pad=0xCC,max_errors=8,passive_seconds=3.0,allow_quiet=False,
             shared=False):
    configs=list_can(dll_dir)
    import can
    from can.interfaces.vector import VectorBus
    if global_index is None:
        mapping=VectorBus.get_application_config(app_name,channel-1)
        print(f"Vector mapping {app_name} CH{channel}: hw_type/index/channel={mapping}",flush=True)
        selected_app,selected_channel=app_name,channel-1
        selected=[c for c in configs if (c["hw_type"],c["hw_index"],c["hw_channel"])==mapping]
    else:
        selected_app,selected_channel=None,global_index
        print(f"Vector direct global index: {global_index}",flush=True)
        selected=[c for c in configs if c["channel_index"]==global_index]
    if len(selected)!=1:
        raise RuntimeError("Cannot uniquely identify selected Vector CAN hardware channel")
    print("Selected Vector hardware:", {k:selected[0][k] for k in ("channel_index","serial","hw_type","hw_index","hw_channel")},flush=True)
    if shared:
        actual=check_shared_channel(selected[0].get("vector_channel_config"),bitrate)
        # python-can VectorBus requests init access if bitrate, timing, fd
        # or listen_only is supplied/enabled. None/False leaves the CANalyzer
        # configuration untouched. Ignore environment and config-file defaults.
        bus=can.Bus(interface="vector",app_name=selected_app,channel=selected_channel,
                    bitrate=None,timing=None,fd=False,listen_only=False,
                    receive_own_messages=False,ignore_config=True)
        if getattr(bus,"permission_mask",None)!=0:
            bus.shutdown()
            raise RuntimeError("Shared Vector port did not confirm zero init permission")
        print(f"Vector SHARED: existing bitrate={actual}; init access=0; CANalyzer configuration retained",flush=True)
    else:
        bus=can.Bus(interface="vector",app_name=selected_app,channel=selected_channel,bitrate=bitrate,
                    receive_own_messages=False,fd=False)
    print(f"Vector opened: {bus.channel_info}; bitrate={bitrate}; TX={tx:08X}; RX={rx:08X}",flush=True)
    evidence=CanEvidence(bus,can.Message,tx,rx,source,timeout,pad,max_errors,passive_seconds,allow_quiet)
    evidence.vector_mode="shared" if shared else "standalone"
    return evidence
