#!/usr/bin/env python3
"""Verify target evidence without treating absent or blocked scenarios as passed."""
import argparse
import hashlib
import json
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[2]
import BenchImage as p
from DatasetCases import value_matches, criteria_sha256
from CanEvidence import business_can_observed

def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()

def verify_can(path, name, case, token):
    """Check current CAN evidence; missing/obsolete/failed evidence cannot pass."""
    ev=json.loads(path.read_text(encoding="utf-8"))
    if ev.get("version")!=2 or ev.get("case")!=name or ev.get("token")!=token:
        raise ValueError("Obsolete or wrong CAN evidence; repeat CAN observation")
    if ev.get("status")!="PASS" or ev.get("errors")!=[]:
        raise ValueError("CAN FAIL: "+str(ev.get("errors")))
    expected=ev["expected_uds"]
    actual=ev["actual_uds"]
    if set(expected)!={"F180","F181","F182"} or actual!=expected:
        raise ValueError("CAN UDS incomplete or mismatched")
    for did in ("F180","F181"):
        payload=bytes.fromhex(actual[did])
        if len(payload)!=19 or payload[:3]!=bytes.fromhex("62"+did):
            raise ValueError(f"Invalid {did} evidence")
    if actual["F182"] != case["expected_f182"]:
        raise ValueError("F182 differs from manifest")
    target = set(map(tuple, case["expected_dm1"]))
    if set(map(tuple,ev["expected_dm1"]))!=target or not ev["dm1"]:
        raise ValueError("Missing or inconsistent DM1 evidence")
    if any({(n,f) for n,f in snap if 9000<=n<=9018}!=target for snap in ev["dm1"]):
        raise ValueError("DM1 mismatch against manifest")
    if business_can_observed(ev["frames"]) != case["expected_f182"].startswith("62"):
        raise ValueError("CAN0 Message_02 evidence disagrees with the dataset gate")
    if any(frame.get("error") for frame in ev["frames"]):
        raise ValueError("CAN error frames in evidence")

PC_ONLY = {"brbl_invalid", "brbl_uds_not_ready", "App01_short", "App02_short",
           "sync_request_error", "run_sync_request_error"}
HW_COMPLEMENTARY = {"msw_only_preservation", "dst_only_preservation",
                    "warm_restart", "interrupted_flash"}


def excluded_status(name):
    if name in PC_ONLY:
        return "PC_ONLY"
    if name in HW_COMPLEMENTARY:
        return "HW_COMPLEMENTARY"
    return "BLOCKED"


def counts(results):
    return {s: sum(r["status"] == s for r in results.values())
            for s in ("PASS", "FAIL", "PENDING", "PC_ONLY", "HW_COMPLEMENTARY", "BLOCKED")}


def write_json(path, value):
    temp = path.with_suffix(path.suffix + ".tmp")
    temp.write_text(json.dumps(value, indent=2) + "\n", encoding="utf-8")
    temp.replace(path)


def ensure_campaign_contract(folder, manifest):
    """Bind retained evidence to frozen inputs and executable criteria."""
    current = criteria_sha256()
    if manifest.get("criteria_sha256", current) != current:
        raise ValueError("Test criteria changed; prepare a fresh campaign directory")
    path = folder / "evidence_contract.json"
    contract = {"token": manifest["token"], "manifest_sha256": sha(folder / "manifest.json"),
                "criteria_sha256": current}
    if path.exists():
        if json.loads(path.read_text(encoding="utf-8")) != contract:
            raise ValueError("Campaign evidence contract changed; prepare a fresh campaign directory")
    else:
        if "criteria_sha256" not in manifest:
            print("Legacy manifest: retaining only raw evidence revalidated against frozen checks.")
        write_json(path, contract)
    return contract


def pending_cases(results, require_can=False):
    return [name for name, result in results.items()
            if result["status"] in ("PENDING", "FAIL")
            or (result["status"] == "PASS" and require_can and result.get("can") != "PASS")]


def verified_selection(state, results):
    """Report success for the selected cases after confirmed nominal restoration."""
    selected = state.get("selected")
    return (state.get("status") == "COMPLETED" and state.get("restoration") == "PASS"
            and isinstance(selected, list) and bool(selected)
            and all(results.get(name, {}).get("status") == "PASS" for name in selected))


