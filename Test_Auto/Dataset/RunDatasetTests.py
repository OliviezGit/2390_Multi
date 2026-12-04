#!/usr/bin/env python3
"""Run the prepared dataset content campaign on an explicitly authorized isolated bench.

Requires TRACE32 RCL and a configured, connected TC367DP session. No erase of
unpopulated sectors, bootloader, DFlash, UCB or HSM is requested.
"""
import argparse
import json
from pathlib import Path
import sys
import time
import socket
import subprocess
import traceback
import tempfile
import threading
import math
from datetime import datetime

if __package__:
    from .PrepareDatasetTests import ROOT, base_symbol, quote, sha, prepare, PROGRAMMED_EMPTY_CASES
    from .VerifyDatasetResults import verify, evaluate, pending_cases, ensure_campaign_contract, write_json
    from .ResolveSymbols import resolve
else:
    from PrepareDatasetTests import ROOT, base_symbol, quote, sha, prepare, PROGRAMMED_EMPTY_CASES
    from VerifyDatasetResults import verify, evaluate, pending_cases, ensure_campaign_contract, write_json
    from ResolveSymbols import resolve
from DatasetCases import value_matches, checks_match
from CanEvidence import business_can_observed, replay_dm1_timeline
import BenchImage as p
from UsbRelay import BenchPower, list_boards
from UdsBenchSecurity import BRBL_JSON_DIR, select_key_json, load_key, authorize

# =============================================================================
# BENCH CONFIGURATION -- adapt this section when porting to another test station.
# Command line arguments override these defaults; FLASH layout stays in BenchImage.
# =============================================================================
TRACE32_PORT = 20000
TRACE32_EXE = Path(r"C:\T32\bin\windows64\t32mtc.exe")
TRACE32_CONFIG = Path(r"C:\T32\config_usb.t32")
TRACE32_PROTOCOL = "TCP"
TRACE32_START_TIMEOUT = 60.0
RUNTIME_SETTLE = 5.0
K30_OFF_HOLD_SECONDS = 1.0  # after confirmed VTref OFF, never for Fast K15
RELAY_POWER_ON_TIMEOUT = 10.0
RELAY_POWER_OFF_TIMEOUT = 10.0
RELAY_SHUTDOWN_TIMEOUT = 20.0
RESTART_DM1_TIMEOUT = 20.0
WARM_RESET_TIMEOUT = 20.0
RELAY_FAST_RECOVERY_TIMEOUT = 20.0
WAIT_PROGRESS_SECONDS = 2.0
HOT_ATTACH_RETRY_SECONDS = 2.0
TRAP_REPRODUCTION_TIMEOUT = 20.0
ECC_DEGRADED_OBSERVATION_SECONDS = 60.0
ECC_FAST_DM1_ACTIVATION_SECONDS = 5.0

CAN_APP_NAME = "CANalyzer"   # Vector Hardware Config application mapping
CAN_CHANNEL = 3              # logical CANalyzer channel, one-based
CAN_GLOBAL_INDEX = None      # Resolve logical CANalyzer CH3 through Vector XL
CAN_BITRATE = 500000
CAN_PASSIVE_SECONDS = 3.0
CAN_MAX_ERRORS = 8
# +BAT restart only: count received error frames during startup, not the CAN controller TEC/REC.
# Other nodes can transmit while their normal ACK partners are not yet available.
BATTERY_STARTUP_CAN_MAX_ERRORS = 255
VECTOR_DLL_DIR = None         # Use the installed Vector XL library
UDS_TX_ID = 0x18DA1AF4       # BMS physical request
UDS_RX_ID = 0x18DAF41A       # BMS physical response
UDS_PAD_BYTE = 0xCC
UDS_TIMEOUT = 3.0
DM1_SOURCE = 0x1A
DM1_SECONDS = 3.0
# Cfg_CSnd.c App01: Message_02, CAN0, extended ID, 50 ms.
VEHICLE_CAN_ID = 0x18FF001A
VEHICLE_CAN_PERIOD = 0.050
VEHICLE_CAN_MAX_GAP = 0.075  # bench acceptance: 1.5 periods, not a released timing requirement
VEHICLE_HOLD_CYCLES = 300
# =============================================================================

def tcp_ready(port):
    """Probe the local RCL TCP listener without touching the target."""
    try:
        with socket.create_connection(("127.0.0.1", port), timeout=0.5):
            return True
    except OSError:
        return False

def connect_trace32(t32, args):
    """Reuse an available session or start local PowerView and wait for RCL."""
    if args.protocol == "UDP":
        # UDP has no connection handshake. Do not start a second GUI blindly.
        dbg = t32.connect(node="127.0.0.1", port=args.port, protocol="UDP")
        dbg.fnc("VERSION.BUILD()")
        return dbg
    if not tcp_ready(args.port):
        exe = args.trace32_exe.resolve()
        config = args.trace32_config.resolve()
        if not exe.is_file() or not config.is_file():
            raise FileNotFoundError(f"TRACE32 executable/configuration missing: {exe}, {config}")
        # Never launch a second USB debugger when an existing instance has
        # RCL disabled or is configured on a different port.
        processes = subprocess.run(
            ["tasklist.exe", "/FI", f"IMAGENAME eq {exe.name}", "/FO", "CSV", "/NH"],
            capture_output=True, text=True, check=True, timeout=10)
        if f'"{exe.name.lower()}"' in processes.stdout.lower():
            raise RuntimeError(f"{exe.name} already running but TCP {args.port} unavailable; close that instance or enable its RCL")
        import re
        cfg = config.read_text(encoding="utf-8-sig", errors="replace")
        sections = re.split(r"\r?\n\s*\r?\n", cfg)
        valid = any(re.search(r"(?im)^\s*RCL\s*=\s*NETTCP\s*$", section)
                    and re.search(rf"(?im)^\s*PORT\s*=\s*{args.port}\s*$", section)
                    for section in sections)
        if not valid:
            raise RuntimeError(f"Enable RCL=NETTCP and PORT={args.port} in {config}")
        print(f"Starting TRACE32: {exe} -c {config}", flush=True)
        process = subprocess.Popen([str(exe), "-c", str(config)], cwd=str(config.parent))
        deadline = time.monotonic() + args.start_timeout
        while not tcp_ready(args.port):
            if process.poll() is not None:
                raise RuntimeError(f"TRACE32 exited with code {process.returncode}")
            if time.monotonic() >= deadline:
                raise TimeoutError(f"TRACE32 did not open RCL TCP {args.port}; inspect PowerView")
            time.sleep(0.5)
    print(f"TRACE32 RCL TCP {args.port} available", flush=True)
    # A listening socket may precede the RCL service becoming fully ready.
    deadline = time.monotonic() + min(args.start_timeout, 15)
    while True:
        try:
            dbg = t32.connect(node="127.0.0.1", port=args.port, protocol="TCP")
            print(f"TRACE32 build: {dbg.fnc('VERSION.BUILD()')}", flush=True)
            return dbg
        except Exception as exc:
            if time.monotonic() >= deadline:
                raise RuntimeError(f"RCL handshake failed: {exc}") from exc
            time.sleep(0.5)

def initialize_target(dbg, folder, start=True):
    """Use the native MATCH TC367DP setup; initialize automatically on isolated bench."""
    script = ROOT / "C0_C/env/cenTtc2xxx/Hw/V_01_04/build/t32/tc36x.cmm"
    if not script.is_file():
        raise FileNotFoundError(script)
    print("Initializing isolated TTC2038 bench (target reset, no FLASH writes)", flush=True)
    # DO is asynchronous through RCL; wait for PRACTICE to complete.
    dbg.cmm(quote(script) + " PREPAREONLY=1 CPU=TC367DP DUALPORT=1", timeout=120)
    dbg.cmd("SYStem.Down")
    dbg.cmd("CORE.ASSIGN 1. 2.")
    dbg.cmd("CORE.select 0.")
    dbg.cmd("SYStem.Up")
    dbg.cmd("Data.LOAD.auto "+quote(folder/"TTC2038.elf")+" /NoCODE")
    if start:
        dbg.cmd("Go")
        dbg.cmd("CORE.select 1.")
        dbg.cmd("CORE.select 0.")
    print("MATCH target initialized" + ("" if start else " (held before Go)")
          + "; no FLASH programming.", flush=True)

DATASET_ENUMS = {
    name: code
    for names in (
        ("DATASET_UNCHECKED", "DATASET_VALID", "DATASET_MISSING", "DATASET_READ_ERROR",
         "DATASET_CRC_ERROR", "DATASET_COMPAT_ERROR", "DATASET_RANGE_ERROR", "DATASET_STORE_ERROR"),
        ("DATASET_SYNC_WAIT", "DATASET_SYNC_OK", "DATASET_SYNC_TIMEOUT", "DATASET_SYNC_INVALID",
         "DATASET_SYNC_VERSION"),
    )
    for code, name in enumerate(names)
}


def read_value(dbg, app, expression, aliases):
    dbg.cmd("CORE.select " + ("0." if app == "App01" else "1."))
    base = base_symbol(expression)
    key = app+"."+base
    if key in aliases:
        expression = aliases[key] + expression[len(base):]
    elif expression.startswith("m_"):
        raise ValueError("Missing qualified symbol: "+key)
    try:
        result = dbg.variable.read(expression)
        value = getattr(result, "value", result)
    except Exception as exc:
        raise RuntimeError(f"{app}: {expression}: {exc}") from exc
    if isinstance(value, str):
        if value.upper() in ("TRUE", "FALSE"):
            return int(value.upper() == "TRUE")
        if value in MATCH_PHASES:
            return MATCH_PHASES[value]
        if value in DATASET_ENUMS:
            return DATASET_ENUMS[value]
        try:
            return int(value.rstrip("."), 0)
        except ValueError:
            return float(value)
    return value if isinstance(value, float) else int(value)

def read_bytes(dbg, lo, hi):
    # Noncached PFlash alias, only complete known programmed regions.
    chunks = []
    for a in range(lo, hi, 4096):
        length = min(4096, hi-a)
        block = dbg.memory.read(dbg.address.from_string(f"D:0x{a+0x20000000:08X}"), length=length)
        if len(block) != length:
            raise RuntimeError(f"Short FLASH read at {a:#010x}")
        chunks.append(bytes(block))
    return b"".join(chunks)

def runs(data):
    addresses = sorted(data)
    if not addresses:
        return
    lo = prev = addresses[0]
    for a in addresses[1:]:
        if a != prev+1:
            yield lo, prev+1
            lo = a
        prev = a
    yield lo, prev+1

def confirm_msw(dbg, msw):
    for lo, hi in runs(msw):
        actual=read_bytes(dbg,lo,hi)
        expected=bytes(msw[a] for a in range(lo,hi))
        if actual!=expected:
            if len(actual)!=len(expected):
                raise RuntimeError(f"MSW incomplete readback at {lo:#010x}: expected {len(expected)}, read {len(actual)} bytes")
            offset=next(i for i,(a,b) in enumerate(zip(actual,expected)) if a!=b)
            raise RuntimeError(f"MSW readback mismatch at {lo+offset:#010x}: target=0x{actual[offset]:02X}, reference=0x{expected[offset]:02X}; no FLASH writes authorized")

def sector_binary(d, index):
    """Validate the complete cached-address fixture before exporting raw bytes."""
    lo, hi = p.FDS[index]
    data, entry = p.read_hex(d/f"FDS{index}.hex")
    expected, _ = p.read_hex(d/"DST.hex")
    if entry is not None or set(data) != set(range(lo,hi)):
        raise ValueError(f"Invalid FDS{index} address coverage")
    block = bytes(data[a] for a in range(lo,hi))
    if block != bytes(expected[a] for a in range(lo,hi)):
        raise ValueError(f"FDS{index} differs from DST")
    return block

def prepare_fds_flash(dbg):
    """Reuse the native, range-checked FDS FLASH setup from campaign V6."""
    # Older TriCore builds implicitly add E: to accesses when DUALPORT is ON.
    # Recreate native declarations without /DualPort, not merely the UI option.
    script = ROOT / "C0_C/env/cenTtc2xxx/Hw/V_01_04/build/t32/tc36x.cmm"
    if not script.is_file():
        raise FileNotFoundError(script)
    print("Preparing native FLASH algorithm with DUALPORT=0", flush=True)
    dbg.cmm(quote(script) + " PREPAREONLY=1 CPU=TC367DP DUALPORT=0", timeout=120)
    dbg.cmd("SYStem.Down")
    dbg.cmd("CORE.ASSIGN 1. 2.")
    dbg.cmd("CORE.select 0.")
    dbg.cmd("SYStem.Up")
    dbg.cmd("SYStem.Option.DUALPORT OFF")
    for lo, hi in p.FDS:
        addr = lo+0x20000000
        kind = dbg.fnc(f"FLASH.SECTOR.TYPE(C:0x{addr:08X})")
        size = dbg.fnc(f"FLASH.SECTOR.SIZE(C:0x{addr:08X})")
        print(f"FLASH sector C:0x{addr:08X}: type={kind!r}, size={size!r}", flush=True)
        if str(kind).strip().upper() != "TARGET" or int(size) != hi-lo:
            raise RuntimeError(f"Native FLASH declaration mismatch at {addr:#x}; no programming")


def program_pair(dbg, d, indices=(0,1), interrupt_commit=None):
    # Native TC36x FLASH.Create uses noncached C: addresses. Use the same
    # access class and address for both the reprogram window and data load;
    # /Erase avoids reading old sector contents into the staging buffer:
    # erased TC3xx PFlash can raise ECC bus errors on that read.
    # Every byte of each selected sector is provided by the validated fixture.
    if not indices or len(set(indices))!=len(indices) or any(i not in (0,1) for i in indices):
        raise ValueError("Invalid FDS selection")
    blocks = {i:sector_binary(d,i) for i in indices}
    prepare_fds_flash(dbg)
    with tempfile.TemporaryDirectory(prefix="trace32-fds-") as tmp:
        for i in indices:
            lo,hi=p.FDS[i]
            start, end = lo+0x20000000, hi-1+0x20000000
            f = Path(tmp)/f"FDS{i}.bin"
            f.write_bytes(blocks[i])
            print(f"FDS{i}: stage C:0x{start:08X}--0x{end:08X}",flush=True)
            # The native FLASH.HOOKSCRIPT executes PRACTICE. A raw RCL
            # command may return before the hook has activated virtual FLASH.
            # Run staging in a synchronous PRACTICE wrapper and verify mode.
            stage = Path(tmp)/f"StageFDS{i}.cmm"
            stage.write_text(
                f"FLASH.ReProgram C:0x{start:08X}--0x{end:08X} /Erase\n"
                "ENDDO\n", encoding="ascii")
            try:
                dbg.cmm(quote(stage), timeout=120)
                mode = str(dbg.fnc("FLASH.ProgramMODE()")).strip().upper()
                state = dbg.fnc(f"FLASH.SECTOR.STATE(C:0x{start:08X})")
                print(f"FDS{i}: mode={mode!r}, sector state={state!r}",flush=True)
                if mode != "REPROGRAM":
                    raise RuntimeError("FLASH hook did not activate REPROGRAM; refusing direct target write")
                dbg.cmd(f"Data.LOAD.Binary {quote(f)} C:0x{start:08X}")
            except Exception:
                # Do not bypass the native safety hook or commit partial staging.
                try:
                    cancel=Path(tmp)/"CancelFDS.cmm"
                    cancel.write_text("FLASH.ReProgram CANCEL\nENDDO\n",encoding="ascii")
                    dbg.cmm(quote(cancel),timeout=120)
                    print("Pending FLASH staging cancelled.",flush=True)
                except Exception as cancel_error:
                    print(f"FLASH CANCEL failed: {cancel_error}",file=sys.stderr)
                raise
            print(f"FDS{i}: commit",flush=True)
            commit=Path(tmp)/"CommitFDS.cmm"
            commit.write_text("FLASH.ReProgram OFF\nENDDO\n",encoding="ascii")
            if interrupt_commit is not None:
                # The hook takes ownership of this single native commit. Never
                # read or verify a potentially interrupted PFlash sector here.
                return interrupt_commit(dbg,commit,[(start,end)])
            timed_flash_commit(dbg, commit, f"FDS{i}")
            mode=str(dbg.fnc("FLASH.ProgramMODE()")).strip().upper()
            if mode=="REPROGRAM":
                raise RuntimeError("FLASH hook did not complete OFF; no further writes")
            if read_bytes(dbg,lo,hi) != blocks[i]:
                raise RuntimeError(f"DST readback failed at {lo:#010x}")
    print("Selected FDS sectors programmed and individually verified.", flush=True)

def restart_runtime(dbg, folder, needed, settle):
    # The single-port native CMM may reset symbols and debug access state.
    # Reuse the complete initialization sequence already proven on this bench.
    print("Reinitializing MATCH runtime and reloading ELF after FLASH",flush=True)
    initialize_target(dbg,folder)
    print(f"Stabilisation MATCH : {settle:g} s.",flush=True)
    time.sleep(settle)
    aliases=resolve(dbg,folder/"TTC2038.elf",needed)
    for app in ("App01","App02"):
        read_value(dbg,app,"m_tDataset.eStatus",aliases)
    return aliases

def capture_error_state(dbg,d,case,token,aliases,phase):
    """Observe actual MATCH error state separately from requested error bits."""
    groups=[]
    for app,expr,expected in case["checks"]:
        if not expr.endswith(".tInp.u8SetErr") or not expr.startswith("gErr_tDST"):
            continue
        block=expr.rsplit(".tInp.",1)[0]
        record={"app":app,"block":block,"expected_requested":expected}
        for key,suffix in (("requested","tInp.u8SetErr"),
                           ("active","tOut.tBehErrSta.u16ErrSta"),
                           ("internal","tOut.tBehErrSta.u16ErrReqSta"),
                           ("detected","tOut.tBehErrSta.u16ErrEveDetect"),
                           ("deleted","tOut.tBehErrSta.u16ErrEveDelete"),
                           ("process","tOut.eBehProcSta")):
            try:
                record[key]=read_value(dbg,app,block+"."+suffix,aliases)
            except Exception as exc:
                record[key+"_error"]=str(exc)
        groups.append(record)
        print(f"MATCH ERR {phase}: {record}",flush=True)
    (d/f"match_errors_{phase}.json").write_text(
        json.dumps({"case":d.name,"token":token,"phase":phase,"groups":groups},indent=2)+"\n",
        encoding="utf-8")
    return groups

def collect(dbg, d, case, token, aliases, msw, settle, require_runtime_match=False):
    time.sleep(settle)
    # Read each core separately. Retry if the first window straddles a
    # state transition, retaining the actual values for the final verdict.
    actual = []
    for _ in range(3):
        actual = [read_value(dbg,a,s,aliases) for a,s,_ in case["checks"]]
        if checks_match(actual, case["checks"]):
            break
        time.sleep(0.2)
    # In the guided mode, a failed import may indicate an unexpected erased
    # or partial sector. Stop before accessing FLASH, retaining the RAM evidence.
    if require_runtime_match and not checks_match(actual, case["checks"]):
        write_evidence(d/"unexpected_runtime.json", [
            {"app":a,"symbol":s,"expected":v,"actual":observed}
            for (a,s,v),observed in zip(case["checks"],actual)])
        raise RuntimeError("Runtime mismatch; no FLASH read attempted")
    for i,(lo,hi) in enumerate(p.FDS):
        (d/f"FDS{i}.read.bin").write_bytes(read_bytes(dbg,lo,hi))
    # Do not read unprogrammed holes (ECC risk). Evidence is a sparse set of
    # individually read, explicitly addressed MSW bytes, not a full bank dump.
    for i,(lo,hi) in enumerate(p.MSW):
        buf = bytearray(hi-lo)
        for start,end in runs({a:v for a,v in msw.items() if lo<=a<hi}):
            buf[start-lo:end-lo] = read_bytes(dbg,start,end)
        (d/f"MSW{i}.read.bin").write_bytes(buf)
    lines = [f"case={d.name}", f"token={token}"]
    lines += [f"{i}={v}" for i,v in enumerate(actual)]
    lines += ["complete=1"]
    (d/"trace32_checks.txt").write_text("\n".join(lines)+"\n", encoding="ascii")
    return actual

def resume_requires_nominal(state):
    """Authorize a resumed selection only after a recorded successful restore.

    A completed or aborted programming run may be resumed when restoration
    was verified. An aborted run additionally requires live nominal checks
    before any further FLASH writes. An uncertain restore always blocks.
    """
    if state is None:
        return False
    if state.get("restoration") != "PASS" or state.get("status") not in ("COMPLETED", "ABORTED"):
        raise ValueError("Previous programming/restoration not confirmed; inspect bench before resuming")
    return state["status"] == "ABORTED"


def check_resume_nominal(dbg, folder, manifest, aliases, msw):
    """Read back the restored nominal FDS and RAM without programming.

    Called after MSW, symbol and CAN preflight checks. A mismatch prevents
    all subsequent programming; previous evidence is not changed here.
    """
    confirm_msw(dbg, msw)
    nominal = manifest["cases"]["nominal_excel"]
    expected, _ = p.read_hex(folder/"nominal_excel"/"DST.hex")
    for lo, hi in p.FDS:
        if read_bytes(dbg, lo, hi) != bytes(expected[a] for a in range(lo, hi)):
            raise RuntimeError(f"Resume refused: nominal FDS differs at {lo:#x}")
    actual = [read_value(dbg, a, s, aliases) for a, s, _ in nominal["checks"]]
    if not checks_match(actual, nominal["checks"]):
        raise RuntimeError("Resume refused: nominal RAM/PDT not confirmed")
    print("Resume preflight: nominal FLASH/RAM and MSW confirmed; no writes.", flush=True)


def load_manifest(folder):
    m = json.loads((folder/"manifest.json").read_text(encoding="utf-8"))
    if m.get("manifest_version") != 2 or m.get("classification") != "BENCH_ONLY" or not m.get("token") or not m.get("cases") or "nominal_excel" not in m["cases"]:
        raise ValueError("Invalid manifest")
    for n,digest in m["files"].items():
        if sha(folder/n)!=digest:
            raise ValueError(f"Reference changed: {n}")
    msw, _ = p.read_hex(folder/"MSW.BMS_MultiC.hex")
    p.validate_apdb_code_crc(msw)
    if "checks" not in m["cases"]["nominal_excel"]:
        raise ValueError("Missing nominal restoration case")
    for n,case in m["cases"].items():
        if "checks" not in case:
            continue
        d=folder/n
        if sha(d/"DST.hex")!=case["dst_sha256"]:
            raise ValueError(f"Image changed: {n}")
        data,entry=p.read_hex(d/"DST.hex")
        if entry is not None or len(data)!=32768:
            raise ValueError(f"Bad complete DST: {n}")
        p.require_ranges(data,p.FDS,n)
        for i,(lo,hi) in enumerate(p.FDS):
            f=d/f"FDS{i}.hex"
            if sha(f)!=case["sector_sha256"][i] or p.read_hex(f)!=({a:data[a] for a in range(lo,hi)},None):
                raise ValueError(f"Bad sector image: {n}/{i}")
    ensure_campaign_contract(folder, m)
    return m


# Complementary tests: existing native FLASH adapter, one report, only switches.
FINAL_RESULTS = ROOT/"Test_Auto/Dataset/Generated/Results"


class EvidenceWriteError(PermissionError):
    """A complete snapshot exists, but replacing the requested path failed."""

    def __init__(self, path, snapshot, cause):
        self.path = path
        self.snapshot = snapshot
        super().__init__(f"{cause}; complete snapshot: {snapshot}")


class CampaignReportError(RuntimeError):
    """Report infrastructure failed; this is not a functional HW verdict."""

    def __init__(self, path, cause):
        self.path = path
        super().__init__(f"Report I/O: {path}: {cause}")


def write_evidence(path, value):
    """Write a unique same-directory snapshot, close it, then replace atomically.

    Never unlink the previous report to bypass a Windows sharing violation.
    Only PermissionError is retried. A complete uncommitted snapshot is
    explicitly identified on persistent replacement failure.
    """
    path = Path(path)
    payload = json.dumps(value, indent=2)+"\n"
    # Windows does not permit renaming an open NamedTemporaryFile in all modes.
    # Closing its handle first also avoids sharing one fixed .tmp across writers.
    with tempfile.NamedTemporaryFile(prefix=path.stem+".", suffix=".tmp",
                                     dir=path.parent, delete=False) as handle:
        temp = Path(handle.name)
    for attempt in range(41):
        try:
            temp.write_text(payload, encoding="utf-8")
            break
        except PermissionError:
            if attempt == 40:
                raise
            time.sleep(0.25)
    for attempt in range(41):
        try:
            temp.replace(path)
            return
        except PermissionError as exc:
            if attempt == 40:
                raise EvidenceWriteError(path,temp,exc) from exc
            if attempt == 0:
                print(f"Rapport temporairement verrouille : {path.name}. Nouvelle tentative.",flush=True)
            time.sleep(0.25)


def save_campaign_report(path, report):
    """On a locked HW JSON, retain the old report and switch to a unique JSON.

    Continue only when the recovery report, including the I/O event, is saved.
    Other evidence files (e.g. erase_native.json) never silently change path.
    """
    try:
        write_evidence(path,report)
        return path
    except EvidenceWriteError as exc:
        # Keep recovery after its original in previous_final_reports()'s lexical
        # order, including repeated recoveries of an already recovered report.
        unique = exc.snapshot.stem.rsplit(".",1)[-1]
        fallback = exc.snapshot.with_name(f"{path.stem}.recovery-{unique}.json")
        try:
            exc.snapshot.rename(fallback)
        except OSError as recovery_error:
            raise CampaignReportError(path,
                f"{recovery_error}; complete snapshot: {exc.snapshot}") from recovery_error
        report.setdefault("report_io_events",[]).append(dict(
            error=str(exc),original=str(path),recovery=str(fallback)))
        print(f"Rapport verrouille : {path}. Suite dans {fallback}",flush=True)
        try:
            write_evidence(fallback,report)
        except OSError as recovery_error:
            raise CampaignReportError(fallback,recovery_error) from recovery_error
        return fallback
    except OSError as exc:
        raise CampaignReportError(path,exc) from exc


def store_case_evidence(active_record,key,value,scope=None):
    """Keep preconditions/restorations distinct from observations under test."""
    target = active_record if scope is None else scope
    target[key] = value


def record_campaign_abort(report,active,exc):
    """Do not turn report I/O into a functional test failure or erase a verdict."""
    prior = report["results"].setdefault(active,{})
    if isinstance(exc,(CampaignReportError,EvidenceWriteError)):
        prior["infrastructure_error"] = str(exc)
        if prior.get("status") not in ("PASS","FAIL","REVIEW","BLOCKED"):
            prior.update(status="BLOCKED",detail="Report infrastructure failure")
        report["error_kind"] = "REPORT_IO"
    elif active in ("fast_kl15_restart","vehicle_mode_restart") and isinstance(exc,(KeyboardInterrupt,FastObservationIncomplete)):
        observed=prior.get("vehicle_mode",{})
        # An interrupted acquisition cannot erase a measured violation.
        violations=observed.get("violations",[]) if observed.get("observation_started") else []
        prior.update(status="FAIL" if violations else "REVIEW",
                     detail="; ".join(violations) if violations else
                     (str(exc) or "Lifecycle observation interrupted by operator"))
        report["error_kind"]=("FAST_OBSERVATION_INCOMPLETE" if active=="fast_kl15_restart"
                              else "VEHICLE_OBSERVATION_INCOMPLETE")
    else:
        prior.update(status="FAIL",detail=str(exc))
    report.update(status="ABORTED",error=str(exc),restoration="BLOCKED")


