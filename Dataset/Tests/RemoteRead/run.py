#!/usr/bin/env python3
"""Compile the actual diagnostic reader against host-only native API doubles."""
import argparse
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
SRC = ROOT / "C0_C/src/apps/App01/UDS"
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("--cc", default=shutil.which("gcc") or "C:/Match/Tools/MinGW/bin/gcc.exe")
args = parser.parse_args()
subprocess.run([sys.executable, "-B", str(ROOT / "Dataset/GenerateRemoteReadMap.py"), "--check"], check=True)
with tempfile.TemporaryDirectory(prefix="match-remote-read-") as directory:
    work = Path(directory)
    for name in ("RemoteDatasetRead.inc", "RemoteDatasetReadMap.inc"):
        shutil.copyfile(SRC / name, work / name)
    for name in ("test.c", "App_Db_Acc.h", "UdsDatasetWrite.h"):
        shutil.copyfile(HERE / name, work / name)
    # Windows can retain the image briefly after the child exits.
    # Use distinct files so the second link never overwrites the first executable.
    for enum_abi, flags in (("short", ["-fshort-enums"]), ("default", [])):
        target = work / f"remote_read_{enum_abi}.exe"
        subprocess.run([args.cc, "-std=c11", "-Wall", "-Wextra", "-Werror", *flags,
                        "-I", str(work), str(work / "test.c"), "-o", str(target)], check=True)
        subprocess.run([str(target)], check=True)
print("Host-double regressions PASS (not native MATCH build or target safety qualification).")
