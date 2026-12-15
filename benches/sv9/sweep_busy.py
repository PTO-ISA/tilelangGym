#!/usr/bin/env python3
"""Sweep all SV9 climb runs: busy-union of the target opcode per cell.

SIMT: opcode SIMT_<NAME upper>; SIMD: RV_<NAME upper> (vmax -> RV_VMAX).
Writes busy.tsv next to the logs.
"""

import os
import subprocess
import sys
from pathlib import Path

CASE = Path(__file__).resolve().parent
ASC = "/mnt/fluxdata/Ascend/cann_92b2/cann-9.2.0-beta.2"

CELLS = [
    # (mode, name, opcode, run_dir)
    *[(  "simt", n, f"SIMT_{o}", f"simt-uarch/runs/{n}-t{t}")
      for n, o in [("sel", "SEL"), ("imnmx", "IMNMX"), ("redux", "REDUX"), ("fsetp", "FSETP")]
      for t in (128, 256, 512, 1024)],
    *[("simd", n, f"RV_{o}", f"simd-uarch/runs/{n}-n{nv}")
      for n, o, nvs in [("vmax", "VMAX", (16, 32, 64)), ("vmin", "VMIN", (16, 32, 64)), ("vsel", "VSEL", (32,))]
      for nv in nvs],
]


def main() -> None:
    env = dict(os.environ)
    env["PYTHONPATH"] = f"{ASC}/python/site-packages"
    env.setdefault("ASCEND_TOOLKIT_HOME", ASC)
    rows = []
    for mode, name, op, rel in CELLS:
        logs = CASE / rel / "logs"
        binp = logs / "instr.bin"
        if not binp.exists():
            rows.append((mode, name, rel.split("/")[-1], "NOBIN", "", ""))
            continue
        r = subprocess.run(
            ["python3", str(CASE / "op-busy-cycles.py"), op, str(binp), str(binp)],
            capture_output=True, text=True, env=env,
        )
        out = r.stdout.strip().splitlines()
        busy = issues = span = ""
        for line in out:
            if line.startswith("op="):
                for tok in line.split():
                    if tok.startswith("busy="):
                        busy = tok[5:]
                    elif tok.startswith("n="):
                        issues = tok[2:]
                    elif tok.startswith("span="):
                        span = tok[5:]
        rows.append((mode, name, rel.split("/")[-1], busy, issues, span))
    print(f"{'mode':5} {'op':6} {'cell':14} {'busy':>8} {'issues':>8} {'span':>8}")
    for mode, name, cell, busy, issues, span in rows:
        print(f"{mode:5} {name:6} {cell:14} {busy:>8} {issues:>8} {span:>8}")
    with open(CASE / "busy.tsv", "w") as f:
        f.write("mode\top\tcell\tbusy\tissues\tspan\n")
        for r in rows:
            f.write("\t".join(r) + "\n")


if __name__ == "__main__":
    main()
