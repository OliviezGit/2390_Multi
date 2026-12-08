#!/usr/bin/env python3
"""Check or regenerate the diagnostic-only remote read map from native MATCH output."""
import argparse
from pathlib import Path
import re
import xml.etree.ElementTree as ET

ROOT = Path(__file__).resolve().parents[1]
APPS = ROOT / "C0_C/src/apps"
TARGET = "AUTO_CEN_TTC2390"
MAP = APPS / "App01/UDS/RemoteDatasetReadMap.inc"
LISTS = ("NvParamGeneral_2", "NvParamGeneral_2_2")
ROW = re.compile(r"\{\s*(0x[0-9a-fA-F]+),\s*(\d+),\s*(\w+),\s*(\w+)\s*\},[^\n]*tInf_(\w+)")

def render():
    xml = ET.parse(ROOT / "XML/C0.dbmx").getroot()
    native = (APPS / "App02" / TARGET / "App_Db.c").read_text(encoding="utf-8-sig")
    local = (APPS / "App01" / TARGET / "App_Db.c").read_text(encoding="utf-8-sig")
    cfg = (APPS / "App01" / TARGET / "Cfg_PtcUds.c").read_text(encoding="utf-8-sig")
    if not re.search(r"DATA_MOTOROLA,\s*//u8UdsDatValForm", cfg):
        raise ValueError("Remote diagnostic encoding requires DATA_MOTOROLA")
    local_dids = {int(m[2]) for m in ROW.finditer(local)}
    groups = {g.findtext("HeaderPar/Name"): g for g in xml.findall("./Lists/ListPars/ListPar")}
    result = ["/* Generated from App02 C0.dbmx + native App_Db.c. Do not edit by hand. */"]
    seen = set()
    for i, name in enumerate(LISTS):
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
            if (did in seen or did in local_dids or v.findtext("Name") != var_name
                    or shape != "DB_VAR" or v.findtext("Dimension") != "1"):
                raise ValueError("Duplicate, local collision or unsupported remote scalar: " + str(did))
            field = v.findtext("CodeName")
            if not re.fullmatch(r"[A-Za-z_]\w*", field):
                raise ValueError("Invalid generated field")
            seen.add(did)
            result.append(f"    REMOTE_READ(0x{did:04X}U, 0x{int(mask,16):04X}U, {i}U, gDbSync_t{name}.{field}),")
    return "\n".join(result) + "\n"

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
