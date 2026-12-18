#!/usr/bin/env python3
"""Extract the VF window, kernel span, and focus-opcode counts from kept logs.

Usage: vf_summary.py <run_logs_dir> [<window_op>]
Window opcode is VF_SIMT (SIMT) or VF (SIMD). Reads the kept veccore0 pair,
pairs by instruction ID across the two dumps (popped = start, instr = done),
merges across warps, and prints:
  span       = last completion - first issue + 1 over all kept instructions
  VF window  = union of the window-opcode instances (completion - start + 1)
  per-opcode issue counts and busy unions
"""
import re
import sys
from pathlib import Path

PAT = re.compile(r"^\[info\] \[(\d+)\] \(PC: (0x[0-9a-f]+)\).*\(ID: (\d+)\)\s+(\S+)")


def read_pair(logs: Path):
    """Return list of (opcode, start, done) for all paired instructions."""
    slots = {}
    for name, slot in (
        ("core0.veccore0.instr_popped_log.dump", 0),
        ("core0.veccore0.instr_log.dump", 1),
    ):
        p = logs / name
        if not p.exists():
            sys.exit(f"missing {p}")
        for line in p.read_text(errors="replace").splitlines():
            m = PAT.match(line)
            if not m:
                continue
            tick, iid, op = int(m.group(1)), int(m.group(3)), m.group(4)
            slots.setdefault(iid, [None, None, op])[slot] = tick
    return [(op, s, d) for s, d, op in slots.values() if s is not None and d is not None]


def union(iv):
    iv = sorted(iv)
    tot, cs, ce = 0, None, None
    for s, c in iv:
        if cs is None or s > ce:
            if cs is not None:
                tot += ce - cs + 1
            cs, ce = s, c
        else:
            ce = max(ce, c)
    if cs is not None:
        tot += ce - cs + 1
    return tot


def main():
    logs = Path(sys.argv[1])
    window_op = sys.argv[2] if len(sys.argv) > 2 else "VF_SIMT"
    recs = read_pair(logs)
    if not recs:
        sys.exit("no paired instructions found")
    first = min(s for _, s, _ in recs)
    last = max(d for _, _, d in recs)

    wins = [(s, d) for op, s, d in recs if op == window_op]
    vf = (max(d for _, d in wins) - min(s for s, _ in wins) + 1) if wins else None

    counts, busy = {}, {}
    for op, s, d in recs:
        counts[op] = counts.get(op, 0) + 1
        busy.setdefault(op, []).append((s, d))

    print(f"span={last - first + 1} first={first} last={last}", end="")
    if vf is not None:
        print(f" {window_op}_window={vf}", end="")
    print()
    for op in sorted(counts, key=counts.get, reverse=True):
        print(f"  {op:24s} n={counts[op]:5d} busy={union(busy[op]):6d}")


if __name__ == "__main__":
    main()
