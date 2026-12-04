#!/usr/bin/env python3
"""Read-only TTC2038 UDS transport diagnostics on an isolated bench.

Reuse CanEvidence's Vector connection, ISO-TP parser and DM1 decoder.
No TRACE32, FLASH, reset, session change or security access is performed.
Each scheduled request is sent once; a timeout remains a failed sample.
The report is diagnostic evidence, not a dataset campaign verdict.
"""
import argparse
from collections import Counter
from datetime import datetime, timezone
import json
from pathlib import Path
import sys
import time
import statistics

from CanEvidence import open_can, TX_ID, RX_ID, SOURCE, UDS_INTER_REQUEST_SECONDS, DATASET_SPNS

NATIVE_SPNS = {54: "DMx protocol error", 55: "UDS protocol error",
               1029: "CAN0 bus off", 1030: "CAN0 warning",
               1031: "CAN0 TX0 overflow", 1037: "CAN0 RX0 overflow"}
ORDERS = {"sequence": (0xF180, 0xF181, 0xF182),
          "f181": (0xF181,), "reverse": (0xF182, 0xF181, 0xF180)}
ROOT = Path(__file__).resolve().parent


def transport_phase(frames, tx=TX_ID, rx=RX_ID):
    """Describe the observed ISO-TP exchange, not an internal ECU state.

    TX entries confirm a successful host send call, not an independent
    on-wire transmission acknowledgement. Ignore traffic from other ECUs.
    """
    sent = [f for f in frames if f["direction"] == "TX" and f["id"] == f"{tx:08X}"]
    received = [f for f in frames if f["direction"] == "RX" and f["id"] == f"{rx:08X}"
                and f.get("extended") and not f.get("error") and not f.get("remote")]
    kinds = [bytes.fromhex(f["data"])[0] >> 4 for f in received if f["data"]]
    fc = sum(f["data"].startswith("30") for f in sent)
    if not sent:
        phase = "NO_TX_RECORDED"
    elif not received:
        phase = "NO_RESPONSE_OBSERVED"
    elif 1 in kinds:
        phase = "MULTIFRAME_CF_OBSERVED" if 2 in kinds else (
            "FIRST_FRAME_AFTER_FC_NO_CF" if fc else "FIRST_FRAME_NO_FC")
    elif 0 in kinds:
        phase = "SINGLE_FRAME_OBSERVED"
    else:
        phase = "UNEXPECTED_PCI"
    return dict(phase=phase, flow_controls=fc, response_frames=received,
                request_frames=sent)


def response_status(did, payload):
    """Check response shape; F182 CNC is valid when dataset is inhibited.

    Positive identifiers F180/F181/F182 carry 16 data bytes in this ECU.
    This diagnostic does not establish a reference PN or dataset identity.
    """
    if len(payload) == 19 and payload[:3] == bytes([0x62, did >> 8, did & 255]):
        return "POSITIVE"
    if did == 0xF182 and payload == bytes.fromhex("7f2222"):
        return "EXPECTED_CNC"
    return "UNEXPECTED_RESPONSE"


def summarize(samples):
    """Count every attempt, including failed and negative responses."""
    totals = {}
    for sample in samples:
        key = sample["did"]
        row = totals.setdefault(key, Counter())
        row[sample["status"]] += 1
    out = {}
    for did, counts in totals.items():
        total = sum(counts.values())
        ok = counts["POSITIVE"] + counts["EXPECTED_CNC"]
        out[did] = dict(attempts=total, successful=ok, failed=total-ok,
                        failure_percent=round(100*(total-ok)/total, 2),
                        statuses=dict(counts))
    return out


