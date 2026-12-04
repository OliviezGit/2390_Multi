"""Authorized bench SecurityAccess, using only the local BRBL JSON.

No key table, seed or calculated key is saved or printed. Never request
programming session or read the target's secret-key RAM. The configured
application validates the supplied key through native MATCH.
"""
import json
from pathlib import Path

MASK=0xffffffff
LEVEL_INDEX={1:2,3:3,5:4,7:5,9:6,11:7,13:8}
# This module resides in <project>/Test_Auto/Dataset, not the HW workspace.
BRBL_JSON_DIR=Path(__file__).resolve().parents[2]/"Brbl"/"Custom_Json"


def select_key_json(directory, explicit=None):
    """List local JSON filenames and require one explicit operator selection."""
    directory=Path(directory).resolve()
    print(f"BRBL JSON directory : {directory}",flush=True)
    if explicit is not None:
        path=Path(explicit).resolve()
    else:
        candidates=sorted((p for p in directory.iterdir()
                           if p.is_file() and p.suffix.lower()==".json"
                           and p.resolve().parent==directory),
                          key=lambda p:(p.name.casefold(),p.name)) if directory.is_dir() else []
        if not candidates:
            raise ValueError(f"No JSON found in {directory}")
        print("\nBRBL JSON disponibles :",flush=True)
        for i,p in enumerate(candidates,1):
            print(f"  {i}: {p.name}",flush=True)
        print("  0: Annuler (test UDS/NvMem BLOCKED)",flush=True)
        while True:
            try:
                choice=input(f"Selectionner le JSON [1-{len(candidates)}] : ").strip()
            except EOFError:
                raise ValueError("BRBL JSON selection unavailable (no interactive input)") from None
            if choice=="0":
                raise ValueError("BRBL JSON selection cancelled")
            if choice.isascii() and choice.isdecimal() and len(choice)<=len(str(len(candidates))):
                index=int(choice)
                if 1<=index<=len(candidates):
                    path=candidates[index-1].resolve()
                    break
            print("Selection invalide. Saisir un numero de la liste.",flush=True)
    if path.parent!=directory or path.suffix.lower()!=".json" or not path.is_file():
        raise ValueError(f"BRBL key JSON must be an existing file directly in {directory}")
    print(f"BRBL JSON selectionne : {path.name}",flush=True)
    return path


def load_key(directory, explicit=None, level=13):
    """Load the selected local key table without exposing its contents."""
    if level not in LEVEL_INDEX:
        raise ValueError("Unsupported configured SecurityAccess level")
    path=select_key_json(directory,explicit)
    try:
        table=json.loads(path.read_text(encoding="utf-8-sig"))["sec_key_table"]
        if not isinstance(table,list) or len(table)!=9:
            raise ValueError()
        for entry in table:
            words=entry["sec_key"]
            if not isinstance(words,list) or len(words)!=4 or any(
                    type(word) is not int or not 0<=word<=MASK for word in words):
                raise ValueError()
        return tuple(table[LEVEL_INDEX[level]]["sec_key"])
    except (OSError,ValueError,TypeError,KeyError,IndexError):
        raise ValueError("BRBL JSON unreadable or invalid sec_key_table (9 x 4 uint32)") from None


def seed_key(seed,words):
    """Match UdsMngt.c: high word first on wire, low word is XTEA v0."""
    if len(seed)!=8 or len(words)!=4:
        raise ValueError("Invalid seed/key dimensions")
    high=int.from_bytes(seed[:4],"big")
    low=int.from_bytes(seed[4:],"big")
    total=0
    for _ in range(32):
        low=(low+(((((high<<4)&MASK)^(high>>5))+high)^(total+words[total&3])))&MASK
        total=(total+0x9e3779b9)&MASK
        high=(high+(((((low<<4)&MASK)^(low>>5))+low)^(total+words[(total>>11)&3])))&MASK
    return high.to_bytes(4,"big")+low.to_bytes(4,"big")


def authorize(can,words,level=13):
    """One native extended-session exchange and one seed/key attempt."""
    record={"session":"03","level":f"{level:02X}","status":"BLOCKED"}
    session=can.security_request(bytes([0x10,0x03]))
    record["session_response"]=session[:2].hex() if session[:2]==b"\x50\x03" else session.hex()
    if session[:2]!=b"\x50\x03":
        return record
    seed=can.security_request(bytes([0x27,level]))
    # Store only service/subfunction, never the seed.
    record["seed_response"]=seed[:2].hex() if seed[:2]==bytes([0x67,level]) else seed.hex()
    if len(seed)!=10 or seed[:2]!=bytes([0x67,level]):
        return record
    if seed[2:]==bytes(8):
        record.update(status="PASS",already_unlocked=True)
        return record
    reply=can.security_request(bytes([0x27,level+1])+seed_key(seed[2:],words))
    record["key_response"]=reply[:2].hex() if reply[:2]==bytes([0x67,level+1]) else reply.hex()
    if reply==bytes([0x67,level+1]):
        record["status"]="PASS"
    return record