def msw_sectors(msw):
    """Only sectors addressed by the validated MSW, never FDS or BRBL."""
    p.require_ranges(msw, p.MSW, "MSW")
    size = 0x4000
    sectors = sorted({a & ~(size-1) for a in msw})
    if not sectors or any(not any(lo<=a and a+size<=hi for lo,hi in p.MSW)
                          for a in sectors):
        raise ValueError("Invalid MSW sector extent")
    return sectors


def program_msw(dbg, msw, interrupt_commit=None):
    """Reprogram addressed MSW sectors with the native V6 FLASH algorithm."""
    p.validate_apdb_code_crc(msw)
    sectors = msw_sectors(msw)
    prepare_fds_flash(dbg)
    for a in sectors:
        address = a+0x20000000
        if (str(dbg.fnc(f"FLASH.SECTOR.TYPE(C:0x{address:08X})")).strip().upper()!="TARGET"
                or int(dbg.fnc(f"FLASH.SECTOR.SIZE(C:0x{address:08X})"))!=0x4000):
            raise RuntimeError(f"MSW sector declaration mismatch {address:#x}")
    with tempfile.TemporaryDirectory(prefix="trace32-msw-") as tmp:
        tmp=Path(tmp)
        stage=tmp/"Stage.cmm"
        commit=tmp/"Commit.cmm"
        cancel=tmp/"Cancel.cmm"
        binary=tmp/"MSW.bin"
        commit.write_text("FLASH.ReProgram OFF\nENDDO\n",encoding="ascii")
        cancel.write_text("FLASH.ReProgram CANCEL\nENDDO\n",encoding="ascii")
        # Group only adjacent declared sectors; never extend to a bank boundary.
        for first,last in runs({a//0x4000:1 for a in sectors}):
            lo,hi=first*0x4000,last*0x4000
            start,end=lo+0x20000000,hi-1+0x20000000
            stage.write_text(f"FLASH.ReProgram C:0x{start:08X}--0x{end:08X} /Erase\nENDDO\n",
                             encoding="ascii")
            try:
                dbg.cmm(quote(stage),timeout=120)
                if str(dbg.fnc("FLASH.ProgramMODE()")).strip().upper()!="REPROGRAM":
                    raise RuntimeError("MSW staging not active")
                for a,b in runs({a:v for a,v in msw.items() if lo<=a<hi}):
                    binary.write_bytes(bytes(msw[k] for k in range(a,b)))
                    dbg.cmd(f"Data.LOAD.Binary {quote(binary)} C:0x{a+0x20000000:08X}")
            except BaseException:
                dbg.cmm(quote(cancel),timeout=120)
                raise
            print(f"TRACE32 : programmation MSW {start:#010x}--{end:#010x}",flush=True)
            if interrupt_commit is not None:
                return interrupt_commit(dbg,commit,[(start,end)])
            timed_flash_commit(dbg, commit, f"MSW {start:#010x}--{end:#010x}")
            if str(dbg.fnc("FLASH.ProgramMODE()")).strip().upper()=="REPROGRAM":
                raise RuntimeError("MSW FLASH commit incomplete")
    confirm_msw(dbg,msw)


def decode_ecc_trap_did(response):
    """Decode the exact App01 FD10 wire format; do not infer an FDS address from DEADD."""
    payload=bytes.fromhex(response)
    if len(payload)!=23 or payload[:3]!=b"\x62\xfd\x10":
        raise ValueError("FD10: expected positive response with exactly 20 data bytes")
    data=payload[3:]
    return dict(mask=data[0],read_status=data[1],trap_type=data[2],origin=data[3],
                core=data[4],tcn=data[5],tin=data[6],ttc_trap=data[7],
                deadd=int.from_bytes(data[8:12],"big"),
                dstr=int.from_bytes(data[12:16],"big"),
                datr=int.from_bytes(data[16:20],"big"))


def ecc_recovery_expected(indices):
    """When FDS0 is unreadable, FDS1 is not examined, including dual erase."""
    if indices not in ((0,),(1,),(0,1)):
        raise ValueError("Invalid erased FDS selection")
    core=0 if 0 in indices else 1
    return core,1<<core,{(9088+core,31),(9001+8*core,31)}


def ecc_recovery_verdict(indices,first,observation,last,boot,identity):
    """Functional evidence only; CAN cannot count otherwise invisible ECU resets."""
    core,mask,expected=ecc_recovery_expected(indices)
    errors=[]
    decoded={}
    for label,data in (("initial",first),("observation",observation),("final",last)):
        if not data:
            errors.append(label+": missing CAN evidence")
            continue
        if any(f.get("error") for f in data["frames"]):
            errors.append(label+": CAN error frames")
        dm1=[{tuple(x) for x in snap if 9000<=x[0]<=9018 or x[0] in (9088,9089)}
             for snap in data["dm1"]]
        if not dm1 or any(x!=expected for x in dm1):
            errors.append(label+": Dataset/trap DM1 mismatch")
        if any(f.get("direction")=="RX" and f.get("id")=="18FF001A"
               and f.get("extended") and not f.get("error") and not f.get("remote")
               for f in data["frames"]):
            errors.append(label+": business CAN still transmitted")
        if label=="observation":
            if data.get("duration",0)<ECC_DEGRADED_OBSERVATION_SECONDS:
                errors.append(label+": incomplete degraded RUN observation")
            # A complete two-DTC DM1 uses BAM. Check the arrival times of DM1
            # announcements as well as decoded DM1 contents; gaps are evidence
            # of lost diagnostic liveness, not a physical reset counter.
            times=[]
            for f in data["frames"]:
                if f.get("direction")!="RX" or f.get("error") or not f.get("extended") or f.get("remote"):
                    continue
                try:
                    identifier=int(f["id"],16)
                    b=bytes.fromhex(f["data"])
                    if identifier&255!=DM1_SOURCE:
                        continue
                    pgn=(identifier>>8)&0x3ffff
                    if pgn==0xFECA or (pgn==0xECFF and len(b)==8 and b[0]==0x20 and b[5:8]==b"\xca\xfe\x00"):
                        times.append(float(f["time"]))
                except (KeyError,ValueError,TypeError):
                    continue
            if len(times)<2 or max((b-a for a,b in zip(times,times[1:])),default=0)>3.0 or times[-1]-times[0]<data.get("duration",0)-4.0:
                errors.append(label+": continuous DM1 liveness not demonstrated")
            continue
        uds=data.get("uds",{})
        if uds.get("F180")!=boot.hex() or uds.get("F181")!="62f181"+identity.hex() or uds.get("F182")!="7f2222":
            errors.append(label+": identity or degraded F182 mismatch")
        try:
            did=decode_ecc_trap_did(uds.get("FD10",""))
            decoded[label]=did
            if (did["mask"],did["read_status"],did["core"],did["tcn"],did["tin"],did["ttc_trap"])!=(mask,2,core,4,6,27) or did["trap_type"] in (0,13):
                errors.append(label+": FD10 does not report the expected retained DIE and inhibit mask")
        except (ValueError,TypeError) as exc:
            errors.append(label+": "+str(exc))
    if len(decoded)==2 and decoded["initial"]!=decoded["final"]:
        errors.append("FD10 changed during degraded observation")
    return dict(functional_status="FAIL" if errors else "PASS",errors=errors,
                expected_dm1=sorted(expected),expected_core=core,expected_mask=mask,
                fd10=decoded,reset_count_proven=False,
                reset_evidence="Retained DIE consumed after detached cold boot; physical reset count not measured",
                fds1_status="NOT_CHECKED" if 0 in indices else "READ_INHIBITED")


def ecc_fast_dm1_sample(data,expected,run_at,source=DM1_SOURCE):
    """Allow only an initial empty DM1 prefix during bounded native activation.

    Use the original recorded frames, including complete BAM messages.
    Two consecutive expected DM1s are mandatory; no later disappearance
    or unexpected Dataset/trap SPN is permitted.
    """
    result=dict(status="FAIL",errors=[],initial_empty=0,matching=0,
                first_matching_seconds=None,activation_limit_seconds=ECC_FAST_DM1_ACTIVATION_SECONDS)
    try:
        timeline=replay_dm1_timeline(data["frames"],source)
        if not math.isfinite(run_at) or any(not math.isfinite(x["time"]) for x in timeline):
            raise ValueError("Invalid acquisition timestamp")
        snapshots=[{tuple(x) for x in snap} for snap in data["dm1"]]
        if [{tuple(x) for x in row["dtcs"]} for row in timeline]!=snapshots:
            raise ValueError("DM1 raw replay differs from saved snapshots")
        last_time=run_at
        for row in timeline:
            if row["time"]<last_time:
                raise ValueError("Stale or non-monotonic DM1 timestamp")
            last_time=row["time"]
            relevant={tuple(x) for x in row["dtcs"] if 9000<=x[0]<=9018 or x[0] in (9088,9089)}
            if relevant==expected:
                if result["first_matching_seconds"] is None:
                    result["first_matching_seconds"]=row["time"]-run_at
                result["matching"]+=1
            elif not row["dtcs"] and result["matching"]==0 and row["time"]-run_at<=ECC_FAST_DM1_ACTIVATION_SECONDS:
                result["initial_empty"]+=1
            else:
                result["errors"].append("Unexpected or disappearing DM1 after Fast T15")
        if result["matching"]<2:
            result["errors"].append("Fewer than two complete expected DM1s")
        if result["first_matching_seconds"] is None or result["first_matching_seconds"]>ECC_FAST_DM1_ACTIVATION_SECONDS:
            result["errors"].append("Expected DM1 not active within 5 s after observed RUN")
    except (ValueError,TypeError,KeyError) as exc:
        result["errors"].append(str(exc))
    result["status"]="FAIL" if result["errors"] else "PASS"
    return result


def ecc_transition_sample(indices,data,boot,identity,previous=None,cold=False,fast_run_at=None,source=DM1_SOURCE):
    """Check a fresh degraded diagnostic sample after a lifecycle operation.

    R_EMPTY on a MATCH soft restart is valid when the cached record and
    inhibit mask survive; a true K30 cold boot must read a new DIE record.
    """
    core,mask,expected=ecc_recovery_expected(indices)
    errors=[]
    did=None
    uds=data.get("uds",{})
    if uds.get("F180")!=boot.hex() or uds.get("F181")!="62f181"+identity.hex() or uds.get("F182")!="7f2222":
        errors.append("UDS identity or degraded F182 mismatch")
    snapshots=[{tuple(x) for x in snap if 9000<=x[0]<=9018 or x[0] in (9088,9089)}
               for snap in data.get("dm1",[])]
    fast_dm1=None
    if fast_run_at is not None:
        fast_dm1=ecc_fast_dm1_sample(data,expected,fast_run_at,source)
        errors.extend(fast_dm1["errors"])
    elif not snapshots or any(x!=expected for x in snapshots):
        errors.append("Dataset/trap DM1 mismatch")
    if any(f.get("error") for f in data.get("frames",[])):
        errors.append("CAN errors")
    if business_can_observed(data.get("frames",[])):
        errors.append("Business CAN present in degraded mode")
    try:
        did=decode_ecc_trap_did(uds.get("FD10",""))
        if (did["mask"],did["core"],did["tcn"],did["tin"],did["ttc_trap"])!=(mask,core,4,6,27) or did["trap_type"] in (0,13):
            errors.append("FD10 wrong inhibit mask or DIE")
        if did["read_status"] not in ((2,) if cold else (1,2)):
            errors.append("FD10 wrong record read status")
        if previous is not None and not cold:
            if any(did[k]!=previous[k] for k in did if k!="read_status"):
                errors.append("FD10 cached record or inhibit mask changed")
    except (ValueError,TypeError) as exc:
        errors.append(str(exc))
    result=dict(status="FAIL" if errors else "PASS",errors=errors,fd10=did,
                reset_count_proven=False)
    if fast_dm1 is not None:
        result["fast_dm1"]=fast_dm1
    return result


def nominal_ecc_sample(data,expected_uds):
    """Check nominal CAN, all Dataset/trap SPNs clear, and FD10 R_EMPTY."""
    errors=[]
    uds=data.get("uds",{})
    if any(uds.get(k)!=expected_uds[k] for k in ("F180","F181","F182")):
        errors.append("Nominal UDS identity mismatch")
    try:
        did=decode_ecc_trap_did(uds.get("FD10",""))
        if bytes.fromhex(uds["FD10"])[3:]!=bytes([0,1]+[0]*18):
            errors.append("Nominal FD10 is not empty")
    except (ValueError,TypeError) as exc:
        did=None
        errors.append(str(exc))
    if not data.get("dm1") or any(9000<=spn<=9018 or spn in (9088,9089)
            for snap in data["dm1"] for spn,_ in snap):
        errors.append("Nominal Dataset/trap DM1 mismatch")
    if any(f.get("error") for f in data.get("frames",[])):
        errors.append("CAN errors")
    if not business_can_observed(data.get("frames",[])):
        errors.append("Nominal business CAN absent")
    return dict(status="FAIL" if errors else "PASS",errors=errors,fd10=did)


def ecc_ro_verdict(before,reply,after,authorization):
    """Prove write denial at the authenticated level, not every security level."""
    if authorization.get("status")!="PASS":
        return "BLOCKED"
    # Native MATCH COM-ID access control may return SAD (33) for RO even
    # after successful SecurityAccess. A release callback may return ROOR (31).
    if reply in (b"\x7f\x2e\x31",b"\x7f\x2e\x33") and before==after:
        return "PASS"
    if reply in (b"\x7f\x2e\x7f",b"\x7f\x2e\x13"):
        return "BLOCKED" if before==after else "FAIL"
    return "FAIL"


def recovery_verification_reference(path):
    """Bind the independent CAN check to the explicit, un-restored preparation."""
    path=Path(path).resolve()
    report=json.loads(path.read_text(encoding="utf-8"))
    selected=report.get("selected",[])
    if (report.get("classification")!="BENCH_ONLY" or report.get("scope")!="recovery_preparation"
            or report.get("status")!="AWAITING_CAN_RECOVERY" or report.get("restoration")!="NOT_RUN"
            or len(selected)!=1 or selected[0] not in ERASED_CASES):
        raise ValueError("Expected an AWAITING_CAN_RECOVERY preparation report")
    setup=report.get("results",{}).get("initialisation",{})
    record=report["results"].get(selected[0],{})
    if setup.get("status")!="PASS" or record.get("status")!="PREPARED" or record.get("automatic_restoration") is not False:
        raise ValueError("Recovery preparation or nominal baseline not confirmed")
    image=Path(record["recovery_image"])
    if not image.is_file() or sha(image)!=record.get("recovery_sha256"):
        raise ValueError("Prepared DST missing or hash mismatch")
    expected=setup["can"]["actual_uds"]
    for key in ("F180","F181","F182"):
        payload=bytes.fromhex(expected[key])
        if len(payload)!=19 or payload[:3]!=bytes.fromhex("62"+key):
            raise ValueError("Invalid nominal "+key+" in preparation")
    return dict(preparation=str(path),preparation_sha256=sha(path),case=selected[0],
                dst=str(image),dst_sha256=sha(image),references=report["references"],
                expected_uds=expected)


def capture_did_window(can,seconds,extra_dids=(),probe_without_dm1=False):
    """Shared passive/UDS acquisition used on the bench and independent CAN recovery."""
    print(f"Diagnostic CAN passif : {seconds:g} s.",flush=True)
    data=passive_window(can,seconds)
    data["uds"]={}
    if (data["dm1"] or probe_without_dm1) and not any(f.get("error") for f in data["frames"]):
        for did in (0xF180,0xF181,0xF182,*extra_dids):
            try:
                data["uds"][f"{did:04X}"]=can.read_did(did).hex()
                print(f"DID {did:04X}: {data['uds'][f'{did:04X}'].upper()}",flush=True)
            except Exception as exc:
                data["uds"][f"{did:04X}_error"]=str(exc)
                print(f"DID {did:04X}: {exc}",flush=True)
        data["frames"]=list(can.frames)
        if probe_without_dm1:
            data["dm1"]=[sorted(x) for x in can.dm1]
    return data


def review_ecc_lifecycle_report(path):
    """Re-evaluate saved Fast T15 and FD10 RO evidence, never rewrite original report."""
    path=Path(path).resolve()
    report=json.loads(path.read_text(encoding="utf-8"))
    if report.get("classification")!="BENCH_ONLY" or report.get("status")!="COMPLETED" or report.get("restoration")!="PASS":
        raise ValueError("Expected completed BENCH_ONLY report with nominal restoration")
    baseline=report["results"]["initialisation"]["can"]["actual_uds"]
    boot=bytes.fromhex(baseline["F180"])
    identity=bytes.fromhex(baseline["F181"])[3:]
    review=dict(source=str(path),source_sha256=sha(path),references=report["references"],
                classification="BENCH_ONLY",scope="offline_ecc_evidence_review",results={})
    for name in ECC_LIFECYCLE_CASES:
        case=report["results"].get(name)
        if not case:
            continue
        indices=(0,) if name.endswith("FDS0") else (1,)
        steps=case["steps"]
        fast=steps["DIAG-B4b"]
        original=fast.get("status")
        checked=dict(original_status=original,status=original)
        if fast.get("can") and fast.get("phases") and steps["initial_degraded"].get("status")=="PASS":
            phase_status=fast_phase_verdict(dict(fast),expected_ready=0)
            events=fast.get("relay",[])
            power_ok=([(x["supply"],x["requested_on"]) for x in events]==[("K15",False),("K15",True)]
                      and all(x["relay_readback"].get("K30") is True
                              and x["relay_readback"].get("K15") is x["requested_on"] for x in events))
            diag=ecc_transition_sample(indices,fast["can"],boot,identity,
                        steps["initial_degraded"]["diagnostic"]["fd10"],
                        fast_run_at=fast["phases"][-1]["time"])
            checked.update(phase_status=phase_status,relay_sequence_ok=power_ok,diagnostic=diag,
                status="FAIL" if diag["status"]!="PASS" else
                       ("PASS" if phase_status=="PASS" and power_ok else "REVIEW"))
        review["results"][name]={"DIAG-B4b":checked}
        print(checked["status"],name,"DIAG-B4b offline review",flush=True)
    ro=report["results"].get("ecc_fd10_ro",{}).get("DIAG-B8")
    if ro:
        checked=dict(original_status=ro.get("status"),status="BLOCKED",
                     qualification="Write denied at authenticated level only")
        if all(k in ro for k in ("before","response","after","authorization")):
            checked["status"]=ecc_ro_verdict(bytes.fromhex(ro["before"]),
                bytes.fromhex(ro["response"]),bytes.fromhex(ro["after"]),ro["authorization"])
            if any(f.get("error") for f in ro.get("frames",[])):
                checked["status"]="FAIL"
        review["results"]["ecc_fd10_ro"]={"DIAG-B8":checked}
        print(checked["status"],"DIAG-B8 offline review",flush=True)
    if not review["results"]:
        raise ValueError("No ECC lifecycle/RO results in report")
    output=path.with_name(path.stem+".ecc-review-"+datetime.now().strftime("%Y%m%d-%H%M%S-%f")+".json")
    write_evidence(output,review)
    print("Rapport revue :",output,flush=True)
    return 0 if all(v["status"]=="PASS" for case in review["results"].values() for v in case.values()) else 1


def recover_dst_uds(args):
    """Independent boot programming and final CAN-only verification."""
    from UdsDstRecovery import (BRBL,FDR_RANGE,select_fdr,complete_image,load_boot_profile,
                                DstBootProgrammer,require_outputs)
    from CanEvidence import open_can
    read_only=bool(getattr(args,"verify_dst_flash_uds",None))
    source=None
    expected_serial=None
    if read_only:
        source_path=Path(args.verify_dst_flash_uds).resolve()
        source=json.loads(source_path.read_text(encoding="utf-8"))
        if (source.get("classification")!="BENCH_ONLY" or source.get("scope")!="uds_dst_recovery"
                or source.get("status")!="COMPLETED" or source.get("restoration")!="PASS"
                or source.get("functional_status")!="PASS"
                or any(source.get(k)!="PASS" for k in ("connect","security","fdr_validation","dst_validation","reset_ack"))):
            raise ValueError("Readback requires successful autonomous UDS recovery report")
        reference=recovery_verification_reference(source["reference"]["preparation"])
        if reference!=source["reference"]:
            raise ValueError("Recovery source reference mismatch")
        expected_serial=source["boot_identity"]["serial"]
        key_path=select_key_json(BRBL_JSON_DIR,args.uds_key_json or (BRBL_JSON_DIR/source["profile"]))
        if key_path.name!=source["profile"]:
            raise ValueError("Select the same BRBL profile as the successful recovery")
        fdr=()
        fdr_info={"status":"NOT_REQUIRED_FOR_UPLOAD"}
    else:
        reference=recovery_verification_reference(args.recover_dst_uds)
        key_path=select_key_json(BRBL_JSON_DIR,args.uds_key_json)
        fdr_path=select_fdr(BRBL,args.fdr)
        fdr_hash=sha(fdr_path)
        fdr=complete_image(fdr_path,(FDR_RANGE,),"FDR")
        if sha(fdr_path)!=fdr_hash:
            raise ValueError("FDR changed during preflight")
        fdr_info=dict(path=str(fdr_path),sha256=fdr_hash,
                      compatibility="Current local TTControl package; boot validates FDR before FDS erase")
    profile=load_boot_profile(key_path)
    dst=complete_image(reference["dst"],p.FDS,"DST")
    if sha(Path(reference["dst"]))!=reference["dst_sha256"]:
        raise ValueError("DST changed during preflight")
    FINAL_RESULTS.mkdir(parents=True,exist_ok=True)
    prefix="RecoveryReadback-" if read_only else "RecoveryUDS-"
    path=FINAL_RESULTS/(prefix+datetime.now().strftime("%Y%m%d-%H%M%S-%f")+".json")
    report=dict(classification="BENCH_ONLY",scope="uds_dst_readback" if read_only else "uds_dst_recovery",
                reference=reference,fdr=fdr_info,profile=key_path.name,status="RUNNING",restoration="NOT_RUN",
                physical_reset_count="NOT_MEASURED")
    if read_only:
        report["source"]=dict(path=str(source_path),sha256=sha(source_path))
        report["flash_readback"]={"status":"NOT_RUN"}
    def save():
        nonlocal path
        path=save_campaign_report(path,report)
    save()
    can=None
    try:
        if read_only:
            print("Lecture UDS FDS0/FDS1 seule, aucune programmation, aucun FDR.",flush=True)
        else:
            print("FDR courant :",fdr_path,flush=True)
        print("TRACE32 doit etre debranche; banc isole uniquement.",flush=True)
        relay=BenchPower(args.relay_id)
        can=open_can(args.can_channel,profile["tx"],profile["rx"],args.dm1_source,args.vector_dll_dir,
                     app_name=args.can_app,global_index=args.can_global_index,bitrate=args.can_bitrate,
                     timeout=args.uds_timeout,pad=args.uds_pad,max_errors=CAN_MAX_ERRORS,
                     passive_seconds=CAN_PASSIVE_SECONDS,allow_quiet=True,shared=args.can_shared)
        if read_only:
            # This starts from a recovered nominal ECU, not a deliberately
            # erased and powered-off target. Give MATCH its normal shutdown.
            if relay.initial!={"K30":True,"K15":True}:
                raise RuntimeError("Readback preflight requires K30/K15 ON")
            can.tx,can.rx=args.uds_tx,args.uds_rx
            before=capture_did_window(can,args.dm1_seconds,(0xFD10,),True)
            report["before_readback"]=dict(can=before,
                nominal=nominal_ecc_sample(before,reference["expected_uds"]))
            save()
            if report["before_readback"]["nominal"]["status"]!="PASS":
                raise RuntimeError("Readback preflight not nominal; no power action")
            shutdown=report["initial_shutdown"]={}
            relay.set("K15",False,shutdown)
            require_outputs(shutdown,True,False)
            quiet=wait_dm1(can,False,timeout=RELAY_SHUTDOWN_TIMEOUT,quiet=3)
            shutdown.update(dm1_quiet=quiet,frames=list(can.frames),
                            limitation="CAN silence, not a physical measurement of ECU shutdown")
            save()
            if not quiet:
                raise RuntimeError("Shutdown DM1 silence not confirmed; leave K30 ON")
        programmer=DstBootProgrammer(can,profile,fdr,dst,report,save,read_only,expected_serial)
        programmer.connect(relay)
        if read_only:
            programmer.identify_and_unlock()
            programmer.verify_flash()
            programmer.reset()
        else:
            programmer.program()
        report["boot_can"]=list(can.frames)
        save()
        can.close()
        can=None
        # Boot acknowledged reset after validated DST. Re-establish physical
        # cold power state; no debugger/FLASH intervention after this.
        if not read_only:
            power=report["final_power"]={}
            relay.set("K15",False,power)
            relay.set("K30",False,power)
            require_outputs(power,False,False)
            time.sleep(K30_OFF_HOLD_SECONDS)
            relay.set("K30",True,power)
            require_outputs(power,True,False)
            relay.set("K15",True,power)
            require_outputs(power,True,True)
        else:
            report["final_power"]={"method":"acknowledged UDS 11 01; supplies remain ON",
                                    "last_relay_readback":report["power"]["relay"][-1]["relay_readback"]}
        can=open_can(args.can_channel,args.uds_tx,args.uds_rx,args.dm1_source,args.vector_dll_dir,
                     app_name=args.can_app,global_index=args.can_global_index,bitrate=args.can_bitrate,
                     timeout=args.uds_timeout,pad=args.uds_pad,max_errors=CAN_MAX_ERRORS,
                     passive_seconds=CAN_PASSIVE_SECONDS,shared=args.can_shared)
        if not wait_dm1(can,True,timeout=RESTART_DM1_TIMEOUT):
            raise RuntimeError("No application DM1 after DST recovery")
        report["can"]=capture_did_window(can,args.dm1_seconds,(0xFD10,),True)
        verdict=nominal_ecc_sample(report["can"],reference["expected_uds"])
        report.update(status="COMPLETED",functional_status=verdict["status"],
                      restoration=verdict["status"],nominal=verdict)
        overall=verdict["status"] if not read_only or report["flash_readback"]["status"]=="PASS" else "FAIL"
        report["verification_status"]=overall
        print(overall,"FDS readback + nominal" if read_only else "DIAG-B6/B7 standalone UDS DST recovery",flush=True)
        return 0 if overall=="PASS" else 1
    except Exception as exc:
        report.update(status="ABORTED",functional_status="FAIL",error=str(exc),
                      restoration="UNKNOWN" if report.get("flash_started") or read_only else "NOT_RUN")
        if read_only and report["flash_readback"]["status"] in ("RUNNING","NOT_RUN"):
            report["flash_readback"]["status"]="NOT_COMPLETED"
        print("STOP: aucune nouvelle programmation ni reset automatique apres erreur.",flush=True)
        raise
    finally:
        try:
            if can is not None:
                if "boot_can" not in report:
                    report["boot_can"]=list(can.frames)
                can.close()
        finally:
            save()
            print("Rapport :",path,flush=True)


def verify_industrial_recovery(args,connect_can):
    """CAN only, no TRACE32 connection, no relay action, no UDS writes."""
    reference=recovery_verification_reference(args.verify_can_recovery)
    report=dict(classification="BENCH_ONLY",scope="can_recovery_verification",
                reference=reference,status="RUNNING",restoration="NOT_RUN",
                industrial_provenance="REVIEW",
                limitation="CAN proves the nominal diagnostic state, not the downloader operation or byte-for-byte FLASH")
    if args.downloader_log:
        log=Path(args.downloader_log).resolve()
        if not log.is_file():
            raise ValueError("Downloader log does not exist")
        report["downloader_log"]=dict(path=str(log),sha256=sha(log),review="NOT_REVIEWED")
    FINAL_RESULTS.mkdir(parents=True,exist_ok=True)
    path=FINAL_RESULTS/("RecoveryVerification-"+datetime.now().strftime("%Y%m%d-%H%M%S-%f")+".json")
    can=None
    try:
        can=connect_can()
        report["can"]=capture_did_window(can,args.dm1_seconds,(0xFD10,),True)
        verdict=nominal_ecc_sample(report["can"],reference["expected_uds"])
        report.update(functional_status=verdict["status"],nominal=verdict,
                      restoration=verdict["status"],status="COMPLETED")
        print(verdict["status"],"DIAG-B6/B7 CAN-only nominal recovery; downloader provenance requires log review",flush=True)
        return 0 if verdict["status"]=="PASS" else 1
    except Exception as exc:
        report.update(status="ABORTED",error=str(exc),functional_status="FAIL")
        raise
    finally:
        try:
            if can is not None:
                can.close()
        finally:
            path=save_campaign_report(path,report)
            print("Rapport :",path,flush=True)


def passive_window(can, seconds):
    can.start_window()
    can.pump(seconds)
    return dict(dm1=[sorted(x) for x in can.dm1],frames=list(can.frames))


def reopen_setup_can(previous, connect_can, record):
    """Refresh the Vector session after a setup reset, not a measured transition."""
    record.update(reason="setup_reset",closed=False,opened=False)
    previous.close()
    record["closed"]=True
    fresh=connect_can()
    record["opened"]=True
    return fresh


def target_power(dbg):
    """Read the actual debug reference power flag, not the debugger mode."""
    raw=dbg.fnc("STATE.POWER()")
    if raw is True or (type(raw) is int and raw==1):
        return True
    if raw is False or (type(raw) is int and raw==0):
        return False
    if isinstance(raw,str):
        value=raw.strip().upper()
        if value in ("TRUE","1","1."):
            return True
        if value in ("FALSE","0","0."):
            return False
    raise RuntimeError(f"STATE.POWER() non interpretable: {raw!r}")


def preflight_boot(can, initial, recover=None):
    """Require fresh CAN/BRBL identity; optionally recover a silent old MSW.

    CAN errors are not silence. Recovery is a physical cycle, never a FLASH
    operation. A missing or invalid F180 still prohibits programming.
    """
    if any(f.get("error") for f in initial["frames"]):
        raise RuntimeError("Erreurs CAN0 avant programmation")
    if not initial["dm1"] and recover is not None:
        initial=recover()
    if any(f.get("error") for f in initial["frames"]):
        raise RuntimeError("Erreurs CAN0 apres recuperation : aucune programmation")
    if not initial["dm1"]:
        raise RuntimeError("BMS absent sur CAN0: aucune programmation")
    boot=can.read_did(0xF180)
    if len(boot)!=19 or boot[:3]!=b"\x62\xf1\x80":
        raise RuntimeError("Identite BRBL invalide: aucune programmation")
    if any(f.get("error") for f in can.frames):
        raise RuntimeError("Erreurs CAN0 pendant F180 : aucune programmation")
    return boot


def power_on_timeout(relay, manual_timeout=120):
    """Only automatic ON confirmation is shortened; manual and OFF are unchanged."""
    return RELAY_POWER_ON_TIMEOUT if relay is not None else manual_timeout


def power_off_timeout(relay, shutdown=False):
    """Distinguish physical K30 removal from a complete K15 shutdown."""
    if relay is None:
        return 120.0
    return RELAY_SHUTDOWN_TIMEOUT if shutdown else RELAY_POWER_OFF_TIMEOUT


def wait_progress(label, started, now, timeout, next_notice):
    """Rate-limit console updates without adding clock reads or target operations."""
    if now >= next_notice:
        print(f"{label}: {now-started:.1f}/{timeout:g} s", flush=True)
        return now + WAIT_PROGRESS_SECONDS
    return next_notice


def wait_target_power(dbg, wanted, samples, timeout=120):
    """Wait for two matching observations; timeout never implies success."""
    started=time.monotonic()
    deadline=started+timeout
    next_notice=started+WAIT_PROGRESS_SECONDS
    label="TRACE32 POWER "+("ON" if wanted else "OFF")
    print(f"{label}: attente (max {timeout:g} s).",flush=True)
    previous=None
    stable=0
    while (now:=time.monotonic())<deadline:
        next_notice=wait_progress(label,started,now,timeout,next_notice)
        power=target_power(dbg)
        if power!=previous:
            samples.append(dict(time=time.time(),power=power))
            previous=power
        stable=stable+1 if power==wanted else 0
        if stable>=2:
            samples.append(dict(time=time.time(),power=power,confirmed=True))
            print(f"{label} confirme ({now-started:.1f} s).",flush=True)
            return
        time.sleep(0.1)
    print(f"{label}: TIMEOUT ({timeout:g} s).",flush=True)
    raise TimeoutError("TRACE32 : alimentation "+("ON" if wanted else "OFF")
                       +" non détectée. Arrêt sans nouvelle programmation.")


def target_state(dbg):
    """Supplementary debug connector observations; not proof of RUN."""
    state={"power":target_power(dbg)}
    for fn in ("STATE.TARGET()","STATE.VREF()","STATE.RESET()"):
        try:
            state[fn]=str(dbg.fnc(fn))
        except Exception as exc:
            state[fn+"_error"]=str(exc)
    return state


def hold_confirmed_k30_off(dbg, record):
    """Keep K30 off after confirmed VTref loss; refuse early re-energization."""
    hold = record["k30_off_hold"] = dict(requested_seconds=K30_OFF_HOLD_SECONDS,
                                         status="RUNNING")
    start = time.monotonic()
    try:
        if target_power(dbg):
            raise RuntimeError("K30: alimentation revenue avant la decharge")
        time.sleep(K30_OFF_HOLD_SECONDS)
        if target_power(dbg):
            raise RuntimeError("K30: alimentation revenue pendant la decharge")
        hold["status"] = "PASS"
    except BaseException as exc:
        hold.update(status="FAIL", error=str(exc))
        raise
    finally:
        hold["elapsed_seconds"] = time.monotonic() - start


def initialise_relay_power(dbg, relay, record, settle):
    """Establish a cold initial state, irrespective of initial HID outputs."""
    record.update(initial=target_state(dbg), initial_outputs=dict(relay.initial),
                  off=[], on=[], status="RUNNING")
    print("Initialisation relais : K15 OFF, K30 OFF.",flush=True)
    # No FLASH operation has been started by this campaign.
    dbg.cmd("SYStem.Down")
    relay.set("K15",False,record)
    relay.set("K30",False,record)
    if record["relay"][-1]["relay_readback"]!={"K30":False,"K15":False}:
        raise RuntimeError("Initialisation relais : les deux sorties doivent etre OFF")
    wait_target_power(dbg,False,record["off"],timeout=power_off_timeout(relay))
    record["off_state"]=target_state(dbg)
    if record["off_state"]["power"]:
        raise RuntimeError("Initialisation relais : coupure non maintenue")
    # The same K30 discharge guard is used by every cold power cycle.
    hold_confirmed_k30_off(dbg, record)
    print("TRACE32 : POWER OFF confirme. K30 ON, puis K15 ON.",flush=True)
    relay.set("K30",True,record)
    if record["relay"][-1]["relay_readback"]!={"K30":True,"K15":False}:
        raise RuntimeError("Initialisation relais : etat K30 ON / K15 OFF non confirme")
    time.sleep(0.2)
    relay.set("K15",True,record)
    if record["relay"][-1]["relay_readback"]!={"K30":True,"K15":True}:
        raise RuntimeError("Initialisation relais : les deux sorties doivent etre ON")
    wait_target_power(dbg,True,record["on"],timeout=power_on_timeout(relay))
    record["on_state"]=target_state(dbg)
    print(f"Stabilisation initiale MATCH : {settle:g} s.",flush=True)
    time.sleep(settle)
    if not target_power(dbg):
        raise RuntimeError("Initialisation relais : alimentation perdue au demarrage")
    record["status"]="PASS"
    print("TRACE32 : POWER ON confirme; verification CAN/BRBL.",flush=True)


def wait_dm1(can, present, timeout=90, quiet=3):
    """Observe complete DM1, with no UDS traffic during a power transition."""
    can.start_window()
    start=last=time.monotonic()
    next_notice=start+WAIT_PROGRESS_SECONDS
    label="DM1 attendu" if present else "Silence DM1 attendu"
    print(f"{label} (max {timeout:g} s).",flush=True)
    count=0
    while (now:=time.monotonic())-start<timeout:
        next_notice=wait_progress(label,start,now,timeout,next_notice)
        can.receive(0.1)
        if len(can.dm1)>count:
            last=time.monotonic()
            count=len(can.dm1)
            if present:
                print(f"DM1 recu ({last-start:.1f} s).",flush=True)
                return True
        if not present and time.monotonic()-last>=quiet:
            print("Silence DM1 confirme.",flush=True)
            return True
    print(f"{label}: TIMEOUT ({timeout:g} s).",flush=True)
    return False


def wait_battery_dm1(can, record, timeout=RESTART_DM1_TIMEOUT):
    """Allow a bounded startup error window for the selected +BAT test only.

    The first complete DM1 is a liveness observation, not a clean CAN verdict.
    Keep the raw startup frames even if the reception limit is reached, and
    restore the original protection before any subsequent UDS/DM1 check.
    """
    previous_limit=can.max_errors
    can.max_errors=BATTERY_STARTUP_CAN_MAX_ERRORS
    try:
        return wait_dm1(can,True,timeout=timeout)
    finally:
        record["dm1_after"]=dict(dm1=[sorted(x) for x in can.dm1],
            frames=list(can.frames),error_limit=BATTERY_STARTUP_CAN_MAX_ERRORS,
            error_frames=sum(bool(f.get("error")) for f in can.frames))
        can.max_errors=previous_limit


# MATCH ItfCoreTypes.h, EMainPhase. Never infer a phase from CAN silence.
MATCH_PHASES = {name:i for i,name in enumerate((
    "MAIN_SAFETY_PRE_START","MAIN_APP_PRE_START","MAIN_CORE_CAN_PREPARE",
    "MAIN_CORE_COM_READY","MAIN_CORE_START_UP","MAIN_APP_START_UP",
    "MAIN_CORE_INIT","MAIN_APP_INIT","MAIN_APP_RUN","MAIN_APP_SHUT_DOWN",
    "MAIN_CORE_SHUT_DOWN","MAIN_CORE_EXIT","MAIN_CORE_DEBUG"))}
APPS=("App01","App02")
PHASE_NEEDED={a+".g_ePhase" for a in APPS}
VEHICLE_NEEDED={a+".m_u16BenchK15OffCycles" for a in APPS}
SYNC_NEEDED={"App01.gDb_tRamSharedParameters",
             "App02.gDbSync_tRamSharedParameters",
             "App02.gDb_tRamDatasetStatusApp02",
             "App01.gDbSync_tRamDatasetStatusApp02"}
FINAL_CASES=(
    "dst_only_preservation","msw_only_preservation",
    "vehicle_mode_restart","kl15_shutdown_restart","fast_kl15_restart","battery_cut_restart",
    "restart_App01_crc","restart_App02_crc",
    "warm_reset_nominal","warm_reset_App01_crc","warm_reset_App02_crc",
    *PROGRAMMED_EMPTY_CASES,
    "erased_FDS0","erased_FDS1","erased_FDS0_FDS1",
    "independent_core_reset_App01","independent_core_reset_App02",
    "sync_loss_after_ack","interrupted_DST_between_sectors",
    "interrupted_DST_active_write","interrupted_MSW_active_write",
    "uds_nvm_persistence","ecc_degraded_FDS0","ecc_degraded_FDS1","ecc_fd10_ro")
ECC_LIFECYCLE_CASES=("ecc_degraded_FDS0","ecc_degraded_FDS1")
ECC_REMAINING_CASES=(*ECC_LIFECYCLE_CASES,"ecc_fd10_ro")
ERASED_CASES=("erased_FDS0","erased_FDS1","erased_FDS0_FDS1")
# Direct silicon reset writes are not part of the permitted MATCH interface.
UNSUPPORTED_RESET_CASES = {"independent_core_reset_App01", "independent_core_reset_App02"}
# UDS 11 03 contract: App01 announces the restart, App02 runs its native controlled shutdown.
WARM_RESET_SCOPE = "App01+App02"
EXPERIMENTAL_CASES = set(ERASED_CASES) | set(ECC_REMAINING_CASES) | UNSUPPORTED_RESET_CASES | {
    "interrupted_DST_active_write", "interrupted_MSW_active_write",
    "sync_loss_after_ack","uds_nvm_persistence",
}
# Explicit remaining qualification scope; never repeat the standard matrix.
REMAINING_CASES=("uds_nvm_persistence","sync_loss_after_ack",
                 "interrupted_DST_active_write","interrupted_MSW_active_write",
                 *ERASED_CASES)
STANDARD_FINAL_CASES = tuple(n for n in FINAL_CASES if n not in EXPERIMENTAL_CASES)
# Routine physical power transitions only: no active FLASH interruption,
# physically erased sectors or independent silicon reset.
RELAY_POWER_CASES = (
    "vehicle_mode_restart","kl15_shutdown_restart","fast_kl15_restart",
    "battery_cut_restart","restart_App01_crc","restart_App02_crc",
    *PROGRAMMED_EMPTY_CASES,"interrupted_DST_between_sectors",
)
# Earlier campaigns did not measure MATCH phases, VTref or active writes.
# Their genuine independent-content checks remain valid for identical inputs.
LEGACY_PASS_CASES={"dst_only_preservation","msw_only_preservation"}
FINAL_EVIDENCE_VERSION=4
# The previous battery PASS proved CAN/UDS, but RAM/FLASH was checked after reset.
# Keep unrelated historical verdicts valid; require stronger evidence only here.
BATTERY_RESTART_REQUIRED=("off_confirmed","on_confirmed","live_readback","clean_can")


# Native UDS scalar test parameters; only these two may differ at explicitly
# authorized recovery entry. Never relax any other RAM, PDT or FLASH check.
UDS_NVM_ITEMS=(("App01",0x0016,"gDb_tNvParamGeneral_1.u8NewVariable_1"),
               ("App02",0x0022,"gDb_tNvParamGeneral_2.u8NewVariable"))


def uds_recovery_mismatches(checks):
    allowed={(app,symbol) for app,_,symbol in UDS_NVM_ITEMS}
    return [c for c in checks if not value_matches(c["actual"],c["expected"])
            and ((c["app"],c["symbol"]) not in allowed
                 or type(c["actual"]) is not int or not 0<=c["actual"]<=255)]


def select_final_cases(selection,references,reports):
    """Select named cases or latest unresolved verdicts for identical inputs."""
    if selection in (None,"all"):
        return list(STANDARD_FINAL_CASES)
    if selection=="ecc_remaining":
        return list(ECC_REMAINING_CASES)
    if selection=="remaining":
        return list(REMAINING_CASES)
    if selection=="power":
        return list(RELAY_POWER_CASES)
    if selection=="erased":
        return list(ERASED_CASES)
    if selection=="blank":
        return list(PROGRAMMED_EMPTY_CASES)
    if selection=="pending":
        latest={}
        for report in reports:
            if report.get("references")!=references:
                continue
            version=report.get("evidence_version",0)
            for name,result in report.get("results",{}).items():
                if name in FINAL_CASES and result.get("status") in ("PASS","FAIL","REVIEW","BLOCKED"):
                    if version==FINAL_EVIDENCE_VERSION or name in LEGACY_PASS_CASES:
                        # Previous reset PASS results used a different phase contract.
                        if (name.startswith("warm_reset_") and result["status"]=="PASS"
                                and result.get("warm_reset",{}).get("reset_scope")!=WARM_RESET_SCOPE):
                            latest[name]="REVIEW"
                            continue
                        if (name=="battery_cut_restart" and result["status"]=="PASS"
                                and not all(result.get("transition",{}).get(
                                    "battery_restart_evidence",{}).get(k) is True
                                    for k in BATTERY_RESTART_REQUIRED)):
                            latest[name]="REVIEW"
                            continue
                        # A failed restoration cannot validate a modified target.
                        if (result["status"]=="PASS" and
                                report.get("restoration")!="PASS" and
                                report.get("results",{}).get(name+"_restoration",{}).get("status")!="PASS"):
                            latest[name]="REVIEW"
                        else:
                            latest[name]=result["status"]
        return [name for name in STANDARD_FINAL_CASES if latest.get(name)!="PASS"]
    names=list(dict.fromkeys(x.strip() for x in selection.split(",")))
    if not names or any(x not in FINAL_CASES for x in names):
        raise ValueError("Unknown final HW case: "+selection)
    if UNSUPPORTED_RESET_CASES.intersection(names):
        raise ValueError("Independent core reset is blocked: no qualified native MATCH reset interface")
    return [name for name in FINAL_CASES if name in names]


def previous_final_reports(directory):
    reports=[]
    for path in sorted(directory.glob("HW-*.json")):
        try:
            value=json.loads(path.read_text(encoding="utf-8"))
            if isinstance(value,dict):
                reports.append(value)
        except (OSError,ValueError):
            continue
    return reports


def optional_fnc(dbg,expression):
    """Preserve diagnostic errors rather than manufacturing a zero."""
    try:
        return {"value":str(dbg.fnc(expression))}
    except Exception as exc:
        return {"error":str(exc)}


def phase_sample(dbg,aliases):
    sample=dict(time=time.time(),power=target_power(dbg),
                reset=optional_fnc(dbg,"STATE.RESET()"),apps={})
    if not sample["power"]:
        return sample
    for app in APPS:
        entry=sample["apps"].setdefault(app,{})
        # A failed Ready read must not discard a successfully sampled phase.
        for key,symbol in (("phase","g_ePhase"),("ready","m_boReady")):
            try:
                entry[key]=read_value(dbg,app,symbol,aliases)
            except Exception as exc:
                entry[key+"_error"]=str(exc)
    return sample


def sync_injection_observation(samples, consumer):
    """Distinguish a transient owner write from a demonstrated receiver effect.

    A receiver latch is evidence of a loss reaction, not proof of an actual
    MATCH transport outage. No observation is not a functional ECU failure.
    """
    owner_invalidated=any(s["owner_valid"]==0 for s in samples)
    consumer_invalidated=any(s["consumer_valid"]==0 for s in samples)
    consumer_revoked=any(s["consumer_revoked"]==1
                         and s["phase"]["apps"].get(consumer,{}).get("ready")==0
                         for s in samples)
    return dict(owner_invalidated=owner_invalidated,
                consumer_invalidation_observed=consumer_invalidated,
                consumer_revocation_observed=consumer_revoked,
                status="REVIEW" if consumer_invalidated or consumer_revoked else "BLOCKED")


def phase_history(samples):
    """Summarize only observed transitions, independently for each application."""
    history={app:[] for app in APPS}
    for sample in samples:
        for app in APPS:
            phase=sample.get("apps",{}).get(app,{}).get("phase")
            if phase is not None and (not history[app] or history[app][-1]!=phase):
                history[app].append(phase)
    return history


def shutdown_observed(samples):
    return all(9 in phases for phases in phase_history(samples).values())


def battery_restart_checks(record, post):
    """Require a confirmed physical power cycle and live nominal readback.

    Unlike KL15 shutdown, abrupt +BAT loss need not traverse MATCH shutdown
    phases. Only the autonomous boot and its resulting state are qualified.
    Startup error frames remain separate from the final clean CAN evidence.
    """
    def confirmed(key,wanted):
        return (any(s.get("power") is wanted and s.get("confirmed") is True
                    for s in record.get(key,[]))
                and record.get(key+"_state",{}).get("power") is wanted)
    sample=post.get("fast_debugger_preflight",{}).get("phase_sample",{})
    ram=post.get("ram_flash",{})
    checks=ram.get("checks",[])
    can=post.get("can",{})
    frames=can.get("frames",[])
    final=post.get("final_state",{})
    return dict(
        off_confirmed=confirmed("off",False),
        on_confirmed=(confirmed("on",True)
                      and record.get("final_state",{}).get("power") is True
                      and bool(record.get("dm1_after",{}).get("dm1"))),
        live_readback=(sample.get("power") is True
                       and all(sample.get("apps",{}).get(a,{}).get("phase")==8
                               and sample.get("apps",{}).get(a,{}).get("ready")==1
                               for a in APPS)
                       and ram.get("setup_reset") is False
                       and ram.get("msw_match") is True and ram.get("fds_match") is True
                       and bool(checks) and all(value_matches(c["actual"], c["expected"]) for c in checks)
                       and final.get("power") is True
                       and final.get("STATE.TARGET()","").strip().lower()=="running"),
        clean_can=(can.get("status")=="PASS" and bool(can.get("dm1"))
                   and bool(frames) and not any(f.get("error") for f in frames)))


def cold_shutdown_verdict(record, post):
    """Qualify a complete power cycle without requiring every sampled phase.

    CORE_SHUT_DOWN/CORE_EXIT is positive evidence of leaving RUN, not
    evidence that APP_SHUT_DOWN itself was captured. A missed phase 9
    is acceptable only for a complete OFF/ON cycle with live readback.
    """
    samples=record.get("phases",[])
    # Only use observations before the first measured loss of VTref.
    before=[]
    for sample in samples:
        if sample.get("power") is False:
            break
        before.append(sample)
    history=phase_history(before)
    left_run=all(phases and phases[0]==8
                 and any(p in (9,10,11) for p in phases[1:])
                 and all(p in (9,10,11) for p in phases[1:])
                 for phases in history.values())
    def confirmed_power(key,wanted):
        return any(s.get("power") is wanted and s.get("confirmed") is True
                   for s in record.get(key,[]))
    off_confirmed=(confirmed_power("off",False)
                   and record.get("off_state",{}).get("power") is False
                   and any(s.get("power") is False for s in samples))
    on_confirmed=(confirmed_power("on",True)
                  and record.get("on_state",{}).get("power") is True
                  and record.get("final_state",{}).get("power") is True)
    final=post.get("fast_debugger_preflight",{}).get("phase_sample",{})
    ram=post.get("ram_flash",{})
    checks=ram.get("checks",[])
    can=post.get("can",{})
    dm1=record.get("dm1_after",{})
    live_readback=(final.get("power") is True
                   and all(final.get("apps",{}).get(a,{}).get("phase")==8 for a in APPS)
                   and ram.get("setup_reset") is False
                   and ram.get("msw_match") is True and ram.get("fds_match") is True
                   and bool(checks) and all(value_matches(c["actual"], c["expected"]) for c in checks)
                   and can.get("status")=="PASS" and bool(dm1.get("dm1"))
                   and not any(f.get("error") for f in dm1.get("frames",[]))
                   and not any(f.get("error") for f in can.get("frames",[])))
    record["cold_shutdown_evidence"]=dict(left_run=left_run,off_confirmed=off_confirmed,
        on_confirmed=on_confirmed,live_readback=live_readback,
        app_shutdown_captured={a:9 in history[a] for a in APPS})
    return "PASS" if all((left_run,off_confirmed,on_confirmed,live_readback)) else "REVIEW"


def restart_observed(samples):
    """A RUN sample alone is not evidence that shutdown/reinitialization ran."""
    for app,phases in phase_history(samples).items():
        if not phases or phases[0]!=8 or 9 not in phases:
            return False
        tail=phases[phases.index(9)+1:]
        if not tail or tail[-1]!=8 or not any(0<=p<=7 for p in tail[:-1]):
            return False
    return True


class FastObservationIncomplete(RuntimeError):
    """The operator or acquisition did not complete; not a Dataset failure."""


def fast_console_confirmed():
    """Non-blocking Enter detection in the Windows interactive terminal."""
    import msvcrt
    while msvcrt.kbhit():
        if msvcrt.getwch() in ("\r","\n"):
            return True
    return False


def observe_fast_cycle(dbg, aliases, record, confirmed=None, timeout=120, relay=None):
    """Signal KL15 ON on the first observed native shutdown, then record confirmation.

    With the temporary RUN hold, a fixed one-second pulse does not exercise
    native Fast T15. Manual reaction time and polling can still miss the
    restart window; a missed window is not a qualified Fast T15.
    """
    if relay is None and confirmed is None:
        if not sys.stdin.isatty():
            raise FastObservationIncomplete("Fast T15 requires an interactive Windows terminal")
        confirmed=fast_console_confirmed
    start=time.monotonic()
    next_notice=start+WAIT_PROGRESS_SECONDS
    last=None
    record["operator_confirmed"]=False
    record["on_prompt"]=None
    if relay is None:
        print("\nACTION : KL15 OFF. Laisser +BAT ON. Attendre le signal KL15 ON.",flush=True)
        print("Au signal, remettre KL15 ON IMMEDIATEMENT, puis appuyer sur ENTREE.",flush=True)
    else:
        relay.set("K15", False, record)
    while time.monotonic()-start<timeout:
        try:
            sample=phase_sample(dbg,aliases)
        except Exception as exc:
            # Unknown power/read access is not a measured power loss or RUN.
            sample=dict(time=time.time(),power=None,apps={},error=str(exc))
        record["phases"].append(sample)
        state=(sample.get("power"),tuple(sample["apps"].get(a,{}).get("phase") for a in APPS))
        now=time.monotonic()
        # Signal immediately, before any report I/O or other slow work.
        # If power is already gone, request recovery rather than waiting
        # indefinitely for a phase that cannot now be sampled.
        if record["on_prompt"] is None:
            reason=None
            if state[0] is True and any(p in (9,10,11) for p in state[1]):
                reason="shutdown"
            elif state[0] is False:
                reason="power_lost"
            if reason:
                record["on_prompt"]=dict(time=time.time(),reason=reason,
                    power=state[0],phases=dict(zip(APPS,state[1])))
                if relay is None:
                    print("\n>>> KL15 ON MAINTENANT ! Puis ENTREE. <<<",flush=True)
                else:
                    relay.set("K15", True, record)
                if reason=="power_lost":
                    print("VTref deja OFF : recuperation, Fast T15 non qualifie.",flush=True)
        if state!=last or now>=next_notice:
            print("Fast T15 acquisition:",state,
                  ("; relais automatique" if relay is not None else
                    "; ENTREE apres KL15 ON" if record["on_prompt"] else "; attendre signal ON"),flush=True)
            last=state
            next_notice=now+WAIT_PROGRESS_SECONDS
        if (record["on_prompt"] is not None if relay is not None else confirmed()):
            record["operator_confirmed"]=True
            record["operator_confirmation_time"]=time.time()
            record["observation_seconds"]=time.monotonic()-start
            return
        time.sleep(0.02)
    record["observation_seconds"]=time.monotonic()-start
    if relay is not None and record["on_prompt"] is None:
        relay.set("K15", True, record)
    raise FastObservationIncomplete("Fast T15: transition automatique non observee; essai non qualifie"
                                    if relay is not None else
                                    "Fast T15: confirmation ENTREE absente; essai non qualifie")


def observe_fast_recovery(dbg, aliases, record, timeout=45, expected_ready=1):
    """Continue live phase sampling immediately after KL15 ON, before CAN waits.

    Never reset, attach or reload symbols here. An unobserved initialization
    phase remains REVIEW under the existing fast_phase_verdict contract.
    """
    started=time.monotonic()
    deadline=started+timeout
    next_notice=started+WAIT_PROGRESS_SECONDS
    record["post_on_observation"]="TIMEOUT"
    while (now:=time.monotonic())<deadline:
        try:
            sample=phase_sample(dbg,aliases)
        except Exception as exc:
            sample=dict(time=time.time(),power=None,apps={},error=str(exc))
        record["phases"].append(sample)
        if sample.get("power") is False:
            record["post_on_observation"]="POWER_LOST"
            return
        if sample.get("power") is True and all(
                sample.get("apps",{}).get(a,{}).get("phase")==8 and
                sample.get("apps",{}).get(a,{}).get("ready")==expected_ready for a in APPS):
            record["post_on_observation"]="RUN_READY"
            return
        next_notice=wait_progress("Fast T15 reprise RUN",started,now,timeout,next_notice)
        time.sleep(0.02)


def fast_phase_verdict(record, expected_ready=1):
    """Require observed restart, expected Ready and no sampled reset/power loss."""
    samples=record["phases"]
    if (not samples or not record.get("operator_confirmed")
            or (record.get("on_prompt") or {}).get("reason")!="shutdown"):
        return "REVIEW"
    no_loss=(all(s.get("power") is True for s in samples)
             and all(s.get("power") is True for s in record.get("on",[]))
             and record.get("before_final_attach",{"power":True}).get("power") is True
             and not record.get("final_debugger",{}).get("attach"))
    no_reset=all(str(s.get("reset",{}).get("value","")).strip().upper()
                 in ("FALSE","0","0.") for s in samples)
    record["fast_without_observed_power_loss"]=no_loss
    ready=samples[-1].get("apps",{})
    ok=(no_loss and no_reset and restart_observed(samples)
        and all(ready.get(a,{}).get("ready")==expected_ready for a in APPS))
    return "PASS" if ok else "REVIEW"


def vehicle_sample(dbg,aliases):
    """Observe the task-local OFF counters as evidence of a real manoeuvre."""
    sample=phase_sample(dbg,aliases)
    if sample["power"]:
        for app in APPS:
            entry=sample["apps"][app]
            try:
                entry["off_cycles"]=read_value(dbg,app,"m_u16BenchK15OffCycles",aliases)
            except Exception as exc:
                entry["off_cycles_error"]=str(exc)
    return sample


def vehicle_can_timing(frames, duration):
    """Use only the configured ECU cyclic TX as seen on CAN0 by Vector.

    A gap over 1.5 periods is a bench timing violation, not proof of its
    cause. Unknown or inadequate timestamp coverage cannot qualify a PASS.
    """
    times=[f.get("time") for f in frames
           if f.get("direction")=="RX" and f.get("id","").upper()==f"{VEHICLE_CAN_ID:08X}"
           and f.get("extended") is True and not f.get("error") and not f.get("remote")]
    valid=all(isinstance(t,(int,float)) and math.isfinite(t) for t in times)
    gaps=[b-a for a,b in zip(times,times[1:])] if valid else []
    ordered=valid and bool(gaps) and all(g>0 for g in gaps)
    span=(times[-1]-times[0]) if ordered else 0.0
    return dict(id=f"{VEHICLE_CAN_ID:08X}",period_ms=VEHICLE_CAN_PERIOD*1000,
                max_allowed_gap_ms=VEHICLE_CAN_MAX_GAP*1000,
                count=len(times),span_seconds=span,capture_seconds=duration,
                coverage_ok=bool(ordered and duration>=3.0 and span>=duration-0.2
                                 and span<=duration+0.2),
                max_gap_ms=max(gaps)*1000 if ordered else None,
                excessive_gaps=sum(g>VEHICLE_CAN_MAX_GAP for g in gaps) if ordered else None,
                error_frames=sum(bool(f.get("error")) for f in frames))


def vehicle_verdict(record):
    """Classify measured violations separately from incomplete observations."""
    samples=record["phases"]
    timing=record.get("cyclic_can",{})
    errors=[]
    missing=[]
    for sample in samples:
        if sample.get("power") is False:
            errors.append("VTref loss")
        elif sample.get("power") is not True:
            missing.append("power unavailable")
        reset=str(sample.get("reset",{}).get("value","")).strip().upper()
        if reset in ("TRUE","1","1."):
            errors.append("reset observed")
        elif reset not in ("FALSE","0","0."):
            missing.append("reset unavailable")
        for app in APPS:
            e=sample.get("apps",{}).get(app,{})
            for key,expected in (("phase",8),("ready",1)):
                value=e.get(key)
                if value is None:
                    missing.append(app+" "+key+" unavailable")
                elif value!=expected:
                    errors.append(app+" "+key+" changed")
            count=e.get("off_cycles")
            if count is None:
                missing.append(app+" counter unavailable")
            elif not 0<=count<VEHICLE_HOLD_CYCLES:
                errors.append(app+" hold exhausted or counter invalid")
    if timing.get("error_frames") or timing.get("excessive_gaps"):
        errors.append("CAN0 error frame or cyclic gap exceeds 75 ms")
    if not timing.get("coverage_ok"):
        missing.append("insufficient cyclic CAN timestamp coverage")
    if record.get("capture_error"):
        missing.append("CAN receiver failure")
    if not record.get("operator_confirmed"):
        missing.append("operator confirmation absent")
    for app in APPS:
        counts=[s.get("apps",{}).get(app,{}).get("off_cycles") for s in samples]
        if not counts or counts[0]!=0 or counts[-1]!=0 or not any(
                n is not None and 0<n<VEHICLE_HOLD_CYCLES for n in counts):
            missing.append(app+" OFF then ON not demonstrated")
    dm1=record.get("dm1",[])
    if not dm1:
        missing.append("no complete DM1 during observation")
    elif any(9000<=n<=9018 for snap in dm1 for n,f in snap):
        errors.append("Dataset DTC during observation")
    record["violations"]=sorted(set(errors))
    record["incomplete"]=sorted(set(missing))
    return "FAIL" if errors else ("REVIEW" if missing else "PASS")


def observe_vehicle_cycle(dbg,can,aliases,record,confirmed=None,timeout=120,relay=None):
    """Read both cores while a single independent receiver captures CAN0.

    No UDS requests, reset, symbol reload or FLASH operations in this window.
    The receiver owns the CAN object until joined, including on interruption.
    """
    if relay is None and confirmed is None:
        if not sys.stdin.isatty():
            raise FastObservationIncomplete("Vehicle Mode requires an interactive Windows terminal")
        confirmed=fast_console_confirmed
    record.update(phases=[],operator_confirmed=False,observation_started=False)
    first=vehicle_sample(dbg,aliases)
    record["phases"].append(first)
    if any(first["apps"].get(a,{}).get("phase")!=8
           or first["apps"].get(a,{}).get("ready")!=1
           or first["apps"].get(a,{}).get("off_cycles")!=0 for a in APPS):
        raise FastObservationIncomplete("Vehicle Mode: require both RUN, Dataset ready, K15 ON counters zero")
    can.start_window()
    stop=threading.Event()
    start=time.monotonic()
    def receiver():
        try:
            while not stop.is_set():
                can.receive(0.05)
        except Exception as exc:
            record["capture_error"]=str(exc)
    worker=threading.Thread(target=receiver,name="vehicle-can-rx")
    worker.start()
    try:
        # Capture a nominal prefix before requesting any physical action.
        time.sleep(1.0)
        baseline=vehicle_can_timing(list(can.frames),time.monotonic()-start)
        record["cyclic_can_baseline"]=baseline
        if (record.get("capture_error") or baseline["count"]<10
                or baseline["max_gap_ms"] is None or baseline["excessive_gaps"]
                or baseline["error_frames"]):
            raise FastObservationIncomplete("Vehicle Mode: CAN0 50 ms baseline absent or irregular; no manoeuvre requested")
        record["observation_started"]=True
        auto_on = None
        if relay is None:
            print("\nACTION : KL15 OFF environ 1 s puis ON, +BAT ON. ENTREE apres retour ON.",flush=True)
        else:
            relay.set("K15", False, record)
            auto_on = time.monotonic() + 1.0
        deadline=time.monotonic()+timeout
        last=None
        next_notice=0
        post_until=None
        while time.monotonic()<deadline:
            try:
                sample=vehicle_sample(dbg,aliases)
            except Exception as exc:
                sample=dict(time=time.time(),power=None,apps={},error=str(exc))
            record["phases"].append(sample)
            now=time.monotonic()
            state=tuple((sample["apps"].get(a,{}).get("phase"),
                         sample["apps"].get(a,{}).get("ready"),
                         sample["apps"].get(a,{}).get("off_cycles")) for a in APPS)
            # Do not print on every counter increment.
            mode=tuple((p,r,None if c is None else c>0) for p,r,c in state)
            if mode!=last or now>=next_notice:
                print("Vehicle Mode (phase, ready, OFF cycles):",state,flush=True)
                last=mode
                next_notice=now+WAIT_PROGRESS_SECONDS
            if record.get("capture_error"):
                raise FastObservationIncomplete("Vehicle Mode: CAN acquisition failed")
            if auto_on is not None and now >= auto_on:
                relay.set("K15", True, record)
                auto_on = None
            completed = auto_on is None if relay is not None else confirmed()
            if post_until is None and completed:
                record["operator_confirmed"]=True
                post_until=now+3.0
                deadline=max(deadline,post_until+1.0)
                print("KL15 ON confirme : observation CAN et RAM 3 s sans reset.",flush=True)
            if post_until is not None and now>=post_until:
                return
            time.sleep(0.02)
        raise FastObservationIncomplete("Vehicle Mode: confirmation ENTREE absente ou observation incomplete")
    finally:
        stop.set()
        worker.join()
        duration=time.monotonic()-start
        record["frames"]=list(can.frames)
        record["dm1"]=[sorted(x) for x in can.dm1]
        record["cyclic_can"]=vehicle_can_timing(record["frames"],duration)
        vehicle_verdict(record)


def warm_restart_observed(samples):
    """UDS 11 03 must restart App01 and App02 together, K30/K15 kept ON.

    App01 is shut down natively by PtcUds (8 -> 9 -> 0..7 -> 8). Its Dataset
    shutdown announces the restart in RamSharedParameters, so App02 runs its
    own native controlled shutdown (8 -> 9 -> 0..7 -> 8). App02 must enter
    phase 9 no earlier than App01, and both must end in RUN. App02 staying in
    RUN, an App02 shutdown before the request, or any power loss is not this case.
    """
    if not samples or not all(s.get("power") is True for s in samples):
        return False
    # Each application must show its own complete native shutdown and reinitialization.
    if not restart_observed(samples):
        return False
    def first(app,wanted):
        return next((i for i,s in enumerate(samples)
                     if wanted(s.get("apps",{}).get(app,{}).get("phase"))),None)
    shutdown=first("App01",lambda p:p==9)
    peer_shutdown=first("App02",lambda p:p==9)
    return peer_shutdown is not None and peer_shutdown>=shutdown


# Final Dataset and latch state required after the coordinated 11 03 restart.
WARM_RESET_STATE_FIELDS = ("m_boReady","m_boRevoked","m_tDataset.eStatus",
                           "m_eSyncState","m_boPeerReady","m_u8PeerSync","m_tLife.eStep")


def warm_reset_state_checks(dbg,checks,aliases):
    """Read the expected restart state of both applications; no write or reset."""
    results=[]
    for app,symbol,expected in checks:
        if symbol not in WARM_RESET_STATE_FIELDS:
            continue
        entry=dict(app=app,symbol=symbol,expected=expected)
        try:
            entry["actual"]=read_value(dbg,app,symbol,aliases)
        except Exception as exc:
            entry["error"]=str(exc)
        results.append(entry)
    return results


def warm_reset_state_ok(results):
    """Both latches must be read; an unread or differing value is not proof."""
    return ({(r["app"],r["symbol"]) for r in results} >=
            {(a,"m_boRevoked") for a in APPS} | {(a,"m_boReady") for a in APPS}
            and all("error" not in r and value_matches(r["actual"],r["expected"])
                    for r in results))


def reset_response(frame,rx):
    """Only UDS ECUReset softReset response; never unlock a diagnostic session."""
    if not frame or frame[0]!=rx:
        return None
    data=frame[1]
    if not data or data[0]>>4 or not 1<=data[0]<=len(data)-1:
        return None
    payload=data[1:1+data[0]]
    if payload==b"\x51\x03" or (len(payload)==3 and payload[:2]==b"\x7f\x11" and payload[2]!=0x78):
        return payload.hex()
    return None


# Read the actual App01 initialization state without stopping or resetting it.
INIT_DIAGNOSTIC_FIELDS = {
    "App01": (
        "g_ePhase","m_tDataset.eStatus","m_boReady","m_boPeerReady",
        "m_boPeerMatched","m_boRevoked",
        "m_boLinCreateAttempted","m_eLinCreateResult","m_boLinReady",
        "m_boLinTerminalAlarm","m_ePreviousAlarmResult",
        "m_tLin.tVar.boCreateDone","m_tLin.tVar.boInitFctCalled",
        "m_tLin.tVar.boParValid","m_tLin.tVar.eState",
        "m_tLin.tOut.tDiagnostics.boInitFailed",
        "m_tLin.tOut.tDiagnostics.boTransportFault"),
    "App02": ("g_ePhase","m_tDataset.eStatus","m_boReady","m_eSyncState","m_boRevoked")
}


# Infineon TC36x User Manual Appendix V2.0.0, section 5.2, tables 16-18.
# These SRI register banks were verified on the running TTC2038 bench.
CPU_SFR_OFFSETS = {
    "CORE_ID":0x1FE1C,"CPU_ID":0x1FE18,"PC":0x1FE08,"BTV":0x1FE24,
    "D15":0x1FF3C,"DSTR":0x19010,"DATR":0x19018,"DEADD":0x1901C,
    "DIEAR":0x19020,"DIETR":0x19024,"PSTR":0x19200,"PIEAR":0x19210,
    "PIETR":0x19214,"KRST0":0xD000,"KRST1":0xD004,
}


def core_sfr_expression(cpu_index,register):
    """Return a read expression for a documented TC367DP CPU register."""
    if type(cpu_index) is not int or cpu_index not in (0,1):
        raise ValueError("Only CPU0/CPU1 on TC367DP")
    address=0xF8800000+cpu_index*0x20000+CPU_SFR_OFFSETS[register]
    return f"Data.Long(D:0x{address:08X})"


def core_sfr_snapshot(dbg,app,registers):
    """Read the selected, identified CPU bank; never halt or change the CPU."""
    cpu_index=APPS.index(app)
    values={"physical_core":optional_fnc(dbg,"CORE.LOGICALTOPHYSICAL(CORE())")}
    try:
        if decode_integer(values["physical_core"].get("value"))!=cpu_index+1:
            raise ValueError("Unexpected TRACE32 physical assignment")
        values["CORE_ID"]=optional_fnc(dbg,core_sfr_expression(cpu_index,"CORE_ID"))
        if decode_integer(values["CORE_ID"].get("value"))!=cpu_index:
            raise ValueError("Unexpected or inaccessible silicon CORE_ID")
    except (ValueError,TypeError) as exc:
        # Keep the mapping failure explicit; never misattribute another bank.
        values["mapping_error"]=str(exc)
        for reg in registers:
            values.setdefault(reg,{"error":str(exc)})
        return values
    for reg in registers:
        if reg not in values:
            values[reg]=optional_fnc(dbg,core_sfr_expression(cpu_index,reg))
    return values


def core_pc_evidence(dbg,app):
    """Read PC through the running CPU's SRI bank and resolve its symbol."""
    sample=core_sfr_snapshot(dbg,app,("PC",))
    pc=sample["PC"]
    result={"pc":pc,"core_mapping":{k:v for k,v in sample.items() if k!="PC"}}
    if "value" in pc:
        try:
            address=decode_integer(pc["value"])
            result["pc_hex"]=f"0x{address:08X}"
            result["symbol"]=str(dbg.fnc.symbol_name(
                dbg.address.from_string(f"P:0x{address:08X}")))
        except Exception as exc:
            result["symbol_error"]=str(exc)
    return result


def capture_init_diagnostic(dbg,elf,aliases=None):
    """Read qualified existing symbols only; preserve individual read errors."""
    record={"target":target_state(dbg),"apps":{},"cores":{}}
    if not record["target"]["power"]:
        record["error"]="Target power absent; no RAM reads"
        return record
    qualified=dict(aliases or {})
    for app,fields in INIT_DIAGNOSTIC_FIELDS.items():
        try:
            dbg.cmd("CORE.select "+("0." if app=="App01" else "1."))
            record["cores"][app]=dict(state=optional_fnc(dbg,"STATE.TARGET()"),
                                       **core_pc_evidence(dbg,app))
        except Exception as exc:
            record["cores"][app]={"error":str(exc)}
        values={}
        record["apps"][app]=values
        for field in fields:
            key=app+"."+base_symbol(field)
            try:
                if key not in qualified:
                    qualified.update(resolve(dbg,elf,{key}))
                # Keep the original enum representation for ERetVal and LIN state.
                dbg.cmd("CORE.select "+("0." if app=="App01" else "1."))
                expression=qualified[key]+field[len(base_symbol(field)):]
                raw=dbg.variable.read(expression)
                value=getattr(raw,"value",raw)
                values[field]={"value":value if isinstance(value,(int,float,str,bool)) else str(value)}
            except Exception as exc:
                values[field]={"error":str(exc)}
    return record


def diagnose_current_init(args):
    """Connect only to the already active debugger; no setup/reset/FLASH/CAN."""
    import lauterbach.trace32.rcl as t32
    elf=ROOT/"C0_C/_debug/cen_hw/TTC2038/TTC2038.elf"
    if not elf.is_file():
        raise FileNotFoundError(elf)
    dbg=t32.connect(node="127.0.0.1",port=args.port,protocol=args.protocol)
    record=capture_init_diagnostic(dbg,elf)
    print(json.dumps(record,indent=2),flush=True)
    return 0 if all("value" in v for a in record["apps"].values() for v in a.values()) and record["apps"] else 1


def observe_warm_reset(dbg,can,phases,record,timeout=WARM_RESET_TIMEOUT,dm1_fresh=3):
    """Observe the UDS reply, MATCH phases and DM1 in one retained window."""
    can.start_window()
    record["request"]="1103"
    record["reset_scope"]=WARM_RESET_SCOPE
    last_dm1=None
    count=0
    restart_count=None
    try:
        can.send([2,0x11,0x03])
        print(f"UDS TX {can.tx:08X}: 11 03; expecting {can.rx:08X}",flush=True)
        started=time.monotonic()
        deadline=started+timeout
        next_notice=started+WAIT_PROGRESS_SECONDS
        print(f"ECUReset : observation phases MATCH et DM1 (max {timeout:g} s).",flush=True)
        while (now:=time.monotonic())<deadline:
            next_notice=wait_progress("ECUReset observation",started,now,timeout,next_notice)
            for _ in range(32):
                frame=can.receive(0.01)
                if frame is None:
                    break
                response=reset_response(frame,can.rx)
                if response:
                    record["response"]=response
                    print("UDS ECUReset:",response,flush=True)
                    if response.startswith("7f"):
                        return "BLOCKED","ECUReset refused: "+response
            if len(can.dm1)>count:
                count=len(can.dm1)
                last_dm1=time.monotonic()
            sample=phase_sample(dbg,phases)
            record["phases"].append(sample)
            if not sample["power"]:
                return "FAIL","TRACE32 POWER OFF pendant ECUReset 11 03"
            if warm_restart_observed(record["phases"]):
                if restart_count is None:
                    restart_count=count
                elif record["response"]=="5103" and count>restart_count:
                    return "PASS","51 03, redemarrage coordonne App01 et App02 et nouveau DM1 observes"
            time.sleep(0.02)
        if last_dm1 is not None and time.monotonic()-last_dm1<=dm1_fresh:
            return "REVIEW","DM1 present, reponse ou transition MATCH non prouvee"
        return "FAIL",f"Aucun DM1 recent apres ECUReset 11 03 ({timeout:g} s maximum)"
    finally:
        record["frames"]=list(can.frames)
        record["dm1"]=[sorted(x) for x in can.dm1]
        record["history"]=phase_history(record["phases"])


def read_sfr(dbg,address):
    return decode_integer(dbg.fnc(f"Data.Long(D:0x{address:08X})"))


def core_reset_registers(physical):
    """TC36x appendix CPU register space; TC3xx UM §5.3.4.12."""
    if type(physical) is not int or physical not in (0,1):
        raise ValueError("Only physical CPU0/CPU1 on TC367DP")
    base=0xF8800000+physical*0x20000
    return base+0xD000,base+0xD004


def reset_status(dbg):
    return dict(scu=read_sfr(dbg,0xF0036050),
                cpu0=read_sfr(dbg,core_reset_registers(0)[0]),
                cpu1=read_sfr(dbg,core_reset_registers(1)[0]))


def independent_reset(dbg,app,record):
    """Request the documented kernel reset; do not use a halt or global reset."""
    if app not in APPS:
        raise ValueError("Invalid application")
    physical=APPS.index(app)
    dbg.cmd(f"CORE.select {physical}.")
    trace32_physical=decode_integer(dbg.fnc("CORE.LOGICALTOPHYSICAL(CORE())"))
    record["core_mapping"]=dict(logical=physical,trace32_physical=trace32_physical,
                               expected_cpu_index=physical)
    if trace32_physical!=physical+1:
        raise ValueError("Unexpected TRACE32 physical assignment; no reset")
    # The native CMM and AppPlacement.ld map App01/02 to CPU0/1.
    # Verify the documented SRI bank's CORE_ID before any reset write.
    # Register(CORE_ID) is not available in the bench PowerView version.
    # An inaccessible or unexpected value still fails closed.
    try:
        expression=core_sfr_expression(physical,"CORE_ID")
        record["core_mapping"]["silicon_id_expression"]=expression
        silicon_id=decode_integer(dbg.fnc(expression))
    except Exception as exc:
        record["core_mapping"]["silicon_id_error"]=str(exc)
        raise ValueError("Silicon CORE_ID not readable; no reset") from exc
    record["core_mapping"]["silicon_id"]=silicon_id
    if silicon_id!=physical:
        raise ValueError("Unexpected silicon CORE_ID; no reset")
    before=reset_status(dbg)
    record["before_reset_registers"]=before
    krst0,krst1=core_reset_registers(physical)
    # TC3xx UM 5.3.4.12 / CPU KRST0: RST is bit 0, RSTSTAT is bits 2:1.
    # Reject any uncleared reset cause or outstanding reset request.
    if before[f"cpu{physical}"]&0x07 or read_sfr(dbg,krst1)&1:
        raise ValueError("Kernel reset status/request already set; no reset")
    # Use normal debugger peripheral access. No ENDINIT/SMU/watchdog
    # configuration changes, no unlocking sequence and no global reset.
    record["reset_requested"]=True
    dbg.cmd(f"PER.Set.simple D:0x{krst1:08X} %Long 0x1")
    if not read_sfr(dbg,krst1)&1:
        raise RuntimeError("CPU KRST1 request rejected")
    dbg.cmd(f"PER.Set.simple D:0x{krst0:08X} %Long 0x1")
    after=reset_status(dbg)
    record["after_reset_registers"]=after
    other=1-physical
    # RSTSTAT=10b means a software kernel reset; 01b means SMU.
    # Do not accept an unrelated reset cause or an uncleared request.
    return bool((after[f"cpu{physical}"]&0x07)==0x04 and
                after[f"cpu{other}"]==before[f"cpu{other}"] and after["scu"]==before["scu"])


# Diagnostic-only layout verified against the supplied ELF, map and
# TTC2038 V_01_04 IoDrvTrapRecord.h. Never assume this layout for a new build.
RETAINED_TRAP_ELF_SHA256 = "31474777c1ee6a06cda8d4968ade51bed22b34dccbd8d7d9a836e4fc4955ef15"
RETAINED_TRAP_RECORDS = (
    ("safe", 0xB0010000, 792),
    ("nonsafe", 0xB0010320, 792),
)


def capture_retained_traps(dbg, elf_path, indices=(), baseline=None):
    """Read the exact-build .noinit DLMU records; no reset, trap clear or FDS read.

    The native record is private to the BSP and may contain a historical trap.
    Preserve raw bytes and consistency evidence, never turn a candidate into
    a qualification verdict. Even two equal live reads cannot prove coherence
    across a reset or that the first fault was retained.
    """
    report=dict(status="SKIPPED", records={}, started=time.time())
    try:
        report["elf_sha256"]=sha(elf_path)
        if report["elf_sha256"]!=RETAINED_TRAP_ELF_SHA256:
            report["reason"]="ELF differs from validated trap-record layout"
            return report
        if not target_power(dbg):
            report["reason"]="Target power absent"
            return report
        for name,address,size in RETAINED_TRAP_RECORDS:
            item=dict(address=f"0x{address:08X}", size=size, status="ERROR")
            report["records"][name]=item
            try:
                if not target_power(dbg):
                    raise RuntimeError("Target power absent before RAM read")
                location=dbg.address.from_string(f"D:0x{address:08X}")
                first=bytes(dbg.memory.read(location,length=size))
                item["raw_hex"]=first.hex()
                if len(first)!=size:
                    raise RuntimeError("Short retained trap RAM read")
                if not target_power(dbg):
                    raise RuntimeError("Target power lost during RAM read")
                second=bytes(dbg.memory.read(location,length=size))
                if len(second)!=size:
                    item["second_raw_hex"]=second.hex()
                    raise RuntimeError("Short second retained trap RAM read")
                if not target_power(dbg):
                    raise RuntimeError("Target power lost after RAM read")
                if first!=second:
                    item.update(status="UNSTABLE",second_raw_hex=second.hex())
                    continue
                item["status"]="CAPTURED"
                previous=(baseline or {}).get("records",{}).get(name,{})
                if previous.get("status")=="CAPTURED":
                    item["changed_from_baseline"]=item["raw_hex"]!=previous.get("raw_hex")
                # Only the documented fixed-width prefix is interpreted. The
                # marker is necessary, not sufficient, for a valid new trap.
                def word(offset,width):
                    return int.from_bytes(first[offset:offset+width],"little")
                valid,complement=word(0,2),word(2,2)
                item["marker"]=dict(valid=valid,complement=complement,
                                    complement_ok=(valid^complement)==0xFFFF)
                item["tail_hex"]=first[-4:].hex()
                if item["marker"]["complement_ok"]:
                    access=word(12,4)
                    cached=access-0x20000000 if 0xA0000000<=access<0xA1000000 else access
                    item["candidate"]=dict(task_id=word(4,4),core_idx=word(8,4),
                        access_address=f"0x{access:08X}",dstr=f"0x{word(16,4):08X}",
                        datr=f"0x{word(20,4):08X}",trap_class=first[24],tin=first[25],
                        address_in_erased_FDS=[i for i in indices if p.FDS[i][0]<=cached<p.FDS[i][1]])
            except Exception as exc:
                item["error"]=str(exc)
        report["status"]="CAPTURED" if all(x["status"]=="CAPTURED" for x in report["records"].values()) else "INCOMPLETE"
    except Exception as exc:
        report.update(status="ERROR",error=str(exc))
    finally:
        report["finished"]=time.time()
        print("Trap records RAM:",report["status"],
              {name:item["status"] for name,item in report["records"].items()},flush=True)
    return report


def trap_snapshot(dbg):
    """Read CPU registers only; sequential samples are not a hardware trace."""
    result=dict(target=target_state(dbg),cores={})
    if not result["target"]["power"]:
        result["error"]="Target power absent; no CPU register reads"
        return result
    for app in APPS:
        try:
            dbg.cmd(f"CORE.select {APPS.index(app)}.")
        except Exception as exc:
            result["cores"][app]={"select_error":str(exc)}
            continue
        values=core_sfr_snapshot(dbg,app,tuple(CPU_SFR_OFFSETS))
        values["state"]=optional_fnc(dbg,"STATE.TARGET()")
        values["running"]=optional_fnc(dbg,"STATE.RUN()")
        result["cores"][app]=values
    result["reset_status"]=optional_fnc(dbg,"Data.Long(D:0xF0036050)")
    return result


def decode_integer(raw):
    """Accept numeric TRACE32 function results without treating errors as zero."""
    if type(raw) is int:
        return raw
    if isinstance(raw,str):
        value=raw.strip()
        if value.endswith("."):
            return int(value[:-1],10)
        if value.lower().endswith("h"):
            return int(value[:-1],16)
        return int(value,0)
    raise ValueError(f"Unexpected numeric result: {raw!r}")


def trap_fds_evidence(snapshot,indices):
    """Annotate raw trap evidence; an address alone is not an ECC diagnosis."""
    matches=[]
    for app,values in snapshot.get("cores",{}).items():
        def number(reg):
            try:
                return decode_integer(values.get(reg,{}).get("value"))
            except (TypeError,ValueError):
                return None
        pc,btv,tin=(number(r) for r in ("PC","BTV","D15"))
        trap_class=(pc-btv)//32 if (pc is not None and btv is not None
                                    and btv<=pc<btv+256 and btv&255==0) else None
        for reg in ("DEADD","DIEAR"):
            address=number(reg)
            if address is None:
                continue
            cached=address-0x20000000 if 0xA0000000<=address<0xA1000000 else address
            for index in indices:
                lo,hi=p.FDS[index]
                if lo<=cached<hi:
                    matches.append(dict(app=app,register=reg,address=f"0x{address:08X}",
                                        erased_FDS=index,trap_class=trap_class,
                                        tin=tin if trap_class is not None else None))
    return matches


def verify_hot_attach(dbg):
    """A successful Attach command is not proof of access to the target."""
    state=target_state(dbg)
    mode=state.get("STATE.TARGET()","").strip().lower()
    if not state["power"] or not mode or mode=="system down":
        raise RuntimeError("Hot attach not operational: "+str(state))
    cores={}
    for app in APPS:
        dbg.cmd(f"CORE.select {APPS.index(app)}.")
        values=core_sfr_snapshot(dbg,app,("CORE_ID",))
        if "mapping_error" in values:
            raise RuntimeError(app+": "+str(values))
        cores[app]=values
    dbg.cmd("CORE.select 0.")
    state=target_state(dbg)
    if not state["power"] or state.get("STATE.TARGET()","").strip().lower() in ("","system down"):
        raise RuntimeError("Hot attach lost after CORE_ID verification: "+str(state))
    return dict(target=state,cores=cores)


def hot_attach_diagnostic(dbg):
    """Retry a verified non-reset attach; never fall back to SYStem.Up here."""
    errors=[]
    for port in ("DAP2","JTAG"):
        deadline=time.monotonic()+HOT_ATTACH_RETRY_SECONDS
        while True:
            print(f"TRACE32 hot attach {port} (sans reset).",flush=True)
            try:
                if not target_power(dbg):
                    raise RuntimeError("Target power absent")
                dbg.cmd("SYStem.Down")
                dbg.cmd("SYStem.CPU TC367DP")
                dbg.cmd("CORE.ASSIGN 1. 2.")
                dbg.cmd("CORE.select 0.")
                dbg.cmd("SYStem.CONFIG.DEBUGPORTTYPE "+port)
                dbg.cmd("SYStem.Mode NoDebug")
                dbg.cmd("SYStem.Attach")
                dbg.cmd("SYStem.Option.DUALPORT ON")
                confirmed=verify_hot_attach(dbg)
                print(f"TRACE32 hot attach {port}: CORE_ID CPU0/CPU1 confirmes.",flush=True)
                return dict(port=port,errors=errors,confirmed=confirmed)
            except Exception as exc:
                detail=dict(port=port,error=str(exc) or repr(exc),error_type=type(exc).__name__)
                errors.append(detail)
                print(f"TRACE32 hot attach {port}: {detail['error']}",flush=True)
                try:
                    if not target_power(dbg):
                        return dict(port=None,errors=errors)
                except Exception as power_error:
                    errors.append(dict(port=port,error=repr(power_error)))
                    return dict(port=None,errors=errors)
                remaining=deadline-time.monotonic()
                if remaining<=0:
                    break
                time.sleep(min(0.1,remaining))
                if time.monotonic()>=deadline:
                    break
    return dict(port=None,errors=errors)


def fresh_retained_trap(capture,indices):
    """Only a changed, stable record from the expected core warrants skipping reproduction."""
    expected_core=0 if 0 in indices else 1
    return any(item.get("status")=="CAPTURED" and item.get("changed_from_baseline") is True
               and item.get("marker",{}).get("complement_ok") is True
               and item.get("candidate",{}).get("core_idx")==expected_core
               and item.get("candidate",{}).get("trap_class")==4
               and item.get("candidate",{}).get("tin")==6
               for item in capture.get("records",{}).values())


def stopped_core_pc(dbg,app):
    """Do not infer a breakpoint hit solely from a running PC sample."""
    dbg.cmd(f"CORE.select {APPS.index(app)}.")
    run=optional_fnc(dbg,"STATE.RUN()")
    if run.get("value","").strip().lower() not in ("false","0","0."):
        return None
    state=target_state(dbg)
    if not state["power"] or not state.get("STATE.TARGET()","").lower().startswith("stopped"):
        return None
    values=core_sfr_snapshot(dbg,app,("PC",))
    if "mapping_error" in values:
        return None
    try:
        return decode_integer(values["PC"].get("value"))
    except (ValueError,TypeError):
        return None


def reproduce_erased_trap(dbg,folder,indices,baseline,record,persist):
    """Exact-build, separate debugger reset; hardware breakpoints only.

    At most two breakpoints at a time on the selected owner. A stopped PC
    must match the programmed address before a hit is attributed. Keep the
    first observed context even if a subsequent reset loses the RAM record.
    No software breakpoint, erased-FDS read, or BSP call is allowed.
    """
    record.update(status="RUNNING",events=[],installed=[],cleanup_errors=[])
    active=[]
    elf=folder/"TTC2038.elf"
    if sha(elf)!=RETAINED_TRAP_ELF_SHA256:
        record.update(status="SKIPPED",reason="ELF differs from validated breakpoint addresses")
        return
    owner=0 if 0 in indices else 1
    app=APPS[owner]
    before,after=((0x80067C62,0x80067C78) if owner==0 else (0x80301C72,0x80301C88))
    handler=0x800C8896
    ready=0x800C8D0E
    record.update(owner=app,before=f"0x{before:08X}",after=f"0x{after:08X}",
                  handler=f"0x{handler:08X}",trap_record_ready=f"0x{ready:08X}")

    def install(address):
        dbg.cmd(f"CORE.select {owner}.")
        # Track the attempted breakpoint too, in case the RCL response is lost.
        active.append(address)
        dbg.cmd(f"Break.Set P:0x{address:08X} /Program /Onchip /CORE {owner}.")
        record["installed"].append(f"0x{address:08X}")

    def remove(address):
        dbg.cmd(f"CORE.select {owner}.")
        dbg.cmd(f"Break.Delete P:0x{address:08X} /Program /Onchip /CORE {owner}.")
        active.remove(address)

    def save_hit(label,pc):
        # Capture the selected stopped core before any further core selection.
        dbg.cmd(f"CORE.select {owner}.")
        event=dict(label=label,pc=f"0x{pc:08X}",time=time.time(),
                   registers={reg:optional_fnc(dbg,f"Register({reg})")
                              for reg in ("A4","A5","A6","A7","A11","D4","D5","D6","D7","D15","PCXI","PSW")})
        event["core_sfr"]=core_sfr_snapshot(dbg,app,tuple(CPU_SFR_OFFSETS))
        record["events"].append(event)
        persist()
        print(f"TRACE32 {app}: {label} @ 0x{pc:08X}",flush=True)

    try:
        initialize_target(dbg,folder,start=False)
        # SYStem.Up must have stopped CPU0 before arming breakpoints.
        if stopped_core_pc(dbg,"App01") is None:
            raise RuntimeError("CPU0 not confirmed stopped before reproduction")
        install(handler)
        install(before)
        dbg.cmd("CORE.select 0.")
        dbg.cmd("Go")
        started=time.monotonic()
        deadline=started+TRAP_REPRODUCTION_TIMEOUT
        next_notice=started+WAIT_PROGRESS_SECONDS
        while (now:=time.monotonic())<deadline:
            next_notice=wait_progress("Reproduction trap "+app,started,now,
                                      TRAP_REPRODUCTION_TIMEOUT,next_notice)
            if not target_power(dbg):
                raise RuntimeError("Target power lost during debugger reproduction")
            pc=stopped_core_pc(dbg,app)
            if pc==before and before in active:
                save_hit("before_memcpy",pc)
                remove(before)
                install(after)
                dbg.cmd(f"CORE.select {owner}.")
                dbg.cmd("Go")
            elif pc==handler and handler in active:
                save_hit("trap_handler_entry",pc)
                # The record is filled inside the handler, not at its entry.
                for address in tuple(active):
                    remove(address)
                install(ready)
                dbg.cmd(f"CORE.select {owner}.")
                dbg.cmd("Go")
            elif pc==ready and ready in active:
                save_hit("trap_record_ready",pc)
                record["status"]="TRAP_OBSERVED"
                break
            elif pc==after and after in active:
                save_hit("after_memcpy",pc)
                # An asynchronous DIE can arrive after the copy returns.
                remove(after)
                dbg.cmd(f"CORE.select {owner}.")
                dbg.cmd("Go")
            time.sleep(0.02)
        else:
            record["status"]="TIMEOUT"
            if any(e["label"]=="trap_handler_entry" for e in record["events"]):
                record["status"]="TRAP_ENTRY_ONLY"
        # Capture retained RAM even if a debug event rather than the expected
        # breakpoint stopped the processor. This does not upgrade the verdict.
        record["retained_traps"]=capture_retained_traps(dbg,elf,indices,baseline)
        record["final_registers"]=trap_snapshot(dbg)
    except Exception as exc:
        record.update(status="ERROR",error=str(exc) or repr(exc),error_type=type(exc).__name__)
    finally:
        for address in tuple(active):
            try:
                remove(address)
            except Exception as exc:
                record["cleanup_errors"].append(dict(address=f"0x{address:08X}",
                                                     error=str(exc) or repr(exc)))
        persist()
        if record["cleanup_errors"]:
            raise RuntimeError("Breakpoint cleanup uncertain; automatic FLASH restoration inhibited")
    return



def prepare_fast_debugger(dbg, elf, record):
    """Attach to a live ECU and load matching symbols, never reset or write FLASH."""
    state=target_state(dbg)
    record["before"]=state
    mode=state.get("STATE.TARGET()","").strip().lower()
    print("Fast T15 TRACE32 preflight:",state,flush=True)
    if not state["power"]:
        raise RuntimeError("Fast T15: target not powered; keep +BAT and KL15 ON")
    if mode=="system down":
        record["attach"]=hot_attach_diagnostic(dbg)
        if not record["attach"]["port"]:
            raise RuntimeError("Fast T15: hot attach failed; no reset: "+str(record["attach"]))
        state=target_state(dbg)
    record["after"]=state
    if not state["power"] or state.get("STATE.TARGET()","").strip().lower()!="running":
        raise RuntimeError("Fast T15: target not running; no Go or reset: "+str(state))
    # A newly started PowerView has no ELF symbols. Reload them even when
    # already attached because the reference build may have changed.
    dbg.cmd("CORE.select 0.")
    dbg.cmd("SYStem.Option.DUALPORT ON")
    dbg.cmd("Data.LOAD.auto "+quote(elf)+" /NoCODE")
    record["symbols_loaded"]=str(elf)
    state=target_state(dbg)
    record["after_symbols"]=state
    if not state["power"] or state.get("STATE.TARGET()","").strip().lower()!="running":
        raise RuntimeError("Fast T15: target not running after symbol load: "+str(state))


def timed_flash_commit(dbg, commit, label):
    """Log the native commit wall duration; it is not physical page-BUSY evidence."""
    start = time.monotonic()
    try:
        print(f"{label}: commit FLASH natif (max 120 s).",flush=True)
        dbg.cmm(quote(commit), timeout=120)
    finally:
        print(f"{label}: FLASH commit duration {time.monotonic()-start:.3f} s",
              flush=True)


def native_commit_attempt(dbg,commit,ranges,record,relay=None,cut_delay=None):
    """Run the actual native OFF command, with the operator cutting +BAT.

    A completed commit, a late cut, or an algorithm error without BUSY evidence
    must never be treated as proof of a page write interrupted electrically.
    """
    if not target_power(dbg):
        raise RuntimeError("Target not powered before FLASH commit")
    record["ranges"]=[[f"{lo:#010x}",f"{hi:#010x}"] for lo,hi in ranges]
    record["commit_started"]=time.time()
    commit_clock = time.monotonic()
    record["cut_delay_seconds"] = cut_delay if relay is not None else None
    cut_thread = None
    cut_error = []
    commit_done = threading.Event()
    if relay is None:
        print("\nACTION: cut K30 now and leave it off.", flush=True)
    else:
        def cut_power():
            if not commit_done.wait(cut_delay):
                try:
                    record["cut_command_started"] = time.time()
                    record["cut_command_elapsed_seconds"] = time.monotonic() - commit_clock
                    relay.set("K30", False, record)
                    record["cut_command_finished"] = time.time()
                except Exception as exc:
                    cut_error.append(exc)
        print(f"Relais automatique : coupure K30 demandee apres {cut_delay:g} s "
              "si le commit est encore en cours.", flush=True)
        cut_thread = threading.Thread(target=cut_power, name="flash-k30-cut")
        cut_thread.start()
    try:
        dbg.cmm(quote(commit),timeout=120)
        record["commit_returned"]=True
    except Exception as exc:
        record["commit_returned"]=False
        record["commit_error"]=str(exc)
    finally:
        record["commit_finished"]=time.time()
        record["commit_elapsed_seconds"] = time.monotonic() - commit_clock
        commit_done.set()
        if cut_thread is not None:
            cut_thread.join()
    if cut_error:
        raise RuntimeError("K30 relay command failed during FLASH commit") from cut_error[0]
    print(f"FLASH commit attempt duration {record['commit_elapsed_seconds']:.3f} s",
          flush=True)
    if relay is not None and not record.get("relay"):
        record["physical_write_busy_proven"] = False
        record["cut_observed"] = False
        record["cut_cancelled"] = True
        print("Coupure K30 annulee : commande FLASH terminee avant le delai.",flush=True)
        if not record["commit_returned"]:
            raise RuntimeError("FLASH commit failed before K30 cut; state uncertain")
        if str(dbg.fnc("FLASH.ProgramMODE()")).strip().upper()=="REPROGRAM":
            raise RuntimeError("FLASH commit still staged; state uncertain")
        return record
    # Read the physical power flag, not just the error or command duration.
    record["power_at_return"]=target_power(dbg)
    record["off"]=[]
    wait_target_power(dbg,False,record["off"],timeout=power_off_timeout(relay))
    record["cut_observed"] = True
    # The target has no power now. Terminate any remaining PRACTICE context
    # before allowing it to be energized or reprogrammed. Never bypass hook.
    dbg.cmd("END")
    dbg.cmd("SYStem.Down")
    record["on"]=[]
    hold_confirmed_k30_off(dbg, record)
    print("TRACE32 : POWER OFF confirmé.",flush=True)
    if relay is not None:
        print("Relais automatique : K30 ON, K15 ON.",flush=True)
        relay.set("K30", True, record)
        relay.set("K15", True, record)
    else:
        print("ACTION : +BAT ON, puis KL15 ON.",flush=True)
    wait_target_power(dbg,True,record["on"],timeout=power_on_timeout(relay))
    if str(dbg.fnc("FLASH.ProgramMODE()")).strip().upper()=="REPROGRAM":
        cancel=commit.parent/"CancelInterrupted.cmm"
        cancel.write_text("FLASH.ReProgram CANCEL\nENDDO\n",encoding="ascii")
        dbg.cmm(quote(cancel),timeout=120)
        if str(dbg.fnc("FLASH.ProgramMODE()")).strip().upper()=="REPROGRAM":
            raise RuntimeError("FLASH staging not cancelled; no recovery write")
    record["native_algorithm_error"]=(
        "flash algorithm did not execute completely" in record.get("commit_error","").lower())
    record["physical_write_busy_proven"]=False
    return record


def erase_fds(dbg, indices, output):
    """Erase only complete, declared FDS sectors through the native FLASH hook.

    The native hook evaluates OK/OK_USER only after executing the command.
    Never read the erased array to verify it: uninitialized ECC can trap.
    A failed or uncertain command inhibits further automatic FLASH operations.
    """
    if not indices or len(set(indices)) != len(indices) or any(i not in (0,1) for i in indices):
        raise ValueError("Only FDS0/FDS1 may be erased")
    prepare_fds_flash(dbg)
    # Check that the installed PowerView exposes the hook's EVAL result.
    dbg.cmd('EVAL "FDS_ERASE_PREFLIGHT"')
    if str(dbg.fnc("EVAL.STRing()")).strip().strip('"') != "FDS_ERASE_PREFLIGHT":
        raise RuntimeError("Cannot obtain native FLASH hook result; no erase")
    records = []
    for i in indices:
        lo, hi = p.FDS[i]
        start, end = lo+0x20000000, hi-1+0x20000000
        command = f"FLASH.Erase C:0x{start:08X}--0x{end:08X}"
        record = dict(sector=i, command=command, status="STARTED")
        records.append(record)
        write_evidence(output/"erase_native.json", records)
        try:
            # Synchronous PRACTICE wrapper, same mechanism as program_pair.
            # A sentinel avoids accepting a stale result from a previous hook.
            dbg.cmd('EVAL "FDS_ERASE_PENDING"')
            with tempfile.TemporaryDirectory(prefix="trace32-fds-erase-") as tmp:
                script=Path(tmp)/"EraseFDS.cmm"
                script.write_text(command+"\nENDDO\n",encoding="ascii")
                print(f"FDS{i}: {command} (max 120 s).",flush=True)
                dbg.cmm(quote(script),timeout=120)
            verdict=str(dbg.fnc("EVAL.STRing()")).strip().strip('"').upper()
            record["hook_result"]=verdict
            if verdict not in ("OK","OK_USER"):
                raise RuntimeError("Native erase hook did not confirm completion")
            record["status"]="PASS"
            print(f"FDS{i}: effacement natif confirme ({verdict}).",flush=True)
        except BaseException as exc:
            record.update(status="FAIL",error=str(exc))
            raise
        finally:
            write_evidence(output/"erase_native.json",records)
    # This is native FLASH preparation, not the physical restart test.
    # No Go/Up after erase. Disconnect and let the operator power-cycle.
    dbg.cmd("SYStem.Down")
    dbg.cmd("SYStem.Option.DUALPORT ON")

def prepare_can_recovery_fault(dbg,relay,folder,manifest,indices,recovery_dir,record,persist):
    """Leave a deliberately non-nominal ECU OFF for an independent CAN recovery.

    The caller must first verify nominal MSW/DST/RAM/CAN. No erase of the
    bootloader, BRBL, MSW, UCB or DFlash; no automatic recovery or restart.
    Export the exact validated nominal image before the intentional erase.
    """
    if relay is None or indices not in ((0,),(1,),(0,1)):
        raise ValueError("CAN recovery preparation requires relay and explicit FDS selection")
    if not target_power(dbg):
        raise RuntimeError("Target not powered; no erase")
    nominal=folder/"nominal_excel"/"DST.hex"
    expected=manifest["cases"]["nominal_excel"]["dst_sha256"]
    if sha(nominal)!=expected:
        raise RuntimeError("Nominal recovery image hash mismatch; no erase")
    recovery_dir.mkdir(parents=True,exist_ok=False)
    recovery_image=recovery_dir/"DST.BMS_MultiC.hex"
    with recovery_image.open("xb") as stream:
        stream.write(nominal.read_bytes())
    if sha(recovery_image)!=expected:
        raise RuntimeError("Recovery image export failed; no erase")
    record.update(status="RUNNING",recovery_image=str(recovery_image.resolve()),
                  recovery_sha256=expected,indices=list(indices),
                  automatic_restoration=False,off=[])
    persist()
    print("DST nominal pour UdsDownloader :",recovery_image.resolve(),flush=True)
    erase_fds(dbg,indices,folder)
    record["erase"]=json.loads((folder/"erase_native.json").read_text(encoding="utf-8"))
    persist()
    # The native erase helper already executed SYStem.Down. Never issue Go,
    # Up, reset, readback of erased flash, or re-energize after this point.
    relay.set("K15",False,record)
    relay.set("K30",False,record)
    if record["relay"][-1]["relay_readback"]!={"K30":False,"K15":False}:
        raise RuntimeError("CAN recovery preparation: K30/K15 OFF not confirmed")
    wait_target_power(dbg,False,record["off"],timeout=power_off_timeout(relay))
    hold_confirmed_k30_off(dbg,record)
    record["off_state"]=target_state(dbg)
    if record["off_state"]["power"]:
        raise RuntimeError("CAN recovery preparation: power returned unexpectedly")
    record["status"]="PREPARED"
    persist()
    print("PREPARED : FDS effacee, K30/K15 OFF, TRACE32 Down.",flush=True)
    print("Aucune restauration automatique. Debrancher la sonde TRACE32 avant UdsDownloader.",flush=True)


def run_final_hw(folder, manifest, args, connect_can, report_path):
    """Run complementary tests with manual or USB-controlled power actions."""
    cases=manifest["cases"]
    nominal="nominal_excel"
    alternate="final_alternate"
    msw,_=p.read_hex(folder/"MSW.BMS_MultiC.hex")
    needed={a+"."+base_symbol(s) for c in cases.values()
            for a,s,_ in c["checks"] if s.startswith("m_")}
    selected=select_final_cases(args.case,manifest["files"],previous_final_reports(report_path.parent))
    report=dict(classification="BENCH_ONLY",token=manifest["token"],
                evidence_version=FINAL_EVIDENCE_VERSION,scope="selected",
                selected=selected,references=manifest["files"],status="RUNNING",
                initial_programming=bool(args.case in (None,"all") or args.load_msw),
                restoration="NOT_RUN",results={})
    preparing_recovery=getattr(args,"prepare_can_recovery",False)
    if preparing_recovery:
        if (len(selected)!=1 or selected[0] not in ERASED_CASES
                or getattr(args,"relay",None) is None or args.load_msw
                or getattr(args,"restore_uds_nvm",False)):
            raise ValueError("Recovery preparation requires one explicit erased case, relay and no MSW load")
        report["scope"]="recovery_preparation"
    active="initialisation"
    def save():
        nonlocal report_path
        try:
            report_path=save_campaign_report(report_path,report)
        except CampaignReportError as exc:
            report_path=exc.path
            raise
    def result(name,status,detail="",**evidence):
        report["results"].setdefault(name,{}).update(status=status,detail=detail,**evidence)
        save()
        print(status,name,detail,flush=True)
    def evidence(name):
        return report["results"].setdefault(name,{})
    save()
    if not selected:
        report.update(status="COMPLETED",restoration="NOT_NEEDED")
        save()
        print("Aucun essai restant pour ces références.",flush=True)
        return 0
    print("Essais sélectionnés :",", ".join(selected),flush=True)
    if getattr(args,"relay",None) is not None:
        print("Banc isolé. Cycle initial K15/K30 automatique; ne pas manoeuvrer les alimentations.",flush=True)
        if ({"interrupted_DST_active_write", "interrupted_MSW_active_write"}.intersection(selected)
                and getattr(args, "relay_flash_cut_delay", None) is None):
            print("FLASH active-write: BLOCKED sans --relay-flash-cut-delay; "
                  "les autres essais restent selectionnes.", flush=True)
    else:
        print("Banc isolé. +BAT et KL15 ON. Manœuvrer uniquement sur instruction.",flush=True)
    boot=identity=None
    can=None
    dbg=None
    aliases={}
    current=None
    temp_can=folder/"can_evidence.json"

    def ram_flash(name,record_to=None,restart=True,uds_recovery=False):
        nonlocal aliases,current,can
        # Setup/recovery only; never used to prove an autonomous restart.
        if restart:
            aliases=restart_runtime(dbg,folder,needed,args.settle)
        else:
            # Fast T15 starts from the autonomous ECU. Opening RCL alone is
            # not a hardware attach. Never silently fall back to a reset.
            preflight={}
            store_case_evidence(evidence(active),"fast_debugger_preflight",preflight,record_to)
            prepare_fast_debugger(dbg,folder/"TTC2038.elf",preflight)
            aliases=resolve(dbg,folder/"TTC2038.elf",needed)
            phases=resolve(dbg,folder/"TTC2038.elf",PHASE_NEEDED)
            sample=phase_sample(dbg,{**aliases,**phases})
            preflight["phase_sample"]=sample
            save()
            if any(sample["apps"].get(app,{}).get("phase")!=8 for app in APPS):
                raise RuntimeError("Fast T15: both applications must be in RUN; no reset: "+str(sample))
        expected=cases[name]["checks"]
        for _ in range(3):
            values=[read_value(dbg,a,s,aliases) for a,s,_ in expected]
            if checks_match(values, expected):
                break
            time.sleep(0.2)
        record=dict(checks=[dict(app=a,symbol=s,expected=v,actual=x)
                            for (a,s,v),x in zip(expected,values)],
                    setup_reset=restart)
        store_case_evidence(evidence(active),"ram_flash",record,record_to)
        save()
        if not checks_match(values, expected):
            unexpected=uds_recovery_mismatches(record["checks"]) if uds_recovery else [
                c for c in record["checks"] if not value_matches(c["actual"],c["expected"])]
            for check in record["checks"]:
                if not value_matches(check["actual"], check["expected"]):
                    print(f'RAM {"FAIL" if check in unexpected else "RECOVERY"} {check["app"]} {check["symbol"]}: actual={check["actual"]!r}, expected={check["expected"]!r}', flush=True)
            if unexpected:
                raise RuntimeError("Etat RAM Dataset/PDT non conforme")
            record["uds_recovery_entry"]=True
        data,_=p.read_hex(folder/name/"DST.hex")
        for lo,hi in p.FDS:
            if read_bytes(dbg,lo,hi)!=bytes(data[a] for a in range(lo,hi)):
                raise RuntimeError("DST readback mismatch")
        confirm_msw(dbg,msw)
        record["msw_match"]=True
        record["fds_match"]=True
        record["msw_identity"]=bytes(read_value(dbg,"App01",
                     f"gDb_tRam_ReleaseInfo.au8Ecu_MSW_PN[{i}]",aliases)
                     for i in range(16)).hex()
        current=name
        save()
        if restart:
            # RAM and FLASH have been independently verified. Refresh only
            # the setup CAN session before the next diagnostic capture.
            # Autonomous lifecycle observations always pass restart=False.
            reopen={}
            store_case_evidence(evidence(active),"setup_can_reopen",reopen,record_to)
            save()
            try:
                can=reopen_setup_can(can,connect_can,reopen)
                print("Vector CAN reopened after setup reset",flush=True)
                can.check_bus()
                reopen["passive_check"]="PASS"
            except Exception as exc:
                reopen["error"]=str(exc)
                raise
            finally:
                save()
        return record

    def can_case(name,record_to=None,key="can"):
        can.boot_reference=boot
        ok=can.capture(temp_can,cases[name],manifest["token"],identity,args.dm1_seconds)
        data=json.loads(temp_can.read_text(encoding="utf-8"))
        store_case_evidence(evidence(active),key,data,record_to)
        save()
        if not ok:
            raise RuntimeError("UDS/DM1 non conformes")
        return data

    def raw_can(probe_without_dm1=False, extra_dids=(), seconds=None):
        return capture_did_window(can,args.dm1_seconds if seconds is None else seconds,
                                  extra_dids,probe_without_dm1)

    def matches_fault(data,allowed):
        uds=data["uds"]
        actual=[{tuple(x) for x in snap if 9000<=x[0]<=9018} for snap in data["dm1"]]
        return (bool(actual) and all(x in allowed for x in actual)
                and not any(f.get("error") for f in data["frames"])
                and uds.get("F180")==boot.hex()
                and uds.get("F181")=="62f181"+identity.hex()
                and uds.get("F182")=="7f2222")

    def verify_setup(name,write=False,record_to=None,restart=True):
        nonlocal current
        if not target_power(dbg):
            raise RuntimeError("Cible hors tension : aucun reset ni programmation")
        # A verification must not turn an unknown FLASH state into an implicit
        # write. All intentional programming and recovery use write=True.
        if write:
            program_pair(dbg,folder/name)
        elif current!=name:
            raise RuntimeError("Contenu FLASH attendu non etabli : aucune programmation implicite")
        ram=ram_flash(name,record_to,restart=restart)
        return dict(ram_flash=ram,can=can_case(name,record_to))

    def restore(reload_msw=False):
        if not target_power(dbg):
            raise RuntimeError("Cible hors tension : restauration interdite")
        if reload_msw:
            program_msw(dbg,msw)
        return verify_setup(nominal,write=True)

    def recover(label,reload_msw=False):
        nonlocal active
        previous=active
        active=label+"_restoration"
        result(active,"PASS",**restore(reload_msw))
        active=previous

    def extended_aliases(keys):
        return {**aliases,**resolve(dbg,folder/"TTC2038.elf",keys)}

    relay = getattr(args, "relay", None)

    def power_cycle(switch,require_live=True,phase_aliases=None,fast=False):
        """Actual power transition; MATCH phase polling while connected."""
        record=dict(switch=switch,initial=target_state(dbg),off=[],on=[],phases=[])
        evidence(active)["transition"]=record
        save()
        if not record["initial"]["power"]:
            raise RuntimeError("TRACE32 : cible déjà hors tension")
        if require_live:
            record["before"]=passive_window(can,args.dm1_seconds)
            if not record["before"]["dm1"] or any(f.get("error") for f in record["before"]["frames"]):
                raise RuntimeError("DM1 absent avant manœuvre")
        if phase_aliases is not None:
            first=phase_sample(dbg,phase_aliases)
            record["phases"].append(first)
            if any(first["apps"].get(a,{}).get("phase")!=8 for a in APPS):
                raise RuntimeError("MATCH n'est pas en RUN sur les deux applications")
        else:
            dbg.cmd("SYStem.Down")
        if fast:
            # Prompt ON as soon as native shutdown is sampled. If the
            # window is missed, accept operator confirmation for recovery,
            # but never qualify a complete power cycle as Fast T15.
            try:
                observe_fast_cycle(dbg,phase_aliases,record,
                                   timeout=power_off_timeout(relay,shutdown=True),relay=relay)
                observe_fast_recovery(dbg,phase_aliases,record,
                                      timeout=RELAY_FAST_RECOVERY_TIMEOUT if relay is not None else 45)
                save()
                print("Manoeuvre confirmee. Verification reprise CAN, sans reset.",flush=True)
                # A completed OFF/ON may have already restored VTref.
                wait_target_power(dbg,True,record["on"],timeout=power_on_timeout(relay,45))
                live=wait_dm1(can,True,timeout=RESTART_DM1_TIMEOUT)
                record["dm1_after"]=dict(dm1=[sorted(x) for x in can.dm1],frames=list(can.frames))
                if live:
                    time.sleep(args.settle)
                    # Preserve acquisition evidence before any reattach.
                    record["before_final_attach"]=target_state(dbg)
                    record["final_debugger"]={}
                    prepare_fast_debugger(dbg,folder/"TTC2038.elf",record["final_debugger"])
                    final_aliases={**resolve(dbg,folder/"TTC2038.elf",needed),
                                   **resolve(dbg,folder/"TTC2038.elf",PHASE_NEEDED)}
                    record["phases"].append(phase_sample(dbg,final_aliases))
                record["final_state"]=target_state(dbg)
                return live,record
            finally:
                save()
        if relay is None:
            print("\nACTION : "+("KL15 OFF. Laisser +BAT ON." if switch=="KL15"
                                 else "+BAT OFF. Laisser coupe."),flush=True)
        supply = "K15" if switch == "KL15" else "K30"
        try:
            if relay is not None:
                relay.set(supply, False, record)
            if phase_aliases is not None:
                shutdown_timeout=power_off_timeout(relay,shutdown=True)
                started=time.monotonic()
                deadline=started+shutdown_timeout
                next_notice=started+WAIT_PROGRESS_SECONDS
                print(f"Attente phases MATCH et POWER OFF (max {shutdown_timeout:g} s).",flush=True)
                while (now:=time.monotonic())<deadline:
                    next_notice=wait_progress("Shutdown MATCH",started,now,shutdown_timeout,next_notice)
                    sample=phase_sample(dbg,phase_aliases)
                    record["phases"].append(sample)
                    if not sample["power"]:
                        break
                    time.sleep(0.02)
                else:
                    raise TimeoutError(f"Phase/power transition non observee en {shutdown_timeout:g} s")
            # Once the shutdown loop has already observed power loss, confirm
            # two matching samples within the physical power-off budget.
            wait_target_power(dbg,False,record["off"],timeout=power_off_timeout(
                relay,shutdown=(supply=="K15" and phase_aliases is None)))
            dbg.cmd("SYStem.Down")
            record["off_state"]=target_state(dbg)
            if record["off_state"]["power"]:
                raise RuntimeError("Alimentation revenue avant demande ON")
            if supply == "K30":
                hold_confirmed_k30_off(dbg, record)
            save()
            print("TRACE32 : POWER OFF confirmé.",flush=True)
            if relay is not None:
                print(f"Relais automatique : {supply} ON.",flush=True)
                relay.set(supply, True, record)
            else:
                print("ACTION : "+("KL15 ON." if switch=="KL15"
                                   else "+BAT ON, puis KL15 ON si nécessaire."),flush=True)
            wait_target_power(dbg,True,record["on"],timeout=power_on_timeout(relay))
            record["on_state"]=target_state(dbg)
            save()
            # Scope the extra error budget to the nominal battery-cut test.
            # Do not relax KL15, Fast T15, blank/erased FDS or FLASH recovery.
            if switch=="+BAT" and active=="battery_cut_restart":
                live=wait_battery_dm1(can,record,timeout=RESTART_DM1_TIMEOUT)
            else:
                live=wait_dm1(can,True,timeout=RESTART_DM1_TIMEOUT)
                record["dm1_after"]=dict(dm1=[sorted(x) for x in can.dm1],frames=list(can.frames))
            record["final_state"]=target_state(dbg)
            if not record["final_state"]["power"]:
                raise RuntimeError("Alimentation perdue après remise sous tension")
            if live:
                print(f"Stabilisation apres DM1 : {args.settle:g} s.",flush=True)
                time.sleep(args.settle)
            return live,record
        finally:
            save()

    def lifecycle_case(name,fast=False):
        phases=extended_aliases(PHASE_NEEDED)
        dbg.cmd("SYStem.Option.RESetBehavior RunRestore")
        live,transition=power_cycle("KL15",phase_aliases=phases,fast=fast)
        if not live:
            raise RuntimeError("POWER ON confirmé mais aucun DM1")
        # Prove the actual autonomous restart before any other case or
        # restoration can reset the ECU. This also covers CRC fault cases
        # against their own expected RAM and FDS, not the nominal image.
        post=evidence(active).setdefault("post_lifecycle",{})
        verify_setup(name,write=False,record_to=post,restart=False)
        history=phase_history(transition["phases"])
        if fast:
            status=fast_phase_verdict(transition)
            if post.get("fast_debugger_preflight",{}).get("attach"):
                status="REVIEW"
            return status,dict(transition=transition,can=post["can"],phase_history=history,
                qualification="native shutdown/init/RUN observed; no continuous hardware trace")
        status=cold_shutdown_verdict(transition,post)
        return status,dict(transition=transition,can=post["can"],phase_history=history,
            qualification="observed exit from RUN; confirmed VTref OFF/ON; live RAM/FLASH/CAN readback")

    def warm_reset(name):
        # Resolve the final latch/Dataset symbols with the phases, before the request.
        phases=extended_aliases(PHASE_NEEDED | {a+"."+base_symbol(s) for a,s,_ in cases[name]["checks"]
                                                if s in WARM_RESET_STATE_FIELDS})
        dbg.cmd("SYStem.Option.RESetBehavior RunRestore")
        record=dict(phases=[phase_sample(dbg,phases)],response=None)
        evidence(active)["warm_reset"]=record
        save()
        if any(record["phases"][0]["apps"].get(a,{}).get("phase")!=8 for a in APPS):
            raise RuntimeError("Soft reset precondition: both applications RUN")
        try:
            status,reason=observe_warm_reset(dbg,can,phases,record)
            record["reason"]=reason
            if status in ("PASS","REVIEW"):
                time.sleep(args.settle)
                record["phases"].append(phase_sample(dbg,phases))
                try:
                    record["can"]=can_case(name,record_to=record)
                except RuntimeError as exc:
                    record["reason"]="UDS/DM1 apres reset non conformes : "+str(exc)
                    status="FAIL"
                if status=="PASS":
                    # No ECU reset is expected: record any TRACE32 reset
                    # visibility as evidence for the review of this case.
                    record["reset_seen"]=any(str(s.get("reset",{}).get("value","")).strip().upper()
                                             not in ("","FALSE","0","0.") for s in record["phases"])
                    expected={(a,s):v for a,s,v in cases[name]["checks"]}
                    final_ready=record["phases"][-1]["apps"]
                    record["state_checks"]=warm_reset_state_checks(dbg,cases[name]["checks"],phases)
                    if (not warm_restart_observed(record["phases"])
                            or not warm_reset_state_ok(record["state_checks"]) or not all(
                            final_ready.get(a,{}).get("phase")==8
                            and final_ready.get(a,{}).get("ready")==expected[a,"m_boReady"]
                            for a in APPS)):
                        status="REVIEW"
                        record["reason"]="Redemarrage coordonne App01/App02 ou etat Dataset final non prouves"
            return status,record
        finally:
            # Capture before any physical or debugger recovery. A stopped
            # target is not automatically resumed, and no FLASH is accessed.
            try:
                record["target_after"]=target_state(dbg)
                record["cores_after"]={}
                if record["target_after"]["power"]:
                    for app in APPS:
                        try:
                            dbg.cmd(f"CORE.select {APPS.index(app)}.")
                            record["cores_after"][app]=dict(
                                run=optional_fnc(dbg,"STATE.RUN()"),
                                state=optional_fnc(dbg,"STATE.TARGET()"),
                                **core_pc_evidence(dbg,app))
                        except Exception as exc:
                            record["cores_after"][app]={"error":str(exc)}
            except Exception as exc:
                record["target_after_error"]=str(exc)
            record["history"]=phase_history(record["phases"])
            # Collect LIN and Dataset state before recovery destroys it.
            try:
                record["init_diagnostic"]=capture_init_diagnostic(
                    dbg,folder/"TTC2038.elf",phases)
            except Exception as exc:
                record["init_diagnostic"]={"error":str(exc)}
            save()

    def recover_warm_reset(label,name):
        """Recover the same FLASH image via actual power cycle, before any write."""
        nonlocal active
        previous=active
        active=label+"_power_recovery"
        evidence(active)["status"]="RUNNING"
        save()
        if not target_power(dbg):
            raise RuntimeError("Cible deja hors tension : pas de nouvelle programmation")
        if getattr(can,"closed",False):
            raise RuntimeError("CAN ferme : pas de recuperation automatique")
        live,transition=power_cycle("+BAT",require_live=False)
        if not live:
            raise RuntimeError("Le BMS ne redemarre pas apres recuperation +BAT")
        result(active,"PASS","Recuperation physique, sans ecriture FLASH",
               transition=transition,can=can_case(name))
        active=previous

    def erased_diagnostics(live,indices,baseline,ok):
        print("FDS efface : capture du demarrage autonome et tentative hot attach.",flush=True)
        record={"autonomous":target_state(dbg)}
        record["attach"]=hot_attach_diagnostic(dbg)
        if record["attach"]["port"]:
            record["retained_traps_autonomous"]=capture_retained_traps(
                dbg,folder/"TTC2038.elf",indices,baseline)
            # Persist the private RAM records before further register or symbol
            # queries can lose the connection, and before any reset.
            evidence(active)["diagnostic"]=record
            save()
            print("FDS efface : registres Trap des deux coeurs.",flush=True)
            record["autonomous_registers"]=trap_snapshot(dbg)
            print("FDS efface : symboles et RAM, sans lecture du secteur efface.",flush=True)
            # Read runtime RAM symbols only; never inspect erased PFlash bytes.
            # Save the original trap snapshot even if symbol resolution fails.
            try:
                dbg.cmd("CORE.select 0.")
                dbg.cmd("Data.LOAD.auto "+quote(folder/"TTC2038.elf")+" /NoCODE")
                keys=PHASE_NEEDED | {a+"."+base_symbol(s) for a in APPS for s in
                                     ("m_tDataset.eStatus","m_tDataset.tBlock.u32Revision","m_boReady","m_boRevoked")}
                diagnostic_aliases=dict(aliases)
                record["symbol_errors"]={}
                for key in sorted(keys):
                    try:
                        diagnostic_aliases.update(resolve(dbg,folder/"TTC2038.elf",{key}))
                    except Exception as exc:
                        record["symbol_errors"][key]=str(exc)
                record["autonomous_phases"]=phase_sample(dbg,diagnostic_aliases)
                symbols={a:("m_tDataset.eStatus","m_tDataset.tBlock.u32Revision","m_boReady") for a in APPS}
                symbols["App01"]+=("gErr_tDST_InvalidApp01Err.tInp.u8SetErr",
                                    "gErr_tDST_Bank1_InvalidApp02Err.tInp.u8SetErr",
                                    "gErr_tDST_Bank2_InvalidApp02Err.tInp.u8SetErr")
                record["autonomous_ram"]={}
                for app,expressions in symbols.items():
                    values=record["autonomous_ram"].setdefault(app,{})
                    for expression in expressions:
                        try:
                            values[expression]=read_value(dbg,app,expression,diagnostic_aliases)
                        except Exception as exc:
                            values[expression+"_error"]=str(exc)
            except Exception as exc:
                record["autonomous_ram_error"]=str(exc)
        # Preserve evidence before any debugger-induced reset.
        evidence(active)["diagnostic"]=record
        save()
        # Separate reproduction under the native debugger, only after the
        # autonomous result is frozen. It is not the autonomous boot evidence.
        fresh=fresh_retained_trap(record.get("retained_traps_autonomous",{}),indices)
        if not live or (not ok and not fresh):
            print("FDS efface : reproduction TRACE32 ciblee apres capture autonome.",flush=True)
            reproduction=record["controlled_reproduction"]={}
            reproduce_erased_trap(dbg,folder,indices,baseline,reproduction,save)
            if "retained_traps" in reproduction:
                record["retained_traps_reproduction"]=reproduction["retained_traps"]
            if "final_registers" in reproduction:
                record["debug_reproduction"]=reproduction["final_registers"]
            save()
        return record

    def erased_boot(indices):
        nonlocal current
        record={}
        # Refuse destructive testing against the old application or an
        # already latched nominal setup. FD10 is read before any erase.
        response=can.read_did(0xFD10)
        before=decode_ecc_trap_did(response.hex())
        record["nominal_fd10"]=before
        evidence(active)["nominal_fd10"]=before
        save()
        if response[3:]!=bytes([0,1]+[0]*18):
            raise RuntimeError("Erased FDS preflight: nominal FD10 must report R_EMPTY and no lock")
        evidence(active)["baseline"]["registers"]=trap_snapshot(dbg)
        baseline_traps=capture_retained_traps(dbg,folder/"TTC2038.elf",indices)
        evidence(active)["baseline"]["retained_traps"]=baseline_traps
        save()
        print("Effacement physique : "+", ".join(f"FDS{i}" for i in indices),flush=True)
        erase_fds(dbg,indices,folder)
        current=None
        record["erase"]=json.loads((folder/"erase_native.json").read_text(encoding="utf-8"))
        evidence(active)["erase"]=record["erase"]
        save()
        live,transition=power_cycle("+BAT",require_live=False)
        record["transition"]=transition
        record["dm1_seen_after_power_on"]=live
        if not target_power(dbg):
            raise RuntimeError("Erased FDS: target power absent before diagnostic probe")
        record["can"]=raw_can(probe_without_dm1=True,extra_dids=(0xFD10,))
        evidence(active).update(record)
        save()
        return record,live,baseline_traps

    def erased_test(indices):
        record,live,baseline_traps=erased_boot(indices)
        # A detached boot is mandatory. Do not attach, reset or reproduce
        # anything during the autonomous observation. The final FD10 must
        # still show the same retained record and lock.
        first=record["can"]
        try:
            core,mask,_=ecc_recovery_expected(indices)
            did=decode_ecc_trap_did(first["uds"].get("FD10",""))
            ready=(did["mask"],did["read_status"],did["core"],did["tcn"],did["tin"])==(mask,2,core,4,6)
        except (ValueError,TypeError):
            ready=False
        if live and ready:
            print(f"RUN degrade autonome : observation CAN {ECC_DEGRADED_OBSERVATION_SECONDS:g} s, sans TRACE32.",flush=True)
            started=time.monotonic()
            record["degraded_observation"]=passive_window(can,ECC_DEGRADED_OBSERVATION_SECONDS)
            record["degraded_observation"]["duration"]=time.monotonic()-started
            evidence(active).update(record)
            save()
            record["final_can"]=raw_can(probe_without_dm1=True,extra_dids=(0xFD10,))
        else:
            record["degraded_observation"]=None
            record["final_can"]=None
        verdict=ecc_recovery_verdict(indices,first,record["degraded_observation"],
                                    record["final_can"],boot,identity)
        record["ecc_recovery"]=verdict
        record["uds_boot_identity_ok"]=first["uds"].get("F180")==boot.hex()
        evidence(active).update(record)
        save()
        # Preserve the autonomous CAN result before any diagnostic attach.
        # On success, the record has been consumed by MATCH, so the former
        # private RAM record is not a required witness. On failure retain the
        # existing exact-build-only diagnosis; never reuse stale addresses.
        if verdict["functional_status"]=="FAIL":
            record["diagnostic"]=erased_diagnostics(live or record["uds_boot_identity_ok"],
                                                   indices,baseline_traps,False)
        else:
            record["diagnostic"]={"status":"SKIPPED","reason":"Autonomous FD10 evidence captured; no debugger reset or attach"}
        return ("REVIEW" if verdict["functional_status"]=="PASS" else "FAIL"),record

    def ecc_degraded_lifecycle(indices):
        """One physical erase per CPU; reuse the fault for B4a, B4b and B5."""
        record,live,_=erased_boot(indices)
        steps=record["steps"]={}
        evidence(active)["steps"]=steps
        initial=ecc_transition_sample(indices,record["can"],boot,identity,cold=True)
        steps["initial_degraded"]={"status":initial["status"],"diagnostic":initial}
        save()
        if not live or initial["status"]!="PASS":
            for key in ("DIAG-B4a","DIAG-B4b","DIAG-B5"):
                steps[key]={"status":"BLOCKED","reason":"Initial degraded recovery not established"}
            return "FAIL",record

        phases=None
        preflight=record["live_debugger"]={}
        try:
            # Attach ONLY after freezing autonomous boot evidence. A failed
            # or stopped attach is never repaired by Go or a debugger reset.
            prepare_fast_debugger(dbg,folder/"TTC2038.elf",preflight)
            phases=extended_aliases(PHASE_NEEDED)
            dbg.cmd("SYStem.Option.RESetBehavior RunRestore")
            sample=phase_sample(dbg,phases)
            preflight["phase_sample"]=sample
            if (not sample["power"] or not all(sample["apps"].get(a,{}).get("phase")==8
                      and sample["apps"].get(a,{}).get("ready")==0 for a in APPS)):
                raise RuntimeError("Degraded precondition: both apps RUN, Ready=0")
        except Exception as exc:
            phases=None
            preflight["error"]=str(exc)
        save()

        # Native UDS soft reset, K30/K15 untouched. No FLASH or forced restart.
        warm=steps["DIAG-B4a"]={"status":"BLOCKED","phases":[],"response":None}
        if phases is not None:
            warm["phases"].append(phase_sample(dbg,phases))
            try:
                status,reason=observe_warm_reset(dbg,can,phases,warm)
                warm.update(status=status,reason=reason)
                if target_power(dbg) and not getattr(can,"closed",False):
                    time.sleep(args.settle)
                    warm["phases"].append(phase_sample(dbg,phases))
                    warm["can"]=raw_can(True,(0xFD10,))
                    warm["diagnostic"]=ecc_transition_sample(indices,warm["can"],boot,identity,initial["fd10"])
                    if warm["diagnostic"]["status"]!="PASS":
                        warm["status"]="FAIL"
                    elif status=="PASS":
                        end=warm["phases"][-1]
                        no_reset=all(str(x.get("reset",{}).get("value","")).strip().upper()
                                     in ("FALSE","0","0.") for x in warm["phases"])
                        if (not warm_restart_observed(warm["phases"]) or not no_reset
                                or not all(end["apps"].get(a,{}).get("phase")==8
                                           and end["apps"].get(a,{}).get("ready")==0 for a in APPS)):
                            warm["status"]="REVIEW"
                else:
                    warm.update(status="FAIL",reason="No powered CAN diagnostic sample after warm reset")
            except Exception as exc:
                warm.update(status="REVIEW" if "diagnostic" not in warm else "FAIL",error=str(exc))
            finally:
                warm["history"]=phase_history(warm["phases"])
                save()
        else:
            warm["reason"]="Live attach/phase acquisition unavailable; no forced reset"
        print(warm["status"],"DIAG-B4a",flush=True)

        # Reuse the native fast T15 observer but expect Ready=0, not nominal 1.
        fast=steps["DIAG-B4b"]={"status":"BLOCKED","phases":[],"on":[]}
        warm_diag=warm.get("diagnostic",{})
        if phases is not None and warm_diag.get("status")=="PASS" and warm.get("response")=="5103":
            try:
                begin=phase_sample(dbg,phases)
                fast["phases"].append(begin)
                if not begin["power"] or any(begin["apps"].get(a,{}).get("phase")!=8
                                              for a in APPS):
                    raise FastObservationIncomplete("Degraded RUN not observed before Fast T15")
                observe_fast_cycle(dbg,phases,fast,timeout=RELAY_SHUTDOWN_TIMEOUT,relay=relay)
                observe_fast_recovery(dbg,phases,fast,timeout=RELAY_FAST_RECOVERY_TIMEOUT,expected_ready=0)
                fast["status"]=fast_phase_verdict(fast,expected_ready=0)
                events=fast.get("relay",[])
                if ([(x["supply"],x["requested_on"]) for x in events]!=[("K15",False),("K15",True)]
                        or not all(x["relay_readback"].get("K30") is True
                                   and x["relay_readback"].get("K15") is x["requested_on"] for x in events)):
                    fast["status"]="REVIEW"
                if target_power(dbg) and not getattr(can,"closed",False):
                    fast["can"]=raw_can(True,(0xFD10,),
                        seconds=max(args.dm1_seconds,ECC_FAST_DM1_ACTIVATION_SECONDS))
                    fast["diagnostic"]=ecc_transition_sample(indices,fast["can"],boot,identity,
                        initial["fd10"],fast_run_at=fast["phases"][-1]["time"],source=can.source)
                    if fast["diagnostic"]["status"]!="PASS":
                        fast["status"]="FAIL"
                else:
                    fast["status"]="FAIL"
            except FastObservationIncomplete as exc:
                fast.update(status="REVIEW",error=str(exc))
            except Exception as exc:
                fast.update(status="FAIL",error=str(exc))
            finally:
                fast["history"]=phase_history(fast["phases"])
                save()
        else:
            fast["reason"]="Warm reset or live phase precondition not established"
        print(fast["status"],"DIAG-B4b",flush=True)

        # Cold recurrence is a separate observation, with debugger Down.
        # Reconfirm relay K15 ON; do not program or read an erased sector.
        cold=steps["DIAG-B5"]={"status":"RUNNING"}
        save()
        if getattr(can,"closed",False) or not target_power(dbg):
            raise RuntimeError("Cannot safely perform degraded K30 recurrence; inspect bench")
        relay.set("K15",True,cold)
        if cold["relay"][-1]["relay_readback"]!={"K30":True,"K15":True}:
            raise RuntimeError("Degraded K30 recurrence requires K30/K15 ON")
        live,transition=power_cycle("+BAT",require_live=False)
        cold["transition"]=transition
        cold["can"]=raw_can(True,(0xFD10,))
        cold["diagnostic"]=ecc_transition_sample(indices,cold["can"],boot,identity,cold=True)
        cold["functional_status"]=cold["diagnostic"]["status"]
        cold["status"]="REVIEW" if live and cold["functional_status"]=="PASS" else "FAIL"
        cold["reason"]="Autonomous renewed DIE and diagnostic recovery; exact physical reset count unmeasured"
        save()
        print(cold["status"],"DIAG-B5",cold["functional_status"],flush=True)
        statuses=[steps[k]["status"] for k in ("DIAG-B4a","DIAG-B4b","DIAG-B5")]
        return ("FAIL" if "FAIL" in statuses else "REVIEW"),record

    def ecc_fd10_ro():
        """Prove rejection after authorized native access, without modifying a diagnostic value."""
        record=evidence(active).setdefault("DIAG-B8",{})
        before=can.read_did(0xFD10)
        decode_ecc_trap_did(before.hex())
        if before[3:]!=bytes([0,1]+[0]*18):
            raise RuntimeError("FD10 RO test requires nominal R_EMPTY")
        record["before"]=before.hex()
        try:
            if getattr(args,"uds_key_selection_error",None):
                raise ValueError(args.uds_key_selection_error)
            words=load_key(BRBL_JSON_DIR,args.uds_key_json,args.uds_security_level)
        except ValueError as exc:
            record.update(status="BLOCKED",reason=str(exc))
            return "BLOCKED",record
        can.start_window()
        try:
            record["authorization"]=authorize(can,words,args.uds_security_level)
            if record["authorization"]["status"]!="PASS":
                record.update(status="BLOCKED",reason="Native SecurityAccess not granted")
                return "BLOCKED",record
            # Same 20 data bytes: if a broken RO implementation accepted
            # the request, we still fail the test, without changing its value.
            reply=can.write_trap_did_probe(before)
            record["response"]=reply.hex()
            after=can.read_did(0xFD10)
            record["after"]=after.hex()
            record["status"]=ecc_ro_verdict(before,reply,after,record["authorization"])
            record["qualification"]="Write denied at authenticated security level; all-level RO is a separate PDT review"
            if any(f.get("error") for f in can.frames):
                record["status"]="FAIL"
        except Exception as exc:
            record.update(status="BLOCKED",error=str(exc))
        finally:
            record["frames"]=[f for f in can.frames if
                 f["id"] in (f"{can.tx:08X}",f"{can.rx:08X}") or f.get("error")]
            save()
        return record["status"],record

    def kernel_reset_test(app):
        phases=extended_aliases(PHASE_NEEDED)
        dbg.cmd("SYStem.Option.RESetBehavior RunRestore")
        record=dict(before=phase_sample(dbg,phases))
        evidence(active)["kernel_reset"]=record
        save()
        if any(record["before"]["apps"].get(a,{}).get("phase")!=8 for a in APPS):
            raise RuntimeError("Kernel reset requires both applications in RUN")
        try:
            record["independent_request_observed"]=independent_reset(dbg,app,record)
        except ValueError as exc:
            if record.get("reset_requested"):
                raise
            record["error"]=str(exc)
            return "BLOCKED",record
        except Exception as exc:
            record["error"]=str(exc)
        try:
            record["after"]=trap_snapshot(dbg)
            # A local kernel reset can be followed by a system reset trigger.
            # Keep this observation separate from the immediate KRST evidence.
            late_scu=record["after"].get("reset_status",{})
            if "value" in late_scu and "before_reset_registers" in record:
                record["scu_changed_after_request"]=(
                    decode_integer(late_scu["value"])!=record["before_reset_registers"]["scu"])
            record["phases_after"]=phase_sample(dbg,phases)
        except Exception as exc:
            record["observation_error"]=str(exc)
        record["can"]=raw_can()
        save()
        # Restore by actual power cycle; do not force the halted CPU to run.
        live,cycle=power_cycle("+BAT",require_live=False)
        record["recovery_cycle"]=cycle
        if not live:
            raise RuntimeError("Nominal application did not recover after core reset")
        record["recovered_can"]=can_case(nominal,record_to=record,key="recovered_can")
        return ("REVIEW" if record.get("independent_request_observed") else "FAIL"),record

    def sync_injection():
        # Inject invalidation at the native DB publication boundary and
        # capture the consumer state while both real tasks are scheduled.
        boundary=extended_aliases(PHASE_NEEDED|SYNC_NEEDED)
        records=[]
        for owner,published,consumer,copy in (
            ("App02","gDb_tRamDatasetStatusApp02","App01","gDbSync_tRamDatasetStatusApp02"),
            ("App01","gDb_tRamSharedParameters","App02","gDbSync_tRamSharedParameters")):
            record=dict(owner=owner,consumer=consumer,precondition={})
            records.append(record)
            evidence(active)["sync_injections"]=records
            verify_setup(nominal,write=False,record_to=record["precondition"])
            boundary=extended_aliases(PHASE_NEEDED|SYNC_NEEDED)
            record["before"]=phase_sample(dbg,boundary)
            save()
            if any(record["before"]["apps"].get(a,{}).get("ready")!=1 for a in APPS):
                raise RuntimeError("Injection requires an accepted pair on both applications")
            field=published+".boDatasetValid"
            remote=copy+".boDatasetValid"
            boundary=extended_aliases(PHASE_NEEDED|SYNC_NEEDED|{a+".m_boRevoked" for a in APPS})
            record["owner_valid_before"]=read_value(dbg,owner,field,boundary)
            record["consumer_valid_before"]=read_value(dbg,consumer,remote,boundary)
            record["consumer_revoked_before"]=read_value(dbg,consumer,"m_boRevoked",boundary)
            if (record["owner_valid_before"]!=1 or record["consumer_valid_before"]!=1
                    or record["consumer_revoked_before"]!=0):
                raise RuntimeError("Valid owner and consumer copies and a clear latch required")
            dbg.cmd(f"CORE.select {APPS.index(owner)}.")
            expression=boundary[owner+"."+published]+".boDatasetValid"
            record["injection_expression"]=expression
            record["injection_attempted"]=True
            save()
            # Bounded repeat at the owner publication only. Do not modify the
            # consumer copy or its latch, and do not halt either application.
            print(f"Synchronisation {owner} -> {consumer} : observation 8 s.",flush=True)
            deadline=time.monotonic()+8
            inject_until=time.monotonic()+5
            samples=record.setdefault("samples",[])
            record["write_count"]=0
            observed=False
            while time.monotonic()<deadline:
                if not observed and time.monotonic()<inject_until and record["write_count"]<500:
                    dbg.cmd(f"CORE.select {APPS.index(owner)}.")
                    dbg.variable.write(expression,0)
                    record["write_count"]+=1
                owner_valid=read_value(dbg,owner,field,boundary)
                consumer_valid=read_value(dbg,consumer,remote,boundary)
                consumer_revoked=read_value(dbg,consumer,"m_boRevoked",boundary)
                phase=phase_sample(dbg,boundary)
                samples.append(dict(time=time.time(),phase=phase,
                     owner_valid=owner_valid,consumer_valid=consumer_valid,
                     consumer_revoked=consumer_revoked))
                if not phase["power"]:
                    raise RuntimeError("Target power lost during RAM injection")
                observed=observed or (consumer_revoked==1 and phase["apps"].get(consumer,{}).get("ready")==0)
                if observed:
                    time.sleep(0.05)
            record.update(sync_injection_observation(samples,consumer))
            record["detail"]=("Receiver invalidation or revocation observed; RAM injection only"
                              if record["status"]=="REVIEW" else
                              "Receiver effect not demonstrated; live publisher may have restored the bit")
            save()
            record["can"]=raw_can(extra_dids=(0xFD10,))
            # Require the actual loss latch, both gates closed and stable,
            # CAN métier inhibited and dataset fault reporting. This is
            # stronger functional evidence, not a physical transport outage.
            final=phase_sample(dbg,boundary)
            record["post_injection_phase"]=final
            record["post_injection_latch"]=read_value(dbg,consumer,"m_boRevoked",boundary)
            frames=record["can"]["frames"]
            dm1=record["can"]["dm1"]
            dtc_observed=bool(dm1) and any((9003,31) in {tuple(x) for x in snap} for snap in dm1)
            gate_closed=all(final["apps"].get(a,{}).get("phase")==8 and
                            final["apps"].get(a,{}).get("ready")==0 for a in APPS)
            clean=not any(f.get("error") for f in frames)
            record["functional_checks"]=dict(receiver_latched=record["post_injection_latch"]==1,
                both_gates_closed=gate_closed,dm1_compat=dtc_observed,
                can_business_inhibited=not business_can_observed(frames),clean_can=clean,
                no_f182=record["can"]["uds"].get("F182")=="7f2222")
            record["functional_status"]=("PASS" if all(record["functional_checks"].values())
                else "FAIL" if record["consumer_revocation_observed"] else "BLOCKED")
            save()
            # Restart the nominal application to remove the RAM-only injection.
            # Continue only after the ordinary FLASH/RAM/CAN verification passes.
            record["restoration"]={}
            record["restoration"].update(verify_setup(nominal,write=False,record_to=record["restoration"]))
            record["restoration"]["status"]="PASS"
            save()
            print(record["status"],owner+" -> "+consumer,record["detail"],flush=True)
        return ("REVIEW" if all(r["status"]=="REVIEW" for r in records) else "BLOCKED"),records

    def uds_nvm_persistence(recovery_only=False):
        """Use native MATCH WriteDataByIdentifier and live RAM readback.

        Use authorized local BRBL JSON and native extended-session SecurityAccess.
        No debugger write to NvMem, security state or keys. Restore originals
        through UDS before proceeding with any destructive FLASH trial.
        """
        items=UDS_NVM_ITEMS
        record=evidence(active).setdefault("persistence_recovery" if recovery_only else "persistence",{})
        record["items"]=[]
        record["steps"]=[]
        record["restore"]= {}
        def values():
            return {f"{did:04X}":read_value(dbg,app,symbol,aliases)
                    for app,did,symbol in items}
        actual_at_entry=values()
        if recovery_only:
            expected_checks={(a,s):v for a,s,v in cases[nominal]["checks"]}
            originals={f"{did:04X}":expected_checks[(app,symbol)] for app,did,symbol in items}
            record["actual_at_entry"]=actual_at_entry
        else:
            originals=actual_at_entry
        record["originals"]=originals
        save()
        if any(type(v) is not int or not 0<=v<=255 for v in originals.values()):
            raise RuntimeError("Unexpected baseline U8 values")
        record["authorization"]=[]
        record["json_directory"]=str(BRBL_JSON_DIR)
        if getattr(args,"uds_key_json",None) is not None:
            record["json_file"]=Path(args.uds_key_json).name
        def login():
            can.start_window()
            outcome=authorize(can,words,args.uds_security_level)
            record["authorization"].append(outcome)
            save()
            if any(f.get("error") for f in can.frames):
                raise RuntimeError("CAN error during SecurityAccess")
            print("UDS SecurityAccess:",outcome,flush=True)
            return outcome["status"]=="PASS"
        try:
            selection_error=getattr(args,"uds_key_selection_error",None)
            if selection_error:
                raise ValueError(selection_error)
            words=load_key(BRBL_JSON_DIR,args.uds_key_json,args.uds_security_level)
        except ValueError as exc:
            record["authorization_error"]=str(exc)
            if recovery_only:
                raise RuntimeError("Initial NvMem recovery requires the selected BRBL JSON") from exc
            record["restoration"]=verify_setup(nominal,write=False)
            record["restoration"]["status"]="PASS"
            save()
            return "BLOCKED",record
        if (not recovery_only or actual_at_entry!=originals) and not login():
            if recovery_only:
                raise RuntimeError("SecurityAccess refused during initial NvMem recovery")
            record["restoration"]=verify_setup(nominal,write=False)
            record["restoration"]["status"]="PASS"
            save()
            return "BLOCKED",record
        def write(did,value,step):
            can.start_window()
            entry=dict(did=f"{did:04X}",value=value,attempt=1)
            step.append(entry)
            save()
            try:
                response=can.write_u8_did(did,value)
                entry["response"]=response.hex()
                entry["response_received_at"]=time.time()
            except Exception as exc:
                entry["error"]=str(exc)
                raise
            finally:
                entry["frames"]=[f for f in can.frames if
                    f["id"] in (f"{can.tx:08X}",f"{can.rx:08X}") or f.get("error")]
                save()
            if any(f.get("error") for f in can.frames):
                raise RuntimeError("CAN error during UDS write")
            print(f"UDS write {did:04X}: {response.hex(' ').upper()}",flush=True)
            return response
        requested={}
        verdict="PASS"
        for app,did,symbol in (() if recovery_only else items):
            key=f"{did:04X}"
            new=(originals[key]+1)%256
            item=dict(app=app,did=key,symbol=symbol,original=originals[key],
                      requested=new,attempts=[])
            record["items"].append(item)
            # If a response is lost, the write may still have completed.
            # Do not continue to destructive tests with uncertain NvMem.
            response=write(did,new,item["attempts"])
            actual=values()
            item["readback"]=actual
            if response==bytes([0x6E,did>>8,did&255]):
                requested[key]=new
                if actual[key]!=new:
                    verdict="FAIL"
                    item["status"]="FAIL"
                else:
                    item["status"]="PASS"
            elif response in (b"\x7f\x2e\x33",b"\x7f\x2e\x7e",b"\x7f\x2e\x7f") and actual[key]==originals[key]:
                item["status"]="BLOCKED"
                if verdict=="PASS":
                    verdict="BLOCKED"
            else:
                item["status"]="FAIL"
                verdict="FAIL"
                if actual[key]!=originals[key]:
                    requested[key]=new
            save()
        expected={**originals,**requested}
        if requested:
            # Immediate persistence must be challenged BEFORE any warm reset
            # or normal K15 shutdown could save a dirty native list.
            record["qualification_order"]=["UDS_2E","K30_OFF_ON","warm_reset"]
            record["before_cold_cut"]=phase_sample(dbg,extended_aliases(PHASE_NEEDED))
            if any(record["before_cold_cut"]["apps"].get(a,{}).get("phase")!=8 for a in APPS):
                raise RuntimeError("Both applications must be in RUN before the direct K30 cut")
            save()
            print("Persistence: direct K30 OFF/ON, keep KL15 ON; no shutdown or warm reset.",flush=True)
            live,transition=power_cycle("+BAT",require_live=False)
            record["battery_cycle"]=transition
            if not live:
                raise RuntimeError("No autonomous DM1 after persistence power cycle")
            record["live_attach"]={}
            prepare_fast_debugger(dbg,folder/"TTC2038.elf",record["live_attach"])
            record["cold_readback"]=values()
            print("Cold persistence readback:",record["cold_readback"],"expected:",expected,flush=True)
            if record["cold_readback"]!=expected:
                verdict="FAIL"
            try:
                record["cold_can"]=can_case(nominal,record_to=record,key="cold_can")
            except RuntimeError as exc:
                record["cold_can_error"]=str(exc)
                verdict="FAIL"
                if can.closed or not target_power(dbg):
                    raise
            save()
            # This independent restart check must not precede the cold proof.
            phases=extended_aliases(PHASE_NEEDED|{a+".m_boReady" for a in APPS})
            reset=dict(phases=[phase_sample(dbg,phases)])
            record["warm_reset"]=reset
            status,reason=observe_warm_reset(dbg,can,phases,reset)
            reset.update(status=status,reason=reason)
            save()
            if status=="PASS":
                reset["readback"]=values()
                if reset["readback"]!=expected:
                    verdict="FAIL"
            elif status=="FAIL":
                verdict="FAIL"
            elif verdict=="PASS":
                verdict="REVIEW"
            if not target_power(dbg) or can.closed:
                raise RuntimeError("Uncertain target state after warm reset")
        # Restore both original scalar values via the same native UDS path.
        # Read live state first: never perform a blind corrective write.
        actual=values()
        record["before_restore"]=actual
        if actual!=originals:
            if not recovery_only and not login():
                raise RuntimeError("SecurityAccess refused during native NvMem restoration")
            for app,did,symbol in items:
                key=f"{did:04X}"
                if actual[key]!=originals[key]:
                    attempts=record["restore"].setdefault(key,[])
                    response=write(did,originals[key],attempts)
                    if response!=bytes([0x6E,did>>8,did&255]):
                        raise RuntimeError("Original NvMem value could not be restored: "+key)
            record["restored_ram_before_cut"]=values()
            if record["restored_ram_before_cut"]!=originals:
                raise RuntimeError("Original NvMem readback mismatch")
        if recovery_only or requested or record["restore"]:
            # 6E now guarantees the owner's completed full-list store.
            # Do not let a normal shutdown conceal a restoration failure.
            record["before_restore_cut"]=phase_sample(dbg,extended_aliases(PHASE_NEEDED))
            if any(record["before_restore_cut"]["apps"].get(a,{}).get("phase")!=8 for a in APPS):
                raise RuntimeError("Both applications must be in RUN before restoration K30 cut")
            save()
            print("NvMem restoration: direct K30 OFF/ON; keep KL15 ON.",flush=True)
            live,transition=power_cycle("+BAT",require_live=False)
            record["restore_battery_cycle"]=transition
            save()
            if not live:
                raise RuntimeError("No autonomous DM1 after NvMem restoration K30 cut")
        # Always check the autonomous state before any debugger reset.
        record["restoration"]= {}
        record["restoration"].update(verify_setup(nominal,write=False,record_to=record["restoration"],restart=False))
        record["restoration"]["status"]="PASS"
        save()
        return verdict,record

    def interrupted_write(kind):
        nonlocal current
        record={}
        if relay is not None and args.relay_flash_cut_delay is None:
            return "BLOCKED", {"reason": "Set --relay-flash-cut-delay for timed USB interruption; "
                                        "measure normal commit duration first"}
        evidence(active)["interruption"]=record
        save()
        def hook(debug,commit,ranges):
            try:
                return native_commit_attempt(debug,commit,ranges,record,relay,args.relay_flash_cut_delay)
            finally:
                save()
        current=None
        if kind=="DST":
            program_pair(dbg,folder/alternate,indices=(0,),interrupt_commit=hook)
        else:
            program_msw(dbg,msw,interrupt_commit=hook)
        # No read of an incompletely programmed sector before recovery.
        record["can_after_power_on"]=raw_can()
        save()
        # Actual commit attempt and OFF/ON were executed. A manual switch and
        # native command error cannot prove a particular flash page was BUSY.
        return "REVIEW",record

    try:
        def ensure_debugger(require_power=True):
            nonlocal dbg
            if dbg is None:
                import lauterbach.trace32.rcl as t32
                dbg=connect_trace32(t32,args)
                report["initial_trace32"]=target_state(dbg)
                save()
            if require_power and not target_power(dbg):
                raise RuntimeError("TRACE32 ne détecte pas la cible alimentée")

        # Open the selected Vector channel before actuating power, but acquire
        # fresh CAN evidence only after the controlled startup has settled.
        can=connect_can()
        if relay is not None:
            ensure_debugger(require_power=False)
            startup=report.setdefault("initial_relay_power",{})
            try:
                initialise_relay_power(dbg,relay,startup,args.settle)
            except Exception as exc:
                startup.update(status="FAIL",error=str(exc))
                raise
            finally:
                save()
        initial=passive_window(can,args.dm1_seconds)
        report["initial_can"]=initial
        save()

        def recover_initial_can():
            ensure_debugger()
            print("Ancien MSW silencieux : recuperation +BAT avant toute programmation.",flush=True)
            live,transition=power_cycle("+BAT",require_live=False)
            report["initial_power_recovery"]=transition
            save()
            if not live:
                raise RuntimeError("POWER ON confirme mais aucun DM1 apres recuperation : aucune programmation")
            if any(f.get("error") for f in transition["dm1_after"]["frames"]):
                raise RuntimeError("Erreurs CAN0 pendant recuperation : aucune programmation")
            fresh=passive_window(can,args.dm1_seconds)
            report["initial_can_after_recovery"]=fresh
            save()
            return fresh

        # Explicit image loading permits a cold restart of the old software
        # before the identity check, never bypasses that check.
        boot=preflight_boot(can,initial,recover_initial_can if args.load_msw and relay is None else None)
        report["initial_brbl"]=boot.hex()
        save()
        ensure_debugger()
        # Selected/retry tests verify the existing nominal image unless the
        # operator explicitly requests loading the new reference build.
        if args.case in (None,"all") or args.load_msw:
            program_msw(dbg,msw)
            program_pair(dbg,folder/nominal)
        # Selected non-destructive lifecycle trials must not hide state with a setup reset.
        # A standalone battery test, like the KL15 lifecycle tests, is a
        # read-only observation of the already programmed nominal ECU.
        fast_only=(set(selected)<={"fast_kl15_restart","vehicle_mode_restart",
                                   "kl15_shutdown_restart","battery_cut_restart"}
                   and not args.load_msw)
        recovering=getattr(args,"restore_uds_nvm",False)
        baseline=ram_flash(nominal,restart=not (fast_only or recovering),uds_recovery=recovering)
        identity=bytes.fromhex(baseline["msw_identity"])
        initial_can=can_case(nominal)
        if recovering:
            status,data=uds_nvm_persistence(recovery_only=True)
            if status!="PASS":
                raise RuntimeError("Initial NvMem recovery not verified")
            result(active,"PASS","Native UDS recovery verified after direct K30 power cycle",
                   ram_flash=data["restoration"]["ram_flash"],can=data["restoration"]["can"],
                   recovery_entry=baseline,persistence_recovery=data)
        else:
            result(active,"PASS",ram_flash=baseline,can=initial_can)

        if preparing_recovery:
            active=selected[0]
            indices={"erased_FDS0":(0,),"erased_FDS1":(1,),"erased_FDS0_FDS1":(0,1)}[active]
            recovery_dir=report_path.parent.parent/report_path.stem
            record=evidence(active)
            prepare_can_recovery_fault(dbg,relay,folder,manifest,indices,recovery_dir,record,save)
            report.update(status="AWAITING_CAN_RECOVERY",restoration="NOT_RUN")
            save()
            # This success concerns fault preparation ONLY, not qualification.
            # The normal restoration block must never run for this mode.
            return 0

        for active in selected:
            evidence(active)["status"]="RUNNING"
            save()
            print("\nESSAI :",active,flush=True)
            # Known nominal baseline before each independent injection.
            # No reprogramming if already nominal; native reset is setup only.
            # Attach baseline evidence before collecting it so an interrupted
            # setup is also saved in the right scope, never as the test result.
            setup=evidence(active).setdefault("baseline",{})
            verify_setup(nominal,write=False,record_to=setup,restart=not fast_only)
            save()
            if active=="dst_only_preservation":
                data=verify_setup(alternate,write=True)
                result(active,"PASS","DST changed; MSW addressed bytes preserved",**data)
                recover(active)
            elif active=="msw_only_preservation":
                verify_setup(alternate,write=True,
                             record_to=evidence(active).setdefault("pre_msw_programming",{}))
                program_msw(dbg,msw)
                data=verify_setup(alternate,write=False)
                result(active,"PASS","Same MSW reprogrammed; both FDS preserved",**data)
                recover(active)
            elif active=="vehicle_mode_restart":
                record=evidence(active).setdefault("vehicle_mode",{})
                try:
                    phases=extended_aliases(PHASE_NEEDED|VEHICLE_NEEDED)
                except ValueError as exc:
                    result(active,"BLOCKED","Temporary K15 counter symbols unavailable: "+str(exc))
                    continue
                try:
                    observe_vehicle_cycle(dbg,can,phases,record,
                                          timeout=RELAY_SHUTDOWN_TIMEOUT if relay is not None else 120,
                                          relay=relay)
                finally:
                    save()
                status=vehicle_verdict(record)
                print("CAN0 cyclic timing:",record["cyclic_can"],flush=True)
                # Preserve the measured verdict and do not reset to conceal a failure.
                if status=="FAIL":
                    result(active,status,"; ".join(record["violations"]),vehicle_mode=record)
                    raise RuntimeError("Vehicle Mode: observed functional violation; inspect bench")
                # Check live RAM, exact FDS/MSW and UDS/DM1 without a target reset.
                post=evidence(active).setdefault("post_vehicle_mode",{})
                verify_setup(nominal,write=False,record_to=post,restart=False)
                if post.get("fast_debugger_preflight",{}).get("attach"):
                    record["incomplete"].append("debugger reattach after observation")
                    status="REVIEW"
                result(active,status,"; ".join(record["incomplete"]) or "RUN maintained; CAN0 cyclic timing and Dataset nominal",
                       vehicle_mode=record,phase_history=phase_history(record["phases"]))
            elif active in ("kl15_shutdown_restart","fast_kl15_restart","restart_App01_crc","restart_App02_crc"):
                name=nominal if not active.startswith("restart_") else active[len("restart_"):]
                if name!=nominal:
                    verify_setup(name,write=True,
                                 record_to=evidence(active).setdefault("fault_setup",{}))
                try:
                    status,data=lifecycle_case(name,fast=active=="fast_kl15_restart")
                    result(active,status,"Observed MATCH phases and CAN",**data)
                except ValueError as exc:
                    result(active,"BLOCKED","Phase symbols unavailable: "+str(exc))
                if name!=nominal:
                    recover(active)
            elif active=="battery_cut_restart":
                live,transition=power_cycle("+BAT")
                if not live:
                    raise RuntimeError("POWER ON sans DM1")
                # Verify the actual autonomous restart, never a state obtained
                # by restarting the ECU through TRACE32. Any failed readback
                # aborts before the final nominal verification can run.
                post=evidence(active).setdefault("post_lifecycle",{})
                verify_setup(nominal,write=False,record_to=post,restart=False)
                post["final_state"]=target_state(dbg)
                transition["battery_restart_evidence"]=battery_restart_checks(transition,post)
                save()
                if not all(transition["battery_restart_evidence"].values()):
                    raise RuntimeError("Battery restart: incomplete or nonconforming live evidence: "+
                                       str(transition["battery_restart_evidence"]))
                result(active,"PASS","Autonomous +BAT restart; live RAM/FLASH/CAN without target reset",
                       transition=transition,can=post["can"])
            elif active.startswith("warm_reset_"):
                name=active[len("warm_reset_"):]
                name=nominal if name=="nominal" else name
                if name!=nominal:
                    verify_setup(name,write=True,
                                 record_to=evidence(active).setdefault("fault_setup",{}))
                try:
                    status,data=warm_reset(name)
                    result(active,status,data.get("reason","Observation UDS 11 03"),warm_reset=data)
                except ValueError as exc:
                    result(active,"BLOCKED","Soft reset phase observation unavailable: "+str(exc))
                if report["results"][active]["status"]=="FAIL":
                    # Preserve the failed test independently of its recovery.
                    # Never write an image or reset to hide the failure.
                    recover_warm_reset(active,name)
                if name!=nominal:
                    recover(active)
            elif active in PROGRAMMED_EMPTY_CASES:
                name=PROGRAMMED_EMPTY_CASES[active]
                origin=cases[name]["native_empty_fds"]
                evidence(active)["native_empty_fds"]=origin
                save()
                # Setup verifies the complete programmed sectors and the
                # expected rejected-dataset RAM/CAN state before the cold boot.
                verify_setup(name,write=True,
                             record_to=evidence(active).setdefault("fault_setup",{}))
                live,transition=power_cycle("+BAT")
                if not live:
                    # No FLASH reads or forced startup before recording failure.
                    attach=hot_attach_diagnostic(dbg)
                    diagnostic={"attach":attach}
                    if attach["port"]:
                        diagnostic["registers"]=trap_snapshot(dbg)
                    result(active,"FAIL","Zero-programmed FDS: no autonomous DM1",
                           transition=transition,diagnostic=diagnostic)
                else:
                    # Capture UDS and fresh DM1 before any debugger reset or
                    # nominal restoration. A failed comparison aborts safely.
                    result(active,"PASS","Native zero-programmed FDS; autonomous CAN/UDS",
                           transition=transition,can=can_case(name))
                recover(active)
            elif active in ECC_LIFECYCLE_CASES:
                indices=(0,) if active=="ecc_degraded_FDS0" else (1,)
                status,data=ecc_degraded_lifecycle(indices)
                result(active,status,"Degraded MATCH lifecycle and physical recurrence",**data)
                recover(active)
                # The native restoration check also proves the nominal gate.
                final=raw_can(True,(0xFD10,))
                expected=report["results"][active+"_restoration"]["can"]["actual_uds"]
                check=nominal_ecc_sample(final,expected)
                evidence(active)["DIAG-B7"]={"status":check["status"],"diagnostic":check,"can":final}
                save()
                if check["status"]!="PASS":
                    raise RuntimeError("Nominal ECC diagnostic restoration failed")
            elif active=="ecc_fd10_ro":
                status,data=ecc_fd10_ro()
                result(active,status,"Authorized full-length FD10 write rejection",**{"DIAG-B8":data})
            elif active in ERASED_CASES:
                indices={"erased_FDS0":(0,),"erased_FDS1":(1,),"erased_FDS0_FDS1":(0,1)}[active]
                status,data=erased_test(indices)
                result(active,status,"Autonomous ECC recovery; functional verdict in ecc_recovery, physical reset count not proven",**data)
                recover(active)
            elif active.startswith("independent_core_reset_"):
                status,data=kernel_reset_test(active.rsplit("_",1)[1])
                result(active,status,"Hardware CPU kernel reset; response characterization",kernel_reset=data)
            elif active=="uds_nvm_persistence":
                status,data=uds_nvm_persistence()
                result(active,status,"Native UDS writes, live warm/cold readback and nominal restoration",persistence=data)
            elif active=="sync_loss_after_ack":
                try:
                    status,data=sync_injection()
                    functional=("PASS" if all(x.get("functional_status")=="PASS" for x in data)
                                else "FAIL" if any(x.get("functional_status")=="FAIL" for x in data) else "BLOCKED")
                    result(active,"FAIL" if functional=="FAIL" else status,
                           "RAM publication injection after ACK, both directions; actual sync outage not proven",
                           injections=data,functional_status=functional)
                except ValueError as exc:
                    # A missing symbol may arise after a prior RAM write.
                    # Never continue on an unverified nominal recovery.
                    recovery=evidence(active).setdefault("blocked_recovery",{})
                    recovery.update(verify_setup(nominal,write=False,record_to=recovery))
                    recovery["status"]="PASS"
                    result(active,"BLOCKED","Required boundary symbols unavailable: "+str(exc))
            elif active=="interrupted_DST_between_sectors":
                program_pair(dbg,folder/alternate,indices=(0,))
                current=None
                live,transition=power_cycle("+BAT",require_live=False)
                data=raw_can() if live else None
                ok=data is not None and matches_fault(data,[{(9018,31)}])
                result(active,"PASS" if ok else "FAIL","Between complete FDS commits",
                       transition=transition,can=data)
                recover(active)
            elif active in ("interrupted_DST_active_write","interrupted_MSW_active_write"):
                kind="MSW" if "_MSW_" in active else "DST"
                status,data=interrupted_write(kind)
                result(active,status,"Native commit attempt; physical page BUSY not proven",interruption=data)
                if status != "BLOCKED":
                    recover(active,reload_msw=kind=="MSW")
            else:
                raise RuntimeError("Unimplemented selected case "+active)

        active="restoration"
        # Always verify final nominal MSW/DST and RAM after selected tests.
        # After isolated lifecycle trials (including +BAT), verify actual
        # resumed RAM, FLASH and CAN rather than masking it with a reset.
        # The same read-only preflight handles any required hot reattach.
        result(active,"PASS",**verify_setup(nominal,write=False,restart=not fast_only))
        report["restoration"]="PASS"
        report["status"]="COMPLETED"
    except BaseException as exc:
        record_campaign_abort(report,active,exc)
        print("ARRET :",exc,flush=True)
        print("Aucune restauration automatique si l'état FLASH ou l'alimentation est incertain.",flush=True)
        raise
    finally:
        # A failed close/save must never mask the exception that stopped the bench.
        original_error=sys.exc_info()[1]
        close_error=None
        try:
            if can is not None:
                can.close()
        except Exception as exc:
            close_error=exc
            report["can_close_error"]=str(exc)
            if original_error is None:
                report.update(status="ABORTED",error=str(exc),error_kind="CAN_CLOSE")
        try:
            save()
        except Exception as exc:
            print("Derniere sauvegarde du rapport impossible :",exc,flush=True)
            if original_error is None and close_error is None:
                raise
        finally:
            print("Rapport :",report_path,flush=True)
        if close_error is not None and original_error is None:
            raise close_error
    return 0 if all(r["status"]=="PASS" for r in report["results"].values()) else 1


def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument("folder",type=Path,nargs="?")
    ap.add_argument("--port",type=int,default=TRACE32_PORT)
    ap.add_argument("--trace32-exe",type=Path,default=TRACE32_EXE)
    ap.add_argument("--trace32-config",type=Path,default=TRACE32_CONFIG)
    ap.add_argument("--start-timeout",type=float,default=TRACE32_START_TIMEOUT)
    ap.add_argument("--protocol",choices=("TCP","UDP"),default=TRACE32_PROTOCOL)
    ap.add_argument("--settle",type=float,default=RUNTIME_SETTLE)
    ap.add_argument("--aliases",type=Path,help="Output path for automatically resolved aliases (default: campaign aliases.json)")
    ap.add_argument("--program",action="store_true",help="Authorize complete FDS programming and target resets on isolated bench")
    ap.add_argument("--case",default=None, help="Routine HW: all/pending; remaining (points 1,2,4,5); power (requires USB relay); explicit named cases")
    ap.add_argument("--can-check",action="store_true",help="Validate CAN0 via Vector CANalyzer logical channel 3")
    ap.add_argument("--can-channel",type=int,default=CAN_CHANNEL)
    ap.add_argument("--vector-dll-dir",type=Path,default=VECTOR_DLL_DIR,help="Directory containing the existing Vector XL DLL")
    ap.add_argument("--can-app",default=CAN_APP_NAME)
    ap.add_argument("--can-global-index",type=int,default=CAN_GLOBAL_INDEX,help="Override application mapping with explicit XL global index (zero-based)")
    ap.add_argument("--can-bitrate",type=int,default=CAN_BITRATE)
    ap.add_argument("--can-shared",action="store_true",help="Use an already active Vector CAN channel without init access")
    ap.add_argument("--uds-timeout",type=float,default=UDS_TIMEOUT)
    ap.add_argument("--uds-pad",type=lambda x:int(x,0),default=UDS_PAD_BYTE)
    ap.add_argument("--can-probe",action="store_true",help="CAN-only read-only F181 probe; no TRACE32 connection or FLASH")
    ap.add_argument("--can-list",action="store_true",help="List Vector hardware without opening a CAN channel")
    ap.add_argument("--can-allow-quiet",action="store_true",help="Allow one F181 probe on a deliberately quiet bus (probe only)")
    ap.add_argument("--uds-tx",type=lambda x:int(x,0),default=UDS_TX_ID)
    ap.add_argument("--uds-rx",type=lambda x:int(x,0),default=UDS_RX_ID)
    ap.add_argument("--dm1-source",type=lambda x:int(x,0),default=DM1_SOURCE)
    ap.add_argument("--dm1-seconds",type=float,default=DM1_SECONDS)
    ap.add_argument("--observe",action="store_true",help="Capture a single already-programmed case without FLASH writes")
    ap.add_argument("--relay-list", action="store_true", help="List USBRelay2 IDs and read outputs")
    ap.add_argument("--relay-set", nargs=2, metavar=("SUPPLY", "STATE"),
                    help="Set one output on the isolated bench: K30 or K15, ON or OFF")
    ap.add_argument("--relay-id", help="Use this USBRelay2 ID for final hardware tests; NO K30/R1 and K15/R2")
    ap.add_argument("--relay-flash-cut-delay", type=float, help="Seconds after launching native FLASH commit before USB K30 cut")
    ap.add_argument("--uds-key-json",type=Path,help="Local BRBL JSON directly inside Brbl/Custom_Json; otherwise prompt with numbered list")
    ap.add_argument("--restore-uds-nvm",action="store_true",help="Restore only the two known bench U8 values through native UDS and verify after direct K30 power cycle before the selected final HW tests; no FLASH programming for recovery")
    ap.add_argument("--uds-security-level",type=lambda x:int(x,0),choices=(1,3,5,7,9,11,13),default=13,
                    help="Configured UDS seed subfunction (default 0x0D development)")
    ap.add_argument("--dst", type=Path, help="Excel nominal DST HEX for --final-hw")
    ap.add_argument("--final-hw",action="store_true",help="Automatic complementary HW bench campaign (TRACE32, KL15 and +BAT)")
    ap.add_argument("--load-msw",action="store_true",help="Explicitly load reference MSW and nominal DST before selected final HW tests")
    ap.add_argument("--diagnose-init",action="store_true",help="Read live MATCH/LIN init state without reset, FLASH or CAN")
    ap.add_argument("--review-ecc-report",type=Path,metavar="REPORT",
                    help="Offline review of saved Fast T15 and FD10 RO evidence; no hardware")
    ap.add_argument("--verify-dst-flash-uds",type=Path,metavar="REPORT",
                    help="BENCH ONLY: read and compare both FDS against successful RecoveryUDS report; power cycle but no FLASH writes")
    ap.add_argument("--recover-dst-uds",type=Path,metavar="REPORT",
                    help="BENCH ONLY: autonomous DST recovery from preparation report, no TRACE32/Downloader")
    ap.add_argument("--fdr",type=Path,help="Current TTC2038 FDR inside Brbl (auto-select only if unique)")
    ap.add_argument("--verify-can-recovery",type=Path,metavar="REPORT",
                    help="CAN-only nominal verification after independent UdsDownloader; no TRACE32")
    ap.add_argument("--downloader-log",type=Path,help="Optional actual industrial downloader log to hash for review")
    ap.add_argument("--prepare-can-recovery",action="store_true",
                    help="BENCH ONLY: erase one explicitly selected FDS case, leave K30/K15 OFF; no automatic restoration")
    args=ap.parse_args()
    if args.fdr and not args.recover_dst_uds:
        ap.error("--fdr requires --recover-dst-uds")
    if args.recover_dst_uds or args.verify_dst_flash_uds:
        if (bool(args.recover_dst_uds)==bool(args.verify_dst_flash_uds)
                or args.program!=bool(args.recover_dst_uds)
                or not args.relay_id or any((args.folder,args.final_hw,args.observe,
                args.diagnose_init,args.can_check,args.can_list,args.can_probe,args.can_allow_quiet,
                args.relay_set,args.relay_list,args.load_msw,args.prepare_can_recovery,
                args.verify_can_recovery,args.review_ecc_report,args.downloader_log,
                args.restore_uds_nvm,args.case,args.dst,args.relay_flash_cut_delay is not None))):
            ap.error("Choose --recover-dst-uds --program or --verify-dst-flash-uds WITHOUT --program; both require --relay-id; standalone CAN only")
        if (args.can_channel<1 or args.dm1_seconds<2 or args.can_bitrate<=0
                or not math.isfinite(args.uds_timeout) or args.uds_timeout<=0
                or not 0<=args.uds_pad<=255
                or (args.can_global_index is not None and args.can_global_index<0)
                or not (0<=args.dm1_source<=255 and 0<=args.uds_tx<=0x1fffffff and 0<=args.uds_rx<=0x1fffffff)):
            ap.error("Invalid CAN configuration")
        return recover_dst_uds(args)
    if args.review_ecc_report:
        if any((args.folder,args.program,args.final_hw,args.observe,args.diagnose_init,
                args.can_check,args.can_list,args.can_probe,args.can_allow_quiet,args.relay_id,
                args.relay_set,args.relay_list,args.load_msw,args.prepare_can_recovery,
                args.verify_can_recovery,args.downloader_log,args.restore_uds_nvm,args.case,
                args.relay_flash_cut_delay is not None)):
            ap.error("--review-ecc-report is a standalone offline review")
        return review_ecc_lifecycle_report(args.review_ecc_report)
    if args.downloader_log and not args.verify_can_recovery:
        ap.error("--downloader-log requires --verify-can-recovery")
    if args.verify_can_recovery:
        if any((args.folder,args.program,args.final_hw,args.observe,args.diagnose_init,
                args.can_list,args.can_probe,args.can_allow_quiet,args.relay_id,args.relay_set,args.relay_list,
                args.load_msw,args.prepare_can_recovery,args.restore_uds_nvm,args.case,
                args.relay_flash_cut_delay is not None)):
            ap.error("--verify-can-recovery is CAN only; excludes all programming, relay and TRACE32 actions")
        args.can_check=True
    if args.prepare_can_recovery and (
            not args.final_hw or not args.program or not args.relay_id
            or args.case not in ERASED_CASES or args.load_msw or args.restore_uds_nvm
            or args.relay_set or args.relay_list or args.relay_flash_cut_delay is not None
            or args.diagnose_init or args.observe or args.can_probe or args.can_list):
        ap.error("--prepare-can-recovery requires --final-hw --program --relay-id and one explicit erased_FDS0/erased_FDS1/erased_FDS0_FDS1; no automatic restore or other actions")
    if args.restore_uds_nvm and (not args.final_hw or not args.program or args.load_msw
            or args.case in (None,"all")):
        ap.error("--restore-uds-nvm requires an explicit --final-hw --program case and excludes --load-msw")
    if args.relay_list:
        if any((args.folder, args.program, args.final_hw, args.observe, args.diagnose_init,
                args.can_list, args.can_probe, args.can_check, args.relay_id,
                args.relay_flash_cut_delay is not None, args.relay_set)):
            ap.error("--relay-list is a standalone diagnostic")
        list_boards()
        return 0
    if args.relay_set:
        supply, state = map(str.upper, args.relay_set)
        if (not args.relay_id or supply not in ("K30", "K15") or state not in ("ON", "OFF")
                or any((args.folder, args.program, args.final_hw, args.observe, args.diagnose_init,
                        args.can_list, args.can_probe, args.can_check, args.relay_flash_cut_delay is not None))):
            ap.error("--relay-id ID --relay-set {K30,K15} {ON,OFF} is a standalone bench action")
        evidence = {}
        BenchPower(args.relay_id).set(supply, state == "ON", evidence)
        print(json.dumps(evidence, indent=2))
        return 0
    if args.relay_id and not (args.final_hw and args.program):
        ap.error("--relay-id requires --final-hw --program")
    if args.relay_flash_cut_delay is not None and (
            not args.relay_id or not math.isfinite(args.relay_flash_cut_delay)
            or not 0 < args.relay_flash_cut_delay < 120):
        ap.error("--relay-flash-cut-delay requires --relay-id and a delay between 0 and 120 s")
    if args.load_msw and (not args.final_hw or not args.program or args.diagnose_init):
        ap.error("--load-msw requires --final-hw --program")
    if args.diagnose_init:
        if (args.program or args.final_hw or args.observe or args.folder or args.case
                or args.can_check or args.can_probe or args.can_list or args.can_allow_quiet):
            ap.error("--diagnose-init is a standalone read-only mode")
        if not 1<=args.port<=65535:
            ap.error("Invalid port")
        return diagnose_current_init(args)
    if args.final_hw:
        if (not args.program or args.folder or args.observe or args.can_probe
                or args.can_list or args.can_allow_quiet):
            ap.error("--final-hw --program [--case pending|erased|blank|name[,name]] (isolated bench only)")
        if args.case=="power" and not args.relay_id:
            ap.error("--case power requires --relay-id for automatic K30/K15 operation")
        try:
            requested=select_final_cases(args.case,{},[])
        except ValueError as exc:
            ap.error(str(exc))
        if set(requested) & set(ECC_LIFECYCLE_CASES) and not args.relay_id:
            ap.error("Degraded ECC lifecycle requires --relay-id for automatic K30/K15 operation")
        args.can_check=True
    elif args.folder is None and not (args.can_list or args.can_probe or args.verify_can_recovery):
        ap.error("A campaign folder is required outside --final-hw")
    if args.observe and (args.program or not args.case):
        ap.error("--observe requires --case and excludes --program")
    if not 1 <= args.port <= 65535 or not 1 <= args.start_timeout <= 300:
        ap.error("Invalid port or start timeout")
    folder=args.folder.resolve() if args.folder else None
    if (args.can_probe or args.can_list) and (args.program or args.observe or args.can_check):
        ap.error("Standalone CAN diagnostics exclude --program, --observe and --can-check")
    if args.can_probe and args.can_list:
        ap.error("Choose --can-probe or --can-list")
    if args.can_allow_quiet and not args.can_probe:
        ap.error("--can-allow-quiet requires --can-probe")
    if args.can_list:
        if __package__:
            from .CanEvidence import list_can
        else:
            from CanEvidence import list_can
        list_can(args.vector_dll_dir)
        return 0
    if args.can_check or args.can_probe:
        if (args.can_channel<1 or args.dm1_seconds<2 or args.can_bitrate<=0
                or args.uds_timeout<=0 or not 0<=args.uds_pad<=255
                or (args.can_global_index is not None and args.can_global_index<0)
                or not (0<=args.dm1_source<=255 and 0<=args.uds_tx<=0x1fffffff and 0<=args.uds_rx<=0x1fffffff)):
            ap.error("Invalid CAN configuration")
        if __package__:
            from .CanEvidence import open_can
        else:
            from CanEvidence import open_can
        def connect_can():
            return open_can(args.can_channel,args.uds_tx,args.uds_rx,args.dm1_source,args.vector_dll_dir,
                            app_name=args.can_app,global_index=args.can_global_index,bitrate=args.can_bitrate,
                            timeout=args.uds_timeout,pad=args.uds_pad,max_errors=CAN_MAX_ERRORS,
                            passive_seconds=CAN_PASSIVE_SECONDS,allow_quiet=args.can_allow_quiet,
                            shared=args.can_shared)
    if args.verify_can_recovery:
        return verify_industrial_recovery(args,connect_can)
    if args.can_probe:
        evidence=connect_can()
        try:
            evidence.check_bus()
            response=evidence.read_did(0xF181)
            print("F181 raw response:",response.hex(" ").upper(),flush=True)
            return 0 if response[:3]==b"\x62\xf1\x81" and len(response)==19 else 1
        finally:
            print("CAN probe:",evidence.summary(),flush=True)
            if folder is not None and folder.is_dir():
                (folder/"can_probe.json").write_text(json.dumps(evidence.frames,indent=2)+"\n",encoding="utf-8")
            evidence.close()
    if args.final_hw:
        if not 3 <= args.settle <= 300:
            ap.error("Settle must be between 3 and 300 seconds")
        # Select the actual project JSON before preparing temporary HW fixtures.
        # The temp directory contains test images only, never BRBL key files.
        args.uds_key_selection_error=None
        if args.restore_uds_nvm or {"uds_nvm_persistence","ecc_fd10_ro"}.intersection(select_final_cases(args.case,{},[])):
            try:
                args.uds_key_json=select_key_json(BRBL_JSON_DIR,args.uds_key_json)
            except ValueError as exc:
                args.uds_key_selection_error=str(exc)
                print("UDS/NvMem BLOCKED:",exc,flush=True)
        build=ROOT/"C0_C/_debug/cen_hw/TTC2038"
        FINAL_RESULTS.mkdir(parents=True,exist_ok=True)
        prefix="Recovery-" if args.prepare_can_recovery else "HW-"
        report_path=FINAL_RESULTS/(prefix+datetime.now().strftime("%Y%m%d-%H%M%S-%f")+".json")
        with tempfile.TemporaryDirectory(prefix="BMS-Dataset-HW-") as tmp:
            folder=Path(tmp)/"fixtures"
            prepare(ROOT/"Dataset/Calibration.BMS_MultiC.xlsm",
                    build/"TTC2038.hex",build/"TTC2038.elf",folder,final_hw=True,dst=args.dst)
            manifest = load_manifest(folder)
            args.relay = BenchPower(args.relay_id) if args.relay_id else None
            return run_final_hw(folder,manifest,args,connect_can,report_path)
    m=load_manifest(folder)
    if m.get("final_hw"):
        ap.error("Ancien dossier final: utiliser --final-hw --program sans dossier")
    names=[n for n,c in m["cases"].items() if "checks" in c]
    if args.settle < 3 or args.settle > 300:
        ap.error("Settle must be between 3 and 300 seconds")
    resume_nominal = False
    if args.case == "pending":
        previous_state = folder/"run_state.json"
        if previous_state.exists():
            previous = json.loads(previous_state.read_text(encoding="utf-8"))
            try:
                resume_nominal = resume_requires_nominal(previous)
            except ValueError as exc:
                ap.error(str(exc))
        if not args.program:
            ap.error("--case pending requires --program")
        names = pending_cases(evaluate(folder), require_can=args.can_check)
        if not names:
            print("No remaining standard HW cases for this campaign.")
            return 0
    elif args.case and args.case != "all":
        if args.case not in names:
            ap.error("Unknown or excluded case")
        names=[args.case]
    if args.observe and (args.case in ("all", "pending") or len(names) != 1):
        ap.error("--observe requires one named runnable case")
    needed={a+"."+base_symbol(s) for n in set(names+["nominal_excel"]) for a,s,_ in m["cases"][n]["checks"] if s.startswith("m_")}
    import lauterbach.trace32.rcl as t32
    dbg=connect_trace32(t32,args)
    try:
        dbg.cmd("CORE.select 0.")
        dbg.cmd("CORE.select 1.")
        dbg.cmd("CORE.select 0.")
    except Exception as exc:
        print(f"Multicore session not ready: {exc}", flush=True)
        initialize_target(dbg, folder)
        time.sleep(args.settle)
    print("Resolving ELF symbols",flush=True)
    dbg.cmd("Data.LOAD.auto "+quote(folder/"TTC2038.elf")+" /NoCODE")
    aliases=resolve(dbg,folder/"TTC2038.elf",needed)
    alias_path=args.aliases or folder/"aliases.json"
    alias_path.write_text(json.dumps(aliases,indent=2)+"\n",encoding="utf-8")
    msw,_=p.read_hex(folder/"MSW.BMS_MultiC.hex")
    # Fail before any write if the loaded target/MSW or symbols are not correct.
    print("Checking target MSW",flush=True)
    confirm_msw(dbg,msw)
    print("Checking target variables",flush=True)
    for a,s in sorted({(a,s) for n in set(names+["nominal_excel"]) for a,s,_ in m["cases"][n]["checks"]}):
        try:
            read_value(dbg,a,s,aliases)
        except Exception as exc:
            raise RuntimeError(f"Cannot read {a}.{s}: {exc}") from exc
    can_evidence=None
    can_msw=None
    if args.can_check:
        import atexit
        can_msw=bytes(read_value(dbg,"App01",f"gDb_tRam_ReleaseInfo.au8Ecu_MSW_PN[{i}]",aliases) for i in range(16))
        can_evidence=connect_can()
        atexit.register(can_evidence.close)
        try:
            can_evidence.preflight(can_msw)
        finally:
            (folder/"can_preflight.json").write_text(json.dumps(can_evidence.frames,indent=2)+"\n",encoding="utf-8")
        print(f"CAN0 preflight PASS: CANalyzer CH{args.can_channel}, F181={can_msw.hex()}",flush=True)
    if args.observe:
        n=names[0]
        d=folder/n
        # Observe only the explicitly selected, previously programmed case.
        expected,_=p.read_hex(d/"DST.hex")
        for lo,hi in p.FDS:
            if read_bytes(dbg,lo,hi)!=bytes(expected[a] for a in range(lo,hi)):
                raise RuntimeError(f"Existing FDS differs from {n} at {lo:#x}; no writes")
        for f in ("trace32_checks.txt","FDS0.read.bin","FDS1.read.bin","MSW0.read.bin","MSW1.read.bin","can_evidence.json","match_errors_before_can.json","match_errors_after_can.json","attempt_error.json"):
            (d/f).unlink(missing_ok=True)
        write_json(folder/"last_selection.json", [n])
        (folder/"results.json").unlink(missing_ok=True)
        try:
            collect(dbg,d,m["cases"][n],m["token"],aliases,msw,args.settle)
            capture_error_state(dbg,d,m["cases"][n],m["token"],aliases,"before_can")
            can_ok=True
            if can_evidence:
                try:
                    can_ok=can_evidence.capture(d/"can_evidence.json",m["cases"][n],m["token"],can_msw,args.dm1_seconds)
                finally:
                    capture_error_state(dbg,d,m["cases"][n],m["token"],aliases,"after_can")
                if not can_ok:
                    write_json(d/"attempt_error.json", {"token":m["token"],"case":n,"error":"Independent CAN checks failed"})
        except BaseException as exc:
            write_json(d/"attempt_error.json", {"token":m["token"],"case":n,"error":str(exc)})
            raise
        verify(folder,require_can=[n] if can_evidence else [],selected=[n])
        observed=json.loads((folder/"results.json").read_text(encoding="utf-8"))[n]
        print(f"Observed {n}: {observed['status']} (no FLASH writes; CAN={observed.get('can','FAIL' if can_evidence else 'NOT_RUN')})",flush=True)
        return 0 if observed["status"]=="PASS" and can_ok else 1
    if not args.program:
        print("Preflight completed; no FLASH programming. Initialization may have reset the target.")
        return 0
    if resume_nominal:
        if not can_evidence:
            ap.error("Resume after aborted run requires --can-check")
        check_resume_nominal(dbg, folder, m, aliases, msw)
    print("Programming authorized by --program; isolated bench only.", flush=True)
    # Preserve unselected raw evidence for this exact manifest/criteria contract.
    (folder/"results.json").unlink(missing_ok=True)
    write_json(folder/"last_selection.json", [])
    # No automatic MSW update: preserve the bootloader and all non-FDS sectors.
    # The vendor script must already have configured flash and both cores.
    # Do not attempt another FLASH operation after a failed programming command.
    dirty=False
    flash_safe=True
    active=None
    attempted=[]
    run_state={"status":"RUNNING","selected":names,"restoration":"NOT_RUN"}
    state_file=folder/"run_state.json"
    def save_state():
        temp=state_file.with_suffix(".tmp")
        temp.write_text(json.dumps(run_state,indent=2)+"\n",encoding="utf-8")
        temp.replace(state_file)
    save_state()
    try:
        for n in names:
            d=folder/n
            active=n
            attempted.append(n)
            write_json(folder/"last_selection.json", attempted)
            for f in ("trace32_checks.txt","FDS0.read.bin","FDS1.read.bin","MSW0.read.bin","MSW1.read.bin","can_evidence.json","match_errors_before_can.json","match_errors_after_can.json","attempt_error.json"):
                (d/f).unlink(missing_ok=True)
            print("RUN",n,flush=True)
            dirty=True
            flash_safe=False
            program_pair(dbg,d)
            run_state["last_flash_verified"]=n
            save_state()
            aliases=restart_runtime(dbg,folder,needed,args.settle)
            actual = collect(dbg,d,m["cases"][n],m["token"],aliases,msw,args.settle)
            flash_safe=True
            # Verify MSW before allowing restoration after a functional mismatch.
            flash_safe=False
            confirm_msw(dbg,msw)
            flash_safe=True
            capture_error_state(dbg,d,m["cases"][n],m["token"],aliases,"before_can")
            if can_evidence:
                try:
                    can_ok=can_evidence.capture(d/"can_evidence.json",m["cases"][n],m["token"],can_msw,args.dm1_seconds)
                finally:
                    capture_error_state(dbg,d,m["cases"][n],m["token"],aliases,"after_can")
                if not can_ok:
                    raise RuntimeError("Independent CAN checks failed; inspect can_evidence.json and match_errors_*.json")
            if not checks_match(actual, m["cases"][n]["checks"]):
                raise RuntimeError("Runtime mismatch; stop campaign and inspect evidence")
            active=None
    except BaseException as exc:
        if active is not None:
            write_json(folder/active/"attempt_error.json", {"token":m["token"],"case":active,"error":str(exc)})
        run_state.update(status="ABORTED",error=str(exc))
        save_state()
        raise
    finally:
        if dirty and flash_safe:
            # Attempt restoration only through the same range-scoped procedure.
            # If debugger/flash state is uncertain, operator must recover manually.
            run_state["restoration"]="IN_PROGRESS"
            save_state()
            print("RESTORE nominal_excel",flush=True)
            if names==["nominal_excel"]:
                print("Nominal already programmed; no redundant FLASH write.",flush=True)
                for lo,hi in p.FDS:
                    expected,_=p.read_hex(folder/"nominal_excel"/"DST.hex")
                    if read_bytes(dbg,lo,hi)!=bytes(expected[a] for a in range(lo,hi)):
                        raise RuntimeError("Nominal FDS changed")
            else:
                program_pair(dbg,folder/"nominal_excel")
                aliases=restart_runtime(dbg,folder,needed,args.settle)
            confirm_msw(dbg,msw)
            nominal=m["cases"]["nominal_excel"]
            time.sleep(args.settle)
            restored=[read_value(dbg,a,s,aliases) for a,s,_ in nominal["checks"]]
            if not checks_match(restored, nominal["checks"]):
                raise RuntimeError("Nominal runtime not confirmed after restoration")
            run_state["restoration"]="PASS"
            save_state()
            print("Nominal FLASH and runtime readback verified.")
        elif dirty:
            run_state["restoration"]="BLOCKED"
            save_state()
            print(f"Automatic restoration inhibited; last verified FLASH case: {run_state.get('last_flash_verified','none')}. Inspect target before any further writes.",file=sys.stderr)
    run_state["status"]="COMPLETED"
    save_state()
    return verify(folder,require_can=names if can_evidence else [],selected=names)

if __name__=="__main__":
    try:
        sys.exit(main())
    except KeyboardInterrupt as exc:
        print(f"ARRET OPERATEUR : {exc or 'Ctrl+C'}. Preuves conservees. "
              "Si une operation materielle a commence, verifier le banc et restaurer le nominal avant de relancer.",
              file=sys.stderr)
        sys.exit(130)
    except Exception as exc:
        traceback.print_exc()
        print(f"STOP: {exc}. If programming started, inspect TRACE32 and restore nominal on isolated bench.",file=sys.stderr)
        sys.exit(1)