def diagnose(can, count, order, output, label="unspecified"):
    """Save incremental JSON evidence for each scheduled transaction.

    A read timeout is recorded and the next planned sample is attempted.
    Other transport exceptions stop the run; physical CAN errors also stop
    it. Capture a passive DM1 window after every sequence for native DTCs.
    Retain raw frames for failed samples and relevant UDS frames for all.
    """
    report = dict(version=1, classification="READ_ONLY_UDS_DIAGNOSTIC",
                  started_utc=datetime.now(timezone.utc).isoformat(),
                  label=label, sequence=[f"{d:04X}" for d in order],
                  requested_sequences=count, inter_request_seconds=UDS_INTER_REQUEST_SECONDS,
                  timeout_seconds=can.timeout, samples=[], dm1_windows=[],
                  native_dtc_definitions=NATIVE_SPNS, state="RUNNING")
    output.parent.mkdir(parents=True, exist_ok=True)
    # Reserve the unique path rather than silently overwrite prior evidence.
    with output.open("x", encoding="utf-8") as stream:
        json.dump(report, stream, indent=2)

    def save():
        report["summary"] = summarize(report["samples"])
        all_dtc = {(n, f) for window in report["dm1_windows"] for n, f in window["dtcs"]}
        report["all_dm1_dtcs"] = sorted(all_dtc)
        report["native_dtcs"] = [
            dict(spn=n, fmi=f, name=NATIVE_SPNS[n]) for n, f in sorted(all_dtc)
            if n in NATIVE_SPNS]
        temp = output.with_suffix(output.suffix + ".tmp")
        temp.write_text(json.dumps(report, indent=2)+"\n", encoding="utf-8")
        temp.replace(output)

    try:
        can.check_bus()
        for sequence in range(1, count+1):
            # Keep parser state within this sequence; no reset of the ECU.
            can.start_window()
            for did in order:
                start = len(can.frames)
                before = time.monotonic()
                payload = None
                error = None
                fatal = False
                try:
                    payload = can.read_did(did)
                    status = response_status(did, payload)
                except TimeoutError as exc:
                    status, error = "TIMEOUT", str(exc)
                except Exception as exc:
                    status, error, fatal = "TRANSPORT_ERROR", str(exc), True
                frames = can.frames[start:]
                detail = transport_phase(frames, can.tx, can.rx)
                sample = dict(sequence=sequence, did=f"{did:04X}", status=status,
                              elapsed_ms=round((time.monotonic()-before)*1000, 3),
                              payload=payload.hex() if payload is not None else None,
                              error=error, **detail)
                if status not in ("POSITIVE", "EXPECTED_CNC"):
                    sample["raw_frames"] = frames
                report["samples"].append(sample)
                print(f"{sequence}/{count} {did:04X}: {status} {detail['phase']}", flush=True)
                save()
                if fatal or can.closed or any(f.get("error") for f in frames):
                    raise RuntimeError("Transport/CAN error; stopping diagnostic")
            can.pump(1.1)
            report["dm1_windows"].append(dict(
                sequence=sequence, snapshots=len(can.dm1),
                dtcs=sorted({(n, f) for snap in can.dm1 for n, f in snap}),
                error_frames=sum(bool(f.get("error")) for f in can.frames)))
            save()
            if any(f.get("error") for f in can.frames):
                raise RuntimeError("CAN error during observation; stopping diagnostic")
        report["state"] = "COMPLETED"
    except BaseException as exc:
        report["state"] = "ABORTED"
        report["error"] = str(exc)
        raise
    finally:
        save()
        print("UDS summary:", json.dumps(report["summary"]), flush=True)
        print("Native DTCs observed:", report["native_dtcs"], flush=True)
        print("Report:", output, flush=True)
    return report


LOAD_DELAYS_MS = (200, 100, 50, 20, 10, 0)


