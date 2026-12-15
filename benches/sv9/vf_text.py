#!/usr/bin/env python3
"""Extract the VF window (text VF) from a run's veccore0 dumps.

Usage: vf_text.py <npusim_dir> [VF_SIMT|VF]
Prints: start completion VF  (completion - start + 1 of the window opcode).
"""

import re
import sys
from pathlib import Path

PAT = re.compile(r"^\[info\] \[(\d+)\] \(PC: (0x[0-9a-f]+)\).*\(ID: (\d+)\)\s+(\S+)")


def ticks(npusim: Path, opcode: str) -> dict[int, tuple[int, int]]:
    """Return {instr_id: (start_tick_or_None, done_tick_or_None)}."""
    out: dict[int, tuple[int | None, int | None]] = {}
    for name, slot in [("core0.veccore0.instr_popped_log.dump", 0), ("core0.veccore0.instr_log.dump", 1)]:
        p = npusim / name
        if not p.exists():
            continue
        for line in p.read_text(errors="replace").splitlines():
            m = PAT.match(line)
            if not m or m.group(4) != opcode:
                continue
            tick, _pc, iid = int(m.group(1)), m.group(2), int(m.group(3))
            start, done = out.get(iid, (None, None))
            if slot == 0:
                start = tick
            else:
                done = tick
            out[iid] = (start, done)
    return out


def main() -> None:
    npusim, opcode = Path(sys.argv[1]), (sys.argv[2] if len(sys.argv) > 2 else "VF_SIMT")
    rows = ticks(npusim, opcode)
    if not rows:
        print(f"NO {opcode} FOUND in {npusim}")
        return
    for iid, (start, done) in sorted(rows.items()):
        vf = (done - start + 1) if (start is not None and done is not None) else None
        print(f"id={iid} start={start} done={done} VF={vf}")


if __name__ == "__main__":
    main()
