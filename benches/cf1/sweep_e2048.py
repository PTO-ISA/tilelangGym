#!/usr/bin/env python3
"""Parallel SIMT thread sweep for CF1 KEEP at E=2048, K=8.

One process per thread count. Each run has its own directory so npusim
dumps cannot collide. Compile fan-out first, then record fan-out.
Does not write any notes.
"""
from __future__ import annotations

import os
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor, as_completed
from pathlib import Path

HERE = Path(__file__).resolve().parent
PY = "/home/onasismelchiorjeyakumar/workspace/tilelang/.venv/bin/python"
THREADS = (32, 128, 256, 512, 1024)
E, K = 2048, 8
MODE = "simt"


def run_dir(t: int) -> Path:
    return HERE / "runs" / MODE / f"keep-e{E}-k{K}-t{t}"


def env_for(t: int) -> dict:
    env = dict(os.environ)
    env["CF1_VARIANT"] = "keep"
    env["TILELANG_DISABLE_CACHE"] = "1"
    env["TMPDIR"] = str(run_dir(t) / "tmp")
    return env


def run_one(cmd: str, t: int) -> tuple[int, str, str]:
    rd = run_dir(t)
    rd.mkdir(parents=True, exist_ok=True)
    (rd / "tmp").mkdir(exist_ok=True)
    proc = subprocess.run(
        [PY, str(HERE / "run_case.py"), cmd, MODE, str(E), str(K), str(t), str(rd)],
        env=env_for(t),
        cwd=str(rd),
        capture_output=True,
        text=True,
    )
    log = rd / f"{cmd}.log"
    log.write_text(proc.stdout + "\n--- stderr ---\n" + proc.stderr)
    tail = (proc.stdout + proc.stderr)[-1500:]
    return proc.returncode, str(rd), tail


def fanout(cmd: str) -> dict[int, tuple[int, str, str]]:
    out: dict[int, tuple[int, str, str]] = {}
    with ThreadPoolExecutor(max_workers=len(THREADS)) as pool:
        futs = {pool.submit(run_one, cmd, t): t for t in THREADS}
        for fut in as_completed(futs):
            t = futs[fut]
            rc, rd, tail = fut.result()
            print(f"{cmd} t={t} rc={rc} dir={rd}", flush=True)
            if tail.strip():
                print(tail.strip()[-400:], flush=True)
            out[t] = (rc, rd, tail)
            if rc != 0:
                print(f"FAIL {cmd} t={t}", flush=True)
    return out


def summarize() -> None:
    sys.path.insert(0, str(HERE / "mb" / "tools" / "instr-ipc"))
    from trace import veccore_rows, vf_spans, _fields  # noqa: E402
    from collections import Counter

    print("\n=== E=2048 K=8 SIMT KEEP thread sweep ===")
    print(f"{'threads':>8}  {'VF':>8}  {'span':>8}  {'LDS':>5}  {'FSETP':>6}  {'SEL':>5}  {'STS':>5}")
    rows = []
    for t in THREADS:
        bin_path = run_dir(t) / "logs" / "instr.bin"
        if not bin_path.exists():
            print(f"{t:>8}  MISSING {bin_path}")
            continue
        events = veccore_rows(bin_path)
        spans = vf_spans(events, "VF_SIMT")
        if not spans:
            print(f"{t:>8}  NO VF_SIMT")
            continue
        lo, hi = spans[0]
        vf = hi - lo + 1
        popped = [r for r in events if r.is_popped == 1]
        span = (max(r.time for r in events) - min(r.time for r in popped) + 1) if popped else 0
        c = Counter()
        for r in events:
            _, op, _ = _fields(r.dec)
            if op and r.is_popped == 1 and lo <= r.time <= hi:
                c[op] += 1
        rec = (t, vf, span, c.get("SIMT_LDS", 0), c.get("SIMT_FSETP", 0), c.get("SIMT_SEL", 0), c.get("SIMT_STS", 0))
        rows.append(rec)
        print(f"{t:>8}  {vf:>8}  {span:>8}  {rec[3]:>5}  {rec[4]:>6}  {rec[5]:>5}  {rec[6]:>5}")
    if rows:
        best = min(rows, key=lambda r: r[1])
        print(f"\nbest thread = {best[0]}  (lowest VF {best[1]} cyc)")


def main() -> int:
    print("compile fan-out", THREADS, flush=True)
    compiled = fanout("compile")
    if any(rc != 0 for rc, _, _ in compiled.values()):
        return 1
    print("record fan-out", THREADS, flush=True)
    recorded = fanout("record")
    if any(rc != 0 for rc, _, _ in recorded.values()):
        return 1
    summarize()
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
