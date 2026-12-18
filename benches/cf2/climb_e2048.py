#!/usr/bin/env python3
"""Parallel CF2 climb re-runs at E=2048 (after baseline best thread is known).

Compiles climb bodies into their run dirs, records via run_case.py (loads
kernel.so), trims to the three veccore0 files. Does not delete E=256 climbs.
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
E, K = 2048, 8
KEEP_LOGS = (
    "core0.veccore0.instr_popped_log.dump",
    "core0.veccore0.instr_log.dump",
    "instr.bin",
)
KEEP_ROOT = ("kernel.so", "kernel.cpp", "tag.txt")


def trim_run(rd: Path) -> None:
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
        if p.name in KEEP_ROOT or p.name == "logs" or p.name.endswith(".log"):
            continue
        if p.is_dir():
            shutil.rmtree(p, ignore_errors=True)
        elif p.is_file():
            p.unlink(missing_ok=True)


# (name, mode, threads/lanes, compile_argv, run_dir)
def jobs(best_t: int) -> list[tuple]:
    return [
        (
            "killdirect",
            "simd",
            64,
            [SIMD_PY, str(HERE / "climb" / "cf2v_kill_direct.py"), str(E), str(K), "64"],
            HERE / "runs" / "simd" / f"killdirect-e{E}-k{K}-l64",
        ),
        (
            "nosync",
            "simt",
            best_t,
            [SIMT_PY, str(HERE / "climb" / "cf2_nosync.py"), str(E), str(K), str(best_t)],
            HERE / "runs" / "simt" / f"nosync-e{E}-k{K}-t{best_t}",
        ),
        (
            "regkeep",
            "simt",
            best_t,
            [SIMT_PY, str(HERE / "climb" / "cf2_regkeep.py"), str(E), str(K), str(best_t)],
            HERE / "runs" / "simt" / f"regkeep-e{E}-k{K}-t{best_t}",
        ),
    ]


def compile_one(name, mode, t, argv, rd: Path) -> tuple[int, str]:
    rd.mkdir(parents=True, exist_ok=True)
    (rd / "tmp").mkdir(exist_ok=True)
    env = dict(os.environ)
    env["TILELANG_DISABLE_CACHE"] = "1"
    env["TMPDIR"] = str(rd / "tmp")
    env["CAMODEL_LOG_PATH"] = str(rd / "log_ca")
    env["CORE_LOG_PATH"] = str(rd / "log_ca")
    proc = subprocess.run(argv + [str(rd)], env=env, cwd=str(rd), capture_output=True, text=True)
    (rd / "compile.log").write_text(proc.stdout + "\n--- stderr ---\n" + proc.stderr)
    return proc.returncode, name


def record_one(name, mode, t, argv, rd: Path) -> tuple[int, str]:
    py = SIMT_PY if mode == "simt" else SIMD_PY
    env = dict(os.environ)
    env["TILELANG_DISABLE_CACHE"] = "1"
    env["TMPDIR"] = str(rd / "tmp")
    env["CAMODEL_LOG_PATH"] = str(rd / "log_ca")
    env["CORE_LOG_PATH"] = str(rd / "log_ca")
    proc = subprocess.run(
        [py, str(HERE / "run_case.py"), "record", mode, str(E), str(K), str(t), str(rd)],
        env=env, cwd=str(rd), capture_output=True, text=True,
    )
    (rd / "record.log").write_text(proc.stdout + "\n--- stderr ---\n" + proc.stderr)
    if proc.returncode == 0:
        trim_run(rd)
    return proc.returncode, name


def main() -> int:
    best_t = int(sys.argv[1]) if len(sys.argv) > 1 else 256
    js = jobs(best_t)
    print(f"climb compile fan-out best_t={best_t}", flush=True)
    with ThreadPoolExecutor(max_workers=len(js)) as pool:
        futs = {pool.submit(compile_one, *j): j[0] for j in js}
        for fut in as_completed(futs):
            rc, name = fut.result()
            print(f"compile {name} rc={rc}", flush=True)
            if rc != 0:
                return 1
    print("climb record fan-out (max_workers=2)", flush=True)
    with ThreadPoolExecutor(max_workers=2) as pool:
        futs = {pool.submit(record_one, *j): j[0] for j in js}
        for fut in as_completed(futs):
            rc, name = fut.result()
            print(f"record {name} rc={rc}", flush=True)
            if rc != 0:
                return 1
    for name, mode, t, argv, rd in js:
        op = "VF_SIMT" if mode == "simt" else "VF"
        proc = subprocess.run(
            [sys.executable, str(HERE / "vf_summary.py"), str(rd / "logs"), op],
            capture_output=True, text=True,
        )
        print(f"{name}: {proc.stdout.splitlines()[0] if proc.stdout else 'ERR'}", flush=True)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
