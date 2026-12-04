#!/usr/bin/env python3
"""Archive a completed bench campaign locally; never program or modify the ECU."""
import argparse
from collections import Counter
from datetime import datetime, timezone
import hashlib
import json
from pathlib import Path
import sys
import zipfile
from VerifyDatasetResults import evaluate, excluded_status


def read_json(path):
    return json.loads(path.read_text(encoding="utf-8"))


def sha_stream(stream, destination=None):
    digest = hashlib.sha256()
    for chunk in iter(lambda: stream.read(1024 * 1024), b""):
        digest.update(chunk)
        if destination is not None:
            destination.write(chunk)
    return digest.hexdigest()


def sha(path):
    with path.open("rb") as stream:
        return sha_stream(stream)


def require(condition, message):
    if not condition:
        raise ValueError(message)


def validate(folder, expected_pass, expected_blocked):
    manifest = read_json(folder / "manifest.json")
    results = evaluate(folder)
    require(results == read_json(folder / "results.json"), "Refresh cumulative report before archiving")
    state = read_json(folder / "run_state.json")
    require(manifest.get("manifest_version") == 2 and manifest.get("classification") == "BENCH_ONLY" and manifest.get("token"),
            "Missing BENCH_ONLY campaign identity")
    cases = manifest["cases"]
    require(set(results) == set(cases), "Results and manifest case sets differ")
    counts = Counter(item["status"] for item in results.values())
    expected = Counter(excluded_status(name) if "blocked" in case else "PASS" for name, case in cases.items())
    if expected_pass is not None:
        require(expected_pass == expected["PASS"], "Unexpected runnable case count")
    if expected_blocked is not None:
        require(expected_blocked == sum(expected[s] for s in ("BLOCKED", "PC_ONLY", "HW_COMPLEMENTARY")), "Unexpected blocked case count")
    require(counts == expected,
            "Unexpected results: " + str(dict(counts)))
    require(state.get("status") == "COMPLETED" and state.get("restoration") == "PASS",
            "Campaign not completed/restored")
    runnable = {name for name, case in cases.items() if "blocked" not in case}
    selected = state["selected"]
    require(isinstance(selected, list) and bool(selected) and set(selected) <= runnable,
            "Missing completed runnable selection")
    require(set(manifest["files"]) == {"MSW.BMS_MultiC.hex", "TTC2038.elf",
                                      "Calibration.xlsm", "C0.dbmx", "Excel-DST.hex"},
            "Missing reference file hash")
    for name, expected in manifest["files"].items():
        require(sha(folder / name) == expected, "Changed reference: " + name)
    for name, case in cases.items():
        require(Path(name).name == name and name not in (".", ".."),
                "Invalid case name")
        result = results[name]
        if "blocked" in case:
            require(result["status"] == excluded_status(name), "Blocked status mismatch: " + name)
            continue
        require(result["status"] == "PASS" and result.get("can") == "PASS",
                "Missing PASS/CAN PASS: " + name)
        d = folder / name
        require(sha(d / "DST.hex") == case["dst_sha256"], "Changed DST: " + name)
        require(len(case["sector_sha256"]) == 2, "Missing sector hashes: " + name)
        for i, digest in enumerate(case["sector_sha256"]):
            require(sha(d / f"FDS{i}.hex") == digest, "Changed sector: " + name)
        for filename in ("trace32_checks.txt", "FDS0.read.bin", "FDS1.read.bin",
                         "MSW0.read.bin", "MSW1.read.bin", "can_evidence.json",
                         "match_errors_before_can.json", "match_errors_after_can.json"):
            file = d / filename
            require(file.is_file() and file.stat().st_size > 0,
                    "Missing evidence: " + str(file))
        evidence = read_json(d / "can_evidence.json")
        require(evidence.get("version") == 2 and evidence.get("token") == manifest["token"]
                and evidence.get("case") == name and evidence.get("status") == "PASS"
                and evidence.get("errors") == [] and evidence.get("dm1"),
                "Wrong/incomplete CAN evidence: " + name)
        lines = (d / "trace32_checks.txt").read_text(encoding="ascii").splitlines()
        require("token=" + manifest["token"] in lines and "case=" + name in lines
                and "complete=1" in lines, "Wrong/incomplete RAM evidence: " + name)
    return manifest, counts


