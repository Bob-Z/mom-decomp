#!/usr/bin/env python3
"""One-shot pipeline: parse MZ -> relocations -> disassembly -> symbols ->
strings -> C skeletons.  Requires `pip install -r decomp/requirements.txt`.

Usage:  python3 decomp/run.py [--python /path/to/venv/bin/python]
"""
from __future__ import annotations

import argparse
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
OUT = HERE / "out"


def run(py: str, script: str, *args: str):
    cmd = [py, str(HERE / "tools" / script), *map(str, args)]
    print("+", " ".join(cmd), flush=True)
    subprocess.run(cmd, cwd=ROOT, check=True)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--python", default=sys.executable)
    ap.add_argument("--all", action="store_true", help="also process the other EXEs")
    args = ap.parse_args()
    OUT.mkdir(exist_ok=True)

    exes = ["MAGIC.EXE"]
    if args.all:
        exes += ["WIZARDS.EXE", "ITEMMAKE.EXE", "MPSCOPY.EXE"]
    for exe in exes:
        run(args.python, "mzparse.py", exe)
        run(args.python, "disasm.py", exe, "-o", OUT)
        run(args.python, "strings_xref.py", exe, "-o", OUT)
        run(args.python, "cemit.py", exe, "-o", OUT)
        if exe.upper() in ("MAGIC.EXE", "WIZARDS.EXE"):
            run(args.python, "overlay_disasm.py", exe, "-o", OUT)
    print("artifacts written to", OUT)


if __name__ == "__main__":
    main()
