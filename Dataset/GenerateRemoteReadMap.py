#!/usr/bin/env python3
"""Check or regenerate the diagnostic-only remote read map from native MATCH output."""
import argparse
from pathlib import Path
import re
import xml.etree.ElementTree as ET

ROOT = Path(__file__).resolve().parents[1]
APPS = ROOT / "C0_C/src/apps"
MAP = APPS / "App01/UDS/RemoteDatasetReadMap.inc"
ROW = re.compile(r"\{\s*(0x[0-9a-fA-F]+),\s*(\d+),\s*(\w+),\s*(\w+)\s*\},[^\n]*tInf_(\w+)")

def find_target():
    """Resolve the single MATCH application configuration shared by the two owners."""
    app01 = {p.parent.name for p in (APPS / "App01").glob("AUTO_CEN_*/App_Db.c")}
    app02 = {p.parent.name for p in (APPS / "App02").glob("AUTO_CEN_*/App_Db.c")}
    if len(app01 & app02) != 1:
        raise ValueError("Expected one shared native MATCH configuration")
    return (app01 & app02).pop()


def render():
    target = find_target()

    xml = ET.parse(ROOT / "XML/C0.dbmx").getroot()
    native = (APPS / "App02" / target / "App_Db.c").read_text(encoding="utf-8-sig")
    local = (APPS / "App01" / target / "App_Db.c").read_text(encoding="utf-8-sig")
    cfg = (APPS / "App01" / target / "Cfg_PtcUds.c").read_text(encoding="utf-8-sig")
    if not re.search(r"DATA_MOTOROLA,\s*//u8UdsDatValForm", cfg):
        raise ValueError("Remote diagnostic encoding requires DATA_MOTOROLA")
    local_dids = {int(m[2]) for m in ROW.finditer(local)}
    groups = {g.findtext("HeaderPar/Name"): g for g in xml.findall("./Lists/ListPars/ListPar")}
    # Use the same owner list convention as DatasetGenerator.bas. Read permissions
    # are explicit in PDT. A list absent from App01's generated header is an error.
    lists = sorted(
        (name for name, group in groups.items()
         if re.fullmatch(r"NvParamGeneral_2(?:_[A-Za-z0-9_]+)?", name)
         and group.find("HeaderPar/ReadOnlyApplications/ReadOnlyApplication/Name[.='App01']") is not None),
        key=lambda name: int(groups[name].findtext("HeaderPar/Index")),
    )
    acc = (APPS / "App01" / target / "App_Db_Acc.h").read_text(encoding="utf-8-sig")
    prefix = [
        "/* Generated from App02 C0.dbmx + native App_Db.c. Do not edit by hand. */",
        "#ifndef REMOTE_DATASET_READ_MAP_INC",
        "#define REMOTE_DATASET_READ_MAP_INC",
        f"#define REMOTE_READ_LISTS {len(lists)}U",
    ]
    roots = []
    result = []
    max_bytes = 4
    has_arrays = False
    seen = set()
    for i, name in enumerate(lists):
        if not re.search(r"\bgDbSync_t" + name + r"\b", acc):
            raise ValueError("Missing native App01 synchronization copy: " + name)
        roots.append(f"    REMOTE_LIST(gDbSync_t{name}),")
        group = groups[name]
        header = group.find("HeaderPar")
        if (header.findtext("MainApplication") != "App02"
                or header.findtext("Type") != "DB_NVM"
                or header.findtext("Class") != "DB_NVM_PAR"
                or "App01" not in [p.text for p in header.findall("ReadOnlyApplications/ReadOnlyApplication/Name")]):
            raise ValueError("Unexpected owner/DB access: " + name)
        vars_by_did = {int(v.findtext("ComId")): v for v in group.findall("Variables/Variable")}
        match = re.search(r"const TDbSet" + name + r" gDb_ctSet" + name + r"\s*=\s*\{(.*?)^\};", native, re.M | re.S)
        if match is None:
            raise ValueError("Missing native DB descriptor: " + name)
        descriptors = list(ROW.finditer(match[1]))
        if len(descriptors) != len(vars_by_did):
            raise ValueError("Incomplete native map: " + name)
        for mask, did_text, kind, shape, var_name in (m.groups() for m in descriptors):
            did = int(did_text)
            v = vars_by_did[did]
            dimension = int(v.findtext("Dimension"))
            pdt_shape = v.findtext("Kind")
            if (did in seen or did in local_dids or v.findtext("Name") != var_name
                    or (pdt_shape == "VAR" and (shape != "DB_VAR" or dimension != 1))
                    or (pdt_shape == "ARR" and shape != str(dimension))
                    or pdt_shape not in ("VAR", "ARR") or not 1 <= dimension <= 63):
                raise ValueError("Duplicate, local collision or unsupported remote DID: " + str(did))
            field = v.findtext("CodeName")
            # Native MATCH can scalarize ARR[1]. Resolve the true C member
            # from the generated owner variable table, never from a prefix guess.
            pointer = (r"\{\s*&gDb_ctSet" + re.escape(name) + r"\.tInf_" + re.escape(var_name)
                       + r"\s*,\s*\(TVoid\s*\*\)\s*&gDb_t" + re.escape(name)
                       + r"\.(\w+)(\[0\])?\s*,")
            matches = re.findall(pointer, native)
            if len(matches) != 1:
                raise ValueError("Missing or ambiguous native field: " + var_name)
            member, indexed = matches[0]
            if (member != field and not (pdt_shape == "ARR" and dimension == 1 and not indexed and field == "a" + member)):
                raise ValueError("PDT / generated field mismatch: " + var_name)
            if (dimension > 1 and not indexed) or (pdt_shape == "VAR" and indexed):
                raise ValueError("PDT / native array storage mismatch: " + var_name)
            seen.add(did)
            args = f"0x{did:04X}U, 0x{int(mask,16):04X}U, {i}U, gDbSync_t{name}.{member}"
            if indexed:
                has_arrays = True
                max_bytes = max(max_bytes, 4 * dimension)
                result.append(f"    REMOTE_READ_ARRAY({args}, {dimension}U),")
            else:
                result.append(f"    REMOTE_READ({args}),")
    if has_arrays:
        prefix.append(f"#define REMOTE_READ_MAX_BYTES {max_bytes}U")
    for label, rows in (("REMOTE_READ_ROOTS", roots), ("REMOTE_READ_FIELDS", result)):
        if rows:
            prefix.append(f"#define {label} \\")
            prefix.extend(row + " \\" for row in rows[:-1])
            prefix.append(rows[-1])
    return "\n".join([*prefix, "#endif"]) + "\n"

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()
    expected = render()
    if args.check:
        if MAP.read_text(encoding="utf-8") != expected:
            raise SystemExit("Remote diagnostic map differs from generated MATCH DB")
        print("Remote diagnostic map: PASS")
    else:
        MAP.write_text(expected, encoding="utf-8")