def archive(folder, output, expected_pass=None, expected_blocked=None):
    folder, output = folder.resolve(), output.resolve()
    require(folder.is_dir(), "Campaign folder missing")
    require(folder not in output.parents and output != folder,
            "Archive must be outside the campaign directory")
    checksum = output.with_suffix(output.suffix + ".sha256")
    require(not output.exists() and not checksum.exists(),
            "Archive or checksum already exists; choose a fresh name")
    manifest, counts = validate(folder, expected_pass, expected_blocked)
    paths = sorted(folder.rglob("*"))
    require(not any(p.is_symlink() for p in paths), "Symlink in campaign")
    files = [p for p in paths if p.is_file()]
    require(not (folder / "ARCHIVE_SHA256.json").exists(), "Reserved inventory filename")
    stamps = {p: (p.stat().st_size, p.stat().st_mtime_ns) for p in files}
    output.parent.mkdir(parents=True, exist_ok=True)
    created = False
    checksum_created = False
    inventory = {}
    try:
        # Exclusive creation; never overwrite a previous evidence archive.
        with output.open("xb") as target:
            created = True
            with zipfile.ZipFile(target, "w", compression=zipfile.ZIP_DEFLATED,
                                 compresslevel=6, allowZip64=True) as z:
                for p in files:
                    name = folder.name + "/" + p.relative_to(folder).as_posix()
                    with p.open("rb") as source, z.open(name, "w", force_zip64=True) as dest:
                        inventory[name] = sha_stream(source, dest)
                meta = {"classification": "BENCH_ONLY",
                        "archive_utc": datetime.now(timezone.utc).isoformat(),
                        "campaign_token": manifest["token"], "counts": dict(counts),
                        "restoration": "PASS", "sha256": inventory}
                z.writestr(folder.name + "/ARCHIVE_SHA256.json",
                           json.dumps(meta, indent=2, sort_keys=True) + "\n")
        require(sorted(folder.rglob("*")) == paths and
                all((p.stat().st_size, p.stat().st_mtime_ns) == stamps[p] for p in files),
                "Campaign changed during archiving; stop the runner")
        with zipfile.ZipFile(output, "r") as z:
            require(set(z.namelist()) == set(inventory) | {folder.name + "/ARCHIVE_SHA256.json"},
                    "Archive file list mismatch")
            for name, expected in inventory.items():
                with z.open(name) as stream:
                    require(sha_stream(stream) == expected, "Archive SHA256 mismatch: " + name)
        digest = sha(output)
        with checksum.open("x", encoding="ascii") as target:
            checksum_created = True
            target.write(digest + "  " + output.name + "\n")
    except BaseException:
        if checksum_created:
            checksum.unlink(missing_ok=True)
        if created:
            output.unlink(missing_ok=True)
        raise
    print("Archive:", output)
    print("Files:", len(inventory), "SHA256:", digest)
    print("Counts:", dict(counts), "restoration: PASS")
    print("BENCH_ONLY; no ECU operation performed.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("folder", type=Path)
    parser.add_argument("--output", type=Path)
    parser.add_argument("--expected-pass", type=int)
    parser.add_argument("--expected-blocked", type=int)
    args = parser.parse_args()
    output = args.output or Path(__file__).resolve().parent / "Generated" / "Archives" / (args.folder.name + ".zip")
    try:
        archive(args.folder, output, args.expected_pass, args.expected_blocked)
    except (OSError, ValueError, KeyError, zipfile.BadZipFile) as exc:
        parser.exit(1, f"ERROR: {exc}\n")


if __name__ == "__main__":
    main()
