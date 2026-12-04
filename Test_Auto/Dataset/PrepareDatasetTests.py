#!/usr/bin/env python3
"""Prepare isolated TTC2038 bench images and read-only TRACE32 evidence scripts."""
import argparse
import hashlib
import json
from zipfile import BadZipFile
from decimal import InvalidOperation
from pathlib import Path
import shutil
import sys
import tempfile
import secrets

ROOT = Path(__file__).resolve().parents[2]
import BenchImage as p
from DatasetCases import read_layout, read_nominal, scenarios, sectors, expected_checks, verify_workbook, criteria_sha256

BLOCKED = {
    "brbl_invalid": "PC BRBL validation injection only",
    "brbl_uds_not_ready": "PC BRBL/UDS setup injection only",
    "App01_missing": "Physical erased-sector/ECC recovery not qualified",
    "App02_missing": "Physical erased-sector/ECC recovery not qualified",
    "App01_short": "File truncation is not a physical PFlash read error",
    "App02_short": "File truncation is not a physical PFlash read error",
    "run_sync_request_error": "PC injection after authorization; use the native sync-loss bench case",
    "sync_request_error": "PC-only injection; target fault injection not qualified",
}
EXTRA = {
    "msw_only_preservation": "Requires independent MSW update and before/after full FDS evidence",
    "dst_only_preservation": "Requires before/after MSW evidence; addressed MSW bytes checked per case",
    "independent_core_reset": "Requires qualified reset and cross-core supervision",
    "interrupted_flash": "Requires qualified recovery and fault-injection method",
    "uds_f182_and_dm1": "Requires independent UDS/CAN acquisition",
    "rejected_import_no_write": "Requires pre-import RAM snapshot at each core",
    "stale_sync_and_counter_wrap": "Requires qualified synchronization fault injection",
    "warm_restart": "Requires separate reset and repeated evidence",
    "active_dtc": "Requested bits checked; active MATCH DTC and CAN DM1 require independent evidence",
    "cyclic_business_execution": "Requires target execution trace rather than only ready flag",
}

def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()

def quote(path):
    # PRACTICE macro expansion is unsafe for arbitrary path metacharacters.
    value = Path(path).resolve().as_posix()
    if any(c in value for c in '"&%\r\n'):
        raise ValueError("Unsupported PRACTICE path character")
    return '"' + value + '"'

NATIVE_EMPTY_FDS = ROOT / "C0_C/env/cenTtc2xxx/Hw/_fds_empty_hex/ttc2038_emptyfds.hex"
PROGRAMMED_EMPTY_CASES = {
    "blank_FDS0": "App01_blank",
    "blank_FDS1": "App02_blank",
    "blank_FDS0_FDS1": "both_blank_blank",
}


def native_empty_fds(path):
    """Read the vendor's complete zero-programmed FDS image, never an erase."""
    data, entry = p.read_hex(path)
    p.require_ranges(data, p.FDS, "native empty FDS")
    if entry is not None or len(data) != sum(hi-lo for lo,hi in p.FDS):
        raise ValueError("Native empty FDS must contain both complete sectors")
    blocks = tuple(bytes(data[a] for a in range(lo,hi)) for lo,hi in p.FDS)
    if any(any(block) for block in blocks):
        raise ValueError("Native empty FDS must contain only programmed zero bytes")
    return blocks


def apply_native_empty(case, blocks, reference):
    """Substitute only logical blank sectors and record their exact origin."""
    indices = [i for i, block in enumerate(case["blocks"]) if block is not None and block == bytes(len(block))]
    if not indices:
        return None
    case["blocks"] = list(case["blocks"])
    for i in indices:
        case["blocks"][i] = blocks[i][:len(case["blocks"][i])]
    return dict(reference, zero_programmed_sectors=indices)


def write_fixture(path, blocks):
    """Allow deliberate invalid contents, never incomplete or out-of-range HEX."""
    data = {}
    for (lo, hi), block in zip(p.FDS, blocks):
        if block is None or len(block) not in (p.BLOCK_SIZE, hi - lo):
            raise ValueError("Only complete programmed sectors are permitted")
        # Program a complete bench sector so the read-window change can be
        # qualified separately from physical erased-tail behavior.
        data.update(zip(range(lo, hi), block.ljust(hi - lo, b'\0')))
    p.require_ranges(data, p.FDS, "bench DST")
    if len(data) != 32768:
        raise ValueError("Incomplete bench DST")
    p.write_hex(path, data)

def base_symbol(expr):
    """Separate an ELF symbol from a C member or array suffix."""
    import re
    return re.split(r"[.\[]", expr, maxsplit=1)[0]