def timing_summary(values):
    """Report observed host timings; not an on-wire measurement."""
    values = sorted(x for x in values if x is not None)
    if not values:
        return None
    return dict(count=len(values), minimum_ms=round(values[0],3),
                median_ms=round(statistics.median(values),3),
                p95_ms=round(values[(95*len(values)+99)//100-1],3),
                maximum_ms=round(values[-1],3))


def progress_line(delay, stage_index, stage_count, done, total, counts, elapsed):
    """One bounded status line; no sleeps, CAN calls or file writes."""
    rate=done/elapsed if elapsed>0 else 0
    eta=(total-done)/rate if rate>0 else None
    remaining=f"{eta:.0f} s" if eta is not None else "unknown"
    positives=counts["POSITIVE"]
    timeouts=counts["TIMEOUT"]
    return (f"UDS [{stage_index}/{stage_count}] {delay} ms: {done}/{total} "
            f"({100*done/total:.1f}%) | OK={positives} | TIMEOUT={timeouts} "
            f"| OTHER={done-positives-timeouts} | {rate:.1f} req/s "
            f"| stage ETA={remaining}")


def load_sweep(can, count, order, output, label="unspecified", delays=LOAD_DELAYS_MS,
               progress_every=100):
    """Sequential UDS transactions, no deliberate DM1 pause within a stage.

    Reuse the production diagnostic parser and receive loop. Do not drain
    pending frames or reset BAM state between requests. Suppress per-request
    console I/O; checkpoint only at stage boundaries or on handled exceptions.
    A hard PC shutdown can lose the current stage, not completed stages.
    """
    delays=tuple(delays)
    if not delays or any(type(ms) is not int or not 0<=ms<=10000 for ms in delays):
        raise ValueError("Invalid load stage delay")
    if count<1 or not order:
        raise ValueError("Empty load stage")
    if type(progress_every) is not int or progress_every<0:
        raise ValueError("Invalid progress interval")
    report=dict(version=1, classification="READ_ONLY_UDS_LOAD_SWEEP",
                label=label, started_utc=datetime.now(timezone.utc).isoformat(),
                requested_sequences_per_stage=count, sequence=[f"{d:04X}" for d in order],
                delays_ms=list(delays), timeout_seconds=can.timeout,
                native_dtc_definitions=NATIVE_SPNS, state="RUNNING", stages=[],
                progress_every=progress_every,
                vector_mode=getattr(can,"vector_mode","unspecified")
                if isinstance(getattr(can,"vector_mode",None),str) else "unspecified")
    output.parent.mkdir(parents=True,exist_ok=True)
    with output.open("x",encoding="utf-8") as stream:
        json.dump(report,stream,indent=2)

    def save():
        temp=output.with_suffix(output.suffix+".tmp")
        temp.write_text(json.dumps(report,indent=2)+"\n",encoding="utf-8")
        temp.replace(output)

    def finish(stage, started, error_frames):
        samples=stage["samples"]
        dtcs=sorted({(n,f) for snap in can.dm1 for n,f in snap})
        monitored=[dict(spn=n,fmi=f,name=NATIVE_SPNS.get(n,"Dataset DTC"))
                   for n,f in dtcs if n in NATIVE_SPNS or n in DATASET_SPNS]
        duration=time.monotonic()-started
        stage.update(attempts=len(samples), positive=sum(s["status"]=="POSITIVE" for s in samples),
                     summary=summarize(samples), dm1_snapshots=len(can.dm1),
                     all_dm1_dtcs=dtcs, monitored_dtcs=monitored, error_frames=error_frames,
                     elapsed_seconds=round(duration,3),
                     requests_per_second=round(len(samples)/duration,3) if duration>0 else None,
                     host_gap=timing_summary([s["host_gap_ms"] for s in samples[1:]]),
                     transaction=timing_summary([s["transaction_ms"] for s in samples]))
        if (len(samples)!=count*len(order) or stage["positive"]!=len(samples)
                or error_frames or monitored):
            stage["status"]="FAIL"
        elif not can.dm1:
            stage["status"]="REVIEW"
        else:
            stage["status"]="PASS"

    old_gap,old_verbose=can.uds_inter_request_seconds,can.uds_verbose
    references={}
    try:
        can.check_bus()
        can.uds_verbose=False
        for stage_index,delay in enumerate(delays,1):
            can.uds_inter_request_seconds=delay/1000
            # Keep ISO-TP/BAM receive state; only reset report accumulators.
            can.frames=[]
            can.dm1=[]
            stage=dict(delay_ms=delay,status="RUNNING",samples=[])
            report["stages"].append(stage)
            save()
            print(f"Load stage {delay} ms: {count*len(order)} scheduled requests",flush=True)
            started=time.monotonic()
            last_progress=started
            progress_counts=Counter()
            total=count*len(order)
            error_frames=0
            try:
                for sequence in range(1,count+1):
                    for did in order:
                        can.frames=[]
                        can.last_uds_timing=None
                        payload=None
                        error=None
                        fatal=False
                        try:
                            payload=can.read_did(did)
                            status=response_status(did,payload)
                            if status=="POSITIVE":
                                reference=references.setdefault(did,payload)
                                if payload!=reference:
                                    status="CHANGED_RESPONSE"
                        except TimeoutError as exc:
                            status,error="TIMEOUT",str(exc)
                        except Exception as exc:
                            status,error,fatal="TRANSPORT_ERROR",str(exc),True
                        frames=can.frames
                        timing=can.last_uds_timing or {}
                        sample=dict(sequence=sequence,did=f"{did:04X}",status=status,
                                    payload=payload.hex() if payload is not None else None,error=error,
                                    host_gap_ms=timing.get("host_gap_ms"),
                                    transaction_ms=timing.get("transaction_ms"),
                                    **transport_phase(frames,can.tx,can.rx))
                        if status!="POSITIVE":
                            sample["raw_frames"]=frames
                        stage["samples"].append(sample)
                        progress_counts[status]+=1
                        done=len(stage["samples"])
                        if progress_every:
                            now=time.monotonic()
                            if done%progress_every==0 or done==total or now-last_progress>=10:
                                print(progress_line(delay,stage_index,len(delays),done,total,
                                                    progress_counts,now-started),flush=True)
                                last_progress=now
                        errors=sum(bool(f.get("error")) for f in frames)
                        error_frames+=errors
                        if fatal or can.closed or errors:
                            raise RuntimeError("Transport/CAN error; stopping load sweep")
            finally:
                finish(stage,started,error_frames)
                save()
                print(f"Stage {delay} ms: {stage['status']} "
                      f"{stage['positive']}/{stage['attempts']} positive; "
                      f"{stage['requests_per_second']} req/s; "
                      f"DM1 snapshots={stage['dm1_snapshots']}; "
                      f"monitored DTCs={stage['monitored_dtcs']}",flush=True)
        report["state"]="COMPLETED"
    except BaseException as exc:
        report["state"]="ABORTED"
        report["error"]=str(exc)
        raise
    finally:
        can.uds_inter_request_seconds=old_gap
        can.uds_verbose=old_verbose
        save()
        print("Load sweep report:",output,flush=True)
    return report


def main():
    """Parse bench parameters and close the Vector port on every exit."""
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--count", type=int, default=100, help="Number of scheduled sequences (per stage in load sweep)")
    ap.add_argument("--load-sweep", action="store_true",
                    help="Run 200/100/50/20/10/0 ms stages, without DM1 pauses")
    ap.add_argument("--mode", choices=ORDERS, default="sequence")
    ap.add_argument("--can-global-index", type=int, default=2)
    ap.add_argument("--can-shared",action="store_true",
                    help="Share the already active Vector channel; do not request init access")
    ap.add_argument("--progress-every",type=int,default=100,
                    help="Load sweep progress every N requests or 10 s; 0 disables")
    ap.add_argument("--vector-dll-dir", type=Path)
    ap.add_argument("--label", default="unspecified", help="Describe bench traffic, e.g. loaded/quiet")
    ap.add_argument("--output", type=Path)
    args = ap.parse_args()
    if not 1 <= args.count <= 1000 or args.can_global_index < 0 or args.progress_every<0:
        ap.error("count must be 1..1000; CAN index and progress interval must be nonnegative")
    stamp = datetime.now(timezone.utc).strftime("%Y%m%d-%H%M%S-%f")
    prefix="UDS-LOAD" if args.load_sweep else "UDS"
    output = args.output or ROOT/"Generated"/"Diagnostics"/f"{prefix}-{stamp}.json"
    can = open_can(3, TX_ID, RX_ID, SOURCE, args.vector_dll_dir,
                   global_index=args.can_global_index, bitrate=500000,shared=args.can_shared)
    try:
        if args.load_sweep:
            report=load_sweep(can,args.count,ORDERS[args.mode],output,args.label,
                              progress_every=args.progress_every)
            return int(any(stage["status"]!="PASS" for stage in report["stages"]))
        report = diagnose(can, args.count, ORDERS[args.mode], output, args.label)
        return int(any(row["failed"] for row in report["summary"].values()))
    finally:
        can.close()


if __name__ == "__main__":
    try:
        sys.exit(main())
    except KeyboardInterrupt:
        sys.exit(130)
    except Exception as exc:
        print("STOP:", exc, file=sys.stderr)
        sys.exit(1)