def evaluate(folder, require_can=()):
    manifest = json.loads((folder/"manifest.json").read_text(encoding="utf-8"))
    if manifest.get("manifest_version") != 2 or manifest.get("classification") != "BENCH_ONLY" or not manifest.get("cases") or not manifest.get("token"):
        raise ValueError("Invalid or obsolete bench manifest")
    for name, expected in manifest["files"].items():
        if sha(folder/name) != expected:
            raise ValueError(f"Changed reference file: {name}")
    ensure_campaign_contract(folder, manifest)
    msw, _ = p.read_hex(folder/"MSW.BMS_MultiC.hex")
    results = {}
    for name, case in manifest["cases"].items():
        if "blocked" in case:
            results[name] = {"status": excluded_status(name), "detail": case["blocked"]}
            continue
        d = folder/name
        try:
            if sha(d/"DST.hex") != case["dst_sha256"]:
                raise ValueError("Changed test image")
            dst, entry = p.read_hex(d/"DST.hex")
            if entry is not None:
                raise ValueError("Unexpected execution start record")
            failure = d/"attempt_error.json"
            if failure.exists():
                ev = json.loads(failure.read_text(encoding="utf-8"))
                if ev.get("token") != manifest["token"] or ev.get("case") != name:
                    raise ValueError("Wrong attempt evidence")
                raise ValueError("Attempt failed: " + str(ev.get("error")))
            if not (d/"trace32_checks.txt").exists():
                results[name] = {"status": "PENDING"}
                continue
            fields = {}
            for line in (d/"trace32_checks.txt").read_text(encoding="ascii").splitlines():
                key, sep, value = line.strip().partition("=")
                if not sep or key in fields:
                    raise ValueError("Malformed/duplicate evidence")
                fields[key] = value.strip()
            if (fields.pop("case", None) != name or fields.pop("complete", None) != "1"
                    or fields.pop("token", None) != manifest["token"]):
                raise ValueError("Incomplete or wrong case evidence")
            if len(fields) != len(case["checks"]):
                raise ValueError("Incomplete symbol checks")
            for i, (app, symbol, expected) in enumerate(case["checks"]):
                actual = float(fields[str(i)]) if isinstance(expected, float) else int(fields[str(i)], 10)
                if not value_matches(actual, expected):
                    raise ValueError(f"{app} {symbol}: actual={actual}, expected={expected}")
            for i, (lo, hi) in enumerate(p.FDS):
                actual = (d/f"FDS{i}.read.bin").read_bytes()
                if actual != bytes(dst[a] for a in range(lo, hi)):
                    raise ValueError(f"FDS{i} readback mismatch")
            for i, (lo, hi) in enumerate(p.MSW):
                actual = (d/f"MSW{i}.read.bin").read_bytes()
                if len(actual) != hi-lo:
                    raise ValueError(f"MSW{i} incomplete readback")
                if any(actual[a-lo] != v for a,v in msw.items() if lo <= a < hi):
                    raise ValueError(f"MSW{i} addressed bytes differ from reference")
            can_path=d/"can_evidence.json"
            if can_path.exists() or name in require_can:
                verify_can(can_path,name,case,manifest["token"])
                results[name]={"status":"PASS","detail":"FLASH/RAM and CAN UDS/DM1","can":"PASS"}
            else:
                results[name] = {"status": "PASS", "detail": "Content and observed runtime state only","can":"NOT_RUN"}
        except (OSError, ValueError, KeyError) as exc:
            results[name] = {"status": "FAIL", "detail": str(exc)}
    return results


def verify(folder, require_can=(), selected=None):
    results = evaluate(folder, require_can)
    write_json(folder/"results.json", results)
    state_path = folder/"run_state.json"
    state = json.loads(state_path.read_text(encoding="utf-8")) if state_path.exists() else {}
    selection_path = folder/"last_selection.json"
    if selected is not None:
        write_json(selection_path, list(selected))
    elif selection_path.exists():
        selected = json.loads(selection_path.read_text(encoding="utf-8"))
    else:
        selected = state.get("selected", [])
    print("LAST SELECTION:", counts({n: results[n] for n in selected if n in results}))
    print("CUMULATIVE RESULTS:")
    for name, result in results.items():
        print(result["status"], name, result.get("detail", ""))
    totals = counts(results)
    print("HW STANDARD:", {s: totals[s] for s in ("PASS", "FAIL", "PENDING")})
    print("HW STANDARD CAN PASS:", sum(r.get("can") == "PASS" for r in results.values()))
    print("OUTSIDE STANDARD HW:", {s: totals[s] for s in ("PC_ONLY", "HW_COMPLEMENTARY", "BLOCKED")})
    print("Campaign state:",state.get("status","NOT_RUN"),"restoration:",state.get("restoration","NOT_RUN"))
    return 0 if verified_selection(state, results) else 1

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("folder", type=Path)
    parser.add_argument("--require-can",nargs="+",default=[],help="Require CAN evidence for named cases")
    args = parser.parse_args()
    try:
        sys.exit(verify(args.folder,args.require_can))
    except (ValueError, OSError, KeyError) as exc:
        parser.exit(1, f"ERROR: {exc}\n")