def frozen_reference(folder):
    """Reuse the exact, hash-checked MSW/ELF and calibration of a previous campaign."""
    manifest=json.loads((folder/"manifest.json").read_text(encoding="utf-8"))
    if manifest.get("manifest_version") != 2 or manifest.get("classification")!="BENCH_ONLY" or not manifest.get("token"):
        raise ValueError("Invalid reference campaign")
    names=("MSW.BMS_MultiC.hex","TTC2038.elf","Calibration.xlsm","C0.dbmx","Excel-DST.hex")
    for name in names:
        if sha(folder/name)!=manifest["files"][name]:
            raise ValueError(f"Reference campaign file changed: {name}")
    if sha(folder/"C0.dbmx")!=sha(ROOT/"XML/C0.dbmx"):
        raise ValueError("Reference DBMX differs from current source; do not reuse old MSW")
    nominal=folder/"nominal_excel"/"DST.hex"
    if sha(nominal)!=manifest["cases"]["nominal_excel"]["dst_sha256"]:
        raise ValueError("Reference nominal DST changed")
    return manifest

def prepare(workbook, msw, elf, output, exhaustive=False, reference_campaign=None, final_hw=False, dst=None):
    reference=None
    dst = dst or ROOT/"Dataset/Output/DST.BMS_MultiC.hex"
    if reference_campaign is not None:
        reference = frozen_reference(reference_campaign)
        workbook = reference_campaign/"Calibration.xlsm"
        msw = reference_campaign/"MSW.BMS_MultiC.hex"
        elf = reference_campaign/"TTC2038.elf"
        dst = reference_campaign/"Excel-DST.hex"
    if output.exists():
        raise ValueError("Output already exists; choose a fresh campaign directory")
    data, entry = p.read_hex(msw)
    p.validate_apdb_code_crc(data)
    if not elf.is_file() or elf.read_bytes()[:4] != b"\x7fELF":
        raise ValueError("Matching native ELF required")
    if reference is None and (elf.parent.resolve() != msw.parent.resolve() or elf.stem != msw.stem):
        raise ValueError("MSW and ELF must come from the same native build")
    layout, ident = read_layout(ROOT)
    schema, rev, values = read_nominal(dst, layout, ident)
    verify_workbook(workbook, schema, rev, ident, values)
    output.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=output.parent) as tmp:
        folder = Path(tmp) / "campaign"
        folder.mkdir()
        shutil.copy2(msw, folder / "MSW.BMS_MultiC.hex")
        shutil.copy2(elf, folder / "TTC2038.elf")
        shutil.copy2(workbook, folder / "Calibration.xlsm")
        shutil.copy2(dst, folder / "Excel-DST.hex")
        shutil.copy2(ROOT / "XML/C0.dbmx", folder / "C0.dbmx")
        manifest = {"classification": "BENCH_ONLY", "manifest_version": 2, "revision": rev,
                    "dataset_id": ident, "cases": {}, "files": {}}
        token = secrets.token_hex(16)
        manifest["token"] = token
        manifest["criteria_sha256"] = criteria_sha256()
        cases = scenarios(schema, rev, values, ident, exhaustive=exhaustive)
        # Match the shipped reference, even for single-sector and mixed blank
        # cases. Do not copy the full empty image over a valid peer sector.
        empty_blocks = native_empty_fds(NATIVE_EMPTY_FDS)
        empty_reference = {"path": NATIVE_EMPTY_FDS.relative_to(ROOT).as_posix(),
                           "sha256": sha(NATIVE_EMPTY_FDS)}
        if final_hw:
            # Only the fixtures needed for the complementary campaign. Change
            # actual calibration values in both applications and the revision.
            cases = [c for c in scenarios(schema, rev, values, ident, exhaustive=False)
                     if c["name"] in ("nominal_excel", "App01_crc", "App02_crc",
                                      "App01_blank", "App02_blank")]
            # Same expected contract as the exhaustive both_blank_blank case:
            # both owners missing, App02 does not request peer synchronization.
            left = next(c for c in cases if c["name"] == "App01_blank")
            cases.append(dict(left, name="both_blank_blank", blocks=list(empty_blocks),
                              statuses=(2,2), sync=0))
            alternate = {a: [r["minimum"] if v != r["minimum"] else r["maximum"]
                             for r, v in zip(schema[a], values[a])] for a in p.APPS}
            if any(alternate[a] == values[a] for a in p.APPS):
                raise ValueError("Final HW needs an adjustable parameter in each application")
            next_rev = rev + 1 if rev < 0xffffffff else rev - 1
            cases.append(dict(name="final_alternate",
                              blocks=sectors(schema, next_rev, alternate, ident),
                              statuses=(1, 1), sync=1, revisions=(next_rev, next_rev),
                              values=alternate))
            manifest["final_hw"] = True
        for case in cases:
            name = case["name"]
            if name in BLOCKED or any(b is None or len(b) not in (p.BLOCK_SIZE, len(empty_blocks[0])) or b==bytes([255])*len(b) for b in case["blocks"]):
                manifest["cases"][name] = {"blocked": BLOCKED.get(name, "PC-only missing/truncated/unqualified erased-sector fixture")}
                continue
            d = folder / name
            d.mkdir()
            origin = apply_native_empty(case, empty_blocks, empty_reference)
            write_fixture(d / "DST.hex", case["blocks"])
            checks, f182, dm1 = expected_checks(case, schema)
            manifest["cases"][name] = {"checks": checks, "expected_f182": f182, "expected_dm1": dm1,
                                       "dst_sha256": sha(d / "DST.hex")}
            if origin is not None:
                manifest["cases"][name]["native_empty_fds"] = origin
            # Use RCL capture only: full-bank PRACTICE dumps risk unprogrammed ECC holes.
        if not final_hw:
            for name, why in EXTRA.items():
                manifest["cases"][name] = {"blocked": why}
        (folder / "DO_NOT_DEPLOY.txt").write_text(
            "BENCH ONLY. Invalid datasets deliberately included. Never release or load on operational equipment.\n",
            encoding="ascii")
        # Separate sector images allow a range-scoped programming command.
        for name, case in manifest["cases"].items():
            if "checks" not in case:
                continue
            d = folder / name
            image, entry = p.read_hex(d / "DST.hex")
            for i, (lo, hi) in enumerate(p.FDS):
                p.write_hex(d / f"FDS{i}.hex", {a: image[a] for a in range(lo, hi)})
            case["sector_sha256"] = [sha(d / f"FDS{i}.hex") for i in range(2)]
        manifest["files"] = {name: sha(folder / name) for name in
                             ("MSW.BMS_MultiC.hex", "TTC2038.elf", "Calibration.xlsm", "C0.dbmx", "Excel-DST.hex")}
        if reference is not None:
            if manifest["files"]!=reference["files"]:
                raise ValueError("Frozen reference files differ")
            if manifest["cases"]["nominal_excel"]["dst_sha256"]!=reference["cases"]["nominal_excel"]["dst_sha256"]:
                raise ValueError("Nominal DST differs from reference campaign")
            manifest["reference_campaign_token"]=reference["token"]
        (folder / "manifest.json").write_text(json.dumps(manifest, indent=2)+"\n", encoding="utf-8")
        shutil.move(str(folder), str(output))
    print(f"Prepared {sum('checks' in x for x in manifest['cases'].values())} complete DST images: {output}")

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    build = ROOT / "C0_C/_debug/cen_hw/TTC2038"
    parser.add_argument("--workbook", type=Path)
    parser.add_argument("--dst", type=Path, help="Nominal DST HEX generated by the Excel macro")
    parser.add_argument("--reference-campaign",type=Path,help="Reuse hash-checked MSW, ELF and calibration from an existing campaign")
    parser.add_argument("--msw", type=Path)
    parser.add_argument("--elf", type=Path)
    parser.add_argument("--output", type=Path, default=ROOT/"Test_Auto/Dataset/Generated/Campaign")
    profile = parser.add_mutually_exclusive_group()
    profile.add_argument("--baseline", action="store_true", help="Representative HW matrix (default)")
    profile.add_argument("--exhaustive", action="store_true", help="Explicit extended HW fixture generation; not routine qualification")
    parser.add_argument("--final-hw", action="store_true", help="Prepare only complementary HW fixtures")
    args = parser.parse_args()
    if args.final_hw and (args.baseline or args.exhaustive):
        parser.error("--final-hw cannot be combined with --baseline or --exhaustive")
    try:
        if args.reference_campaign and any(x is not None for x in (args.workbook,args.msw,args.elf,args.dst)):
            raise ValueError("--reference-campaign cannot be mixed with --workbook, --msw, --elf or --dst")
        prepare((args.workbook or ROOT/"Dataset/Calibration.BMS_MultiC.xlsm").resolve(),
                (args.msw or build/"TTC2038.hex").resolve(), (args.elf or build/"TTC2038.elf").resolve(),
                args.output.resolve(), exhaustive=args.exhaustive,
                reference_campaign=args.reference_campaign.resolve() if args.reference_campaign else None,
                final_hw=args.final_hw, dst=args.dst.resolve() if args.dst else None)
    except (OSError, ValueError, KeyError, BadZipFile, InvalidOperation) as exc:
        parser.exit(1, f"ERROR: {exc}\n")

if __name__ == "__main__":
    main()
