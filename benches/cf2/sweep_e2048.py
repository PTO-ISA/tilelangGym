#!/usr/bin/env python3
"""Parallel CF2 baseline sweep at E=2048, K=8 (and K=1 cells).

Fan-out compile then record. Each cell has its own run dir so npusim
dumps cannot collide. After a successful record, trim the run to the
three veccore0 files under logs/ (+ kernel.so/cpp/tag.txt for climb reuse).

Does not delete archived E=256 runs.
"""
from __future__ import annotations

import os
import shutil
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor, as_completed
from pathlib import Path

HERE = Path(__file__).resolve().parent
SIMT_PY = "/home/onasismelchiorjeyakumar/workspace/tilelang/.venv/bin/python"
SIMD_PY = "/home/onasismelchiorjeyakumar/workspace/simd_exploration/tilelang/.venv/bin/python"
E = 2048
THREADS = (32, 128, 256, 512, 1024)
KEEP_LOGS = (
    "core0.veccore0.instr_popped_log.dump",
    "core0.veccore0.instr_log.dump",
    "instr.bin",
)
KEEP_ROOT = ("kernel.so", "kernel.cpp", "tag.txt")


def trim_run(rd: Path) -> None:
    """Keep only the three veccore0 files under logs/ (+ compile artifacts)."""
    logs = rd / "logs"
    if logs.is_dir():
        for p in list(logs.iterdir()):
            if p.name not in KEEP_LOGS:
                if p.is_dir():
                    shutil.rmtree(p, ignore_errors=True)
                else:
                    p.unlink(missing_ok=True)
    for name in ("npusim", "log_ca", "tmp"):
        p = rd / name
        if p.is_dir():
            shutil.rmtree(p, ignore_errors=True)
    for p in list(rd.iterdir()):
        if p.name in KEEP_ROOT or p.name == "logs":
            continue
        if p.name.endswith(".log"):
            continue  # keep compile.log / record.log for diagnosis
        if p.is_dir():
            shutil.rmtree(p, ignore_errors=True)
        elif p.is_file():
            # root dumps (core*.dump, instr.bin, stars_*, …)
            p.unlink(missing_ok=True)


def cells() -> list[tuple[str, int, int, int, Path]]:
    """(mode, E, K, threads_or_lanes, run_dir)."""
    out: list[tuple[str, int, int, int, Path]] = []
    for t in THREADS:
        out.append(("simt", E, 8, t, HERE / "runs" / "simt" / f"remat-e{E}-k8-t{t}"))
    # K=1 at likely best threads (sweep picks the winner; both stay cheap)
    for t in (256, 512):
        out.append(("simt", E, 1, t, HERE / "runs" / "simt" / f"remat-e{E}-k1-t{t}"))
    out.append(("simd", E, 8, 64, HERE / "runs" / "simd" / f"remat-e{E}-k8-l64"))
    out.append(("simd", E, 1, 64, HERE / "runs" / "simd" / f"remat-e{E}-k1-l64"))
    return out


def py_for(mode: str) -> str:
    return SIMT_PY if mode == "simt" else SIMD_PY


def run_one(cmd: str, mode: str, e: int, k: int, t: int, rd: Path) -> tuple[int, str, str]:
    rd.mkdir(parents=True, exist_ok=True)
    (rd / "tmp").mkdir(exist_ok=True)
    env = dict(os.environ)
    env["TILELANG_DISABLE_CACHE"] = "1"
    env["TMPDIR"] = str(rd / "tmp")
    # Pin CORE/CAMODEL paths into the run dir so nothing lands under CF2/
    env["CAMODEL_LOG_PATH"] = str(rd / "log_ca")
    env["CORE_LOG_PATH"] = str(rd / "log_ca")
    proc = subprocess.run(
        [py_for(mode), str(HERE / "run_case.py"), cmd, mode, str(e), str(k), str(t), str(rd)],
        env=env,
        cwd=str(rd),
        capture_output=True,
        text=True,
    )
    (rd / f"{cmd}.log").write_text(proc.stdout + "\n--- stderr ---\n" + proc.stderr)
    if cmd == "record" and proc.returncode == 0:
        trim_run(rd)
    return proc.returncode, f"{mode}-e{e}-k{k}-t{t}", (proc.stdout + proc.stderr)[-1200:]


def fanout(cmd: str, max_workers: int = 3) -> dict[str, tuple[int, str]]:
    """Cap concurrency — 9 parallel npusim records thrash the host to a stall."""
    jobs = cells()
    out: dict[str, tuple[int, str]] = {}
    with ThreadPoolExecutor(max_workers=max_workers) as pool:
        futs = {
            pool.submit(run_one, cmd, mode, e, k, t, rd): (mode, e, k, t)
            for mode, e, k, t, rd in jobs
        }
        for fut in as_completed(futs):
            mode, e, k, t = futs[fut]
            rc, tag, tail = fut.result()
            print(f"{cmd} {tag} rc={rc}", flush=True)
            if tail.strip():
                for ln in tail.strip().splitlines()[-6:]:
                    print(f"  {ln}", flush=True)
            out[tag] = (rc, tag)
            if rc != 0:
                print(f"FAIL {cmd} {tag}", flush=True)
    return out


def summarize() -> None:
    print("\n=== E=2048 SIMT remat thread sweep (K=8) ===")
    print(f"{'threads':>8}  {'VF':>8}  {'span':>8}")
    best = None
    for t in THREADS:
        logs = HERE / "runs" / "simt" / f"remat-e{E}-k8-t{t}" / "logs"
        if not (logs / "instr.bin").exists():
            print(f"{t:>8}  MISSING")
            continue
        proc = subprocess.run(
            [sys.executable, str(HERE / "vf_summary.py"), str(logs), "VF_SIMT"],
            capture_output=True, text=True,
        )
        line = proc.stdout.splitlines()[0] if proc.stdout else "ERR"
        parts = dict(p.split("=", 1) for p in line.split() if "=" in p)
        vf = int(parts.get("VF_SIMT_window", parts.get("VF_window", -1)))
        span = int(parts.get("span", -1))
        print(f"{t:>8}  {vf:>8}  {span:>8}")
        if best is None or vf < best[1]:
            best = (t, vf, span)
    if best:
        print(f"\nbest thread = {best[0]}  (lowest VF {best[1]} cyc)")

    print("\n=== E=2048 baseline cells ===")
    for mode, e, k, t, rd in cells():
        opcode = "VF_SIMT" if mode == "simt" else "VF"
        logs = rd / "logs"
        if not (logs / "instr.bin").exists():
            print(f"{rd.name}: MISSING")
            continue
        proc = subprocess.run(
            [sys.executable, str(HERE / "vf_summary.py"), str(logs), opcode],
            capture_output=True, text=True,
        )
        head = proc.stdout.splitlines()[0] if proc.stdout else "ERR"
        print(f"{rd.name}: {head}")


def main() -> int:
    stage = sys.argv[1] if len(sys.argv) > 1 else "all"
    if stage in ("compile", "all"):
        print("compile fan-out", flush=True)
        compiled = fanout("compile")
        if any(rc != 0 for rc, _ in compiled.values()):
            return 1
    if stage in ("record", "all"):
        print("record fan-out", flush=True)
        recorded = fanout("record")
        if any(rc != 0 for rc, _ in recorded.values()):
            return 1
    if stage in ("summarize", "all", "record"):
        summarize()
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
