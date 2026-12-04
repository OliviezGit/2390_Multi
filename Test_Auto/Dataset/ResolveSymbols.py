"""Resolve task-local variables from ELF DWARF and check TRACE32 symbol addresses."""
import re

# These file-local names can occur in more than one module of an application.
LOCAL_MODULES = {"m_boReady": "DatasetApp", "m_tDataset": "DatasetApp"}


def elf_locations(path, needed):
    from elftools.elf.elffile import ELFFile
    from elftools.dwarf.dwarf_expr import DWARFExprParser
    found = {key: set() for key in needed}
    with path.open("rb") as stream:
        elf = ELFFile(stream)
        if not elf.has_dwarf_info():
            raise ValueError("ELF has no DWARF debug information")
        dwarf = elf.get_dwarf_info()
        parser = DWARFExprParser(dwarf.structs)
        for cu in dwarf.iter_CUs():
            top = cu.get_top_DIE()
            name = top.attributes.get("DW_AT_name")
            directory = top.attributes.get("DW_AT_comp_dir")
            source = "/".join(x.value.decode("utf-8", "replace") for x in (directory,name) if x).replace("\\","/")
            match = re.search(r"(?:^|/)apps/(App0[12])/(?:.*/)?(DatasetApp|Dataset|ReadParametersIntFlash|UdsMngt|AppMain|AppCode|App_Db|App_Db_Acc|Lin)\.c$", source, re.I)
            if not match:
                continue
            app = "App01" if match.group(1).lower()=="app01" else "App02"
            for die in cu.iter_DIEs():
                if die.tag != "DW_TAG_variable":
                    continue
                n = die.attributes.get("DW_AT_name")
                loc = die.attributes.get("DW_AT_location")
                if not n or not loc:
                    continue
                symbol = n.value.decode("utf-8", "replace")
                if LOCAL_MODULES.get(symbol, match[2]).lower() != match[2].lower():
                    continue
                key = app+"."+symbol
                if key not in found:
                    continue
                if loc.form not in ("DW_FORM_exprloc","DW_FORM_block","DW_FORM_block1","DW_FORM_block2","DW_FORM_block4"):
                    continue
                ops = parser.parse_expr(loc.value)
                if len(ops)==1 and ops[0].op_name=="DW_OP_addr":
                    found[key].add(ops[0].args[0])
    result = {}
    for key, addresses in found.items():
        if len(addresses)!=1:
            raise ValueError(f"{key}: expected one static DWARF location, found {sorted(addresses)}")
        result[key] = addresses.pop()
    return result

def address_value(raw):
    """Normalize PYRCL Address objects and raw PRACTICE address strings."""
    raw = getattr(raw, "value", raw)
    if isinstance(raw, int):
        return raw
    if isinstance(raw, str):
        text = raw.strip().rsplit(":", 1)[-1].strip()
        if re.fullmatch(r"0[xX][0-9a-fA-F]+", text):
            return int(text, 16)
        if re.fullmatch(r"[0-9a-fA-F]+[hH]", text):
            return int(text[:-1], 16)
        if re.fullmatch(r"[0-9]+[.]", text):
            return int(text[:-1], 10)
        if re.fullmatch(r"[0-9a-fA-F]+", text):
            return int(text, 16)
    raise ValueError(f"Unsupported TRACE32 address: {raw!r}")

def resolve(dbg, path, needed):
    locations = elf_locations(path, needed)
    aliases = {}
    for key,address in sorted(locations.items()):
        app, name = key.split(".",1)
        dbg.cmd("CORE.select "+("0." if app=="App01" else "1."))
        addr = dbg.address.from_string(f"D:0x{address:08X}")
        expression = dbg.fnc.symbol_name(addr)
        if not expression or expression.split("\\")[-1] != name:
            raise ValueError(f"{key}: TRACE32 name at {address:#x}: {expression!r}")
        raw = dbg.fnc.symbol_begin(expression)
        actual = address_value(raw)
        if actual != address:
            raise ValueError(f"{key}: TRACE32 {actual:#x} differs from ELF {address:#x} (raw {raw!r})")
        aliases[key] = expression
        print(f"RESOLVED {key}: {expression} @ {address:#010x}", flush=True)
    for key in aliases:
        other=("App02" if key.startswith("App01") else "App01")+key[5:]
        if other in aliases and aliases[key]==aliases[other]:
            raise ValueError(f"Ambiguous TRACE32 symbol: {key}")
    return aliases
