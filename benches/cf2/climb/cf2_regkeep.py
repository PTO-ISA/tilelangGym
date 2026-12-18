#!/usr/bin/env python3
"""CF2 climb try — SIMT register-keep remat (CF1 keep shape).

Base loads s[tid] from shared every pass and stores kills back every pass
(8 LDS + 8 STS round trips per thread). This try keeps the element in a
per-thread register across all K passes: one load up front, compares/kill
in registers, one publish to out_ub at the end (s is never written after
the load). Compiles with the kept no-sync pass config.

Usage: cf2_regkeep.py <E> <K> <threads> <run_dir>
Compile + golden-gate only; recording goes through run_case.py record.
"""
from __future__ import annotations

import ctypes
import sys
from pathlib import Path

import numpy as np

HERE = Path(__file__).resolve().parent
CASE = HERE.parent
WORK = CASE.parents[1]
for _p in (str(WORK), str(CASE)):
    if _p not in sys.path:
        sys.path.insert(0, _p)

import common_asc_harness as harness  # noqa: E402
from run_case import make_data  # noqa: E402

NEG = float(-3.402823e38)


def build_regkeep(E: int, K: int, threads: int):
    import tilelang.ascend.language as T

    @T.prim_func
    def main(
        A: T.Tensor((E,), "float32"),
        Thresh: T.Tensor((K,), "float32"),
        Out: T.Tensor((E,), "float32"),
    ):
        with T.Kernel(1):
            s = T.alloc_shared((E,), "float32")
            thr_ub = T.alloc_shared((K,), "float32")
            out_ub = T.alloc_shared((E,), "float32")
            T.copy(A, s)
            T.copy(Thresh, thr_ub)
            with T.SimtVF(threads=threads):
                # per-thread register home: one load, kill in registers,
                # one publish — no per-pass shared round trip
                val = T.alloc_fragment((E,), "float32")
                for i in T.Parallel(E):
                    val[i] = s[i]
                for k in T.serial(K):
                    thr = thr_ub[k]
                    for i in T.Parallel(E):
                        if val[i] > thr:
                            val[i] = NEG
                for i in T.Parallel(E):
                    out_ub[i] = val[i]
            T.copy(out_ub, Out)

    return main


def main() -> int:
    E, K, threads, run_dir = int(sys.argv[1]), int(sys.argv[2]), int(sys.argv[3]), sys.argv[4]
    harness.boot()

    tilelang = harness._import_tilelang()
    compiled = tilelang.compile(
        build_regkeep(E, K, threads),
        target="ascend",
        out_idx=-1,
        execution_backend="cython",
        pass_configs={
            "tl.disable_data_race_check": True,
            "tl.disable_thread_storage_sync": True,
        },
    )
    run = Path(run_dir)
    so = harness._write_artifacts(compiled, run, f"regkeep-e{E}-k{K}-t{threads}-simt")
    scores, thresh, golden = make_data(E, K)
    out = np.zeros_like(golden)
    arrays = [np.ascontiguousarray(scores), np.ascontiguousarray(thresh), out]
    acl = harness._load_acl()
    harness._chk(acl.aclInit(None), "aclInit")
    harness._chk(acl.aclrtSetDevice(0), "aclrtSetDevice")
    device: list = []
    stream = ctypes.c_void_p()
    try:
        harness._chk(acl.aclrtCreateStream(ctypes.byref(stream)), "aclrtCreateStream")
        device = harness._launch_ptrs(acl, compiled.adapter.lib, arrays, stream)
    finally:
        for ptr in device:
            acl.aclrtFree(ptr)
        if stream.value:
            acl.aclrtDestroyStream(stream)
        acl.aclrtResetDevice(0)
        acl.aclFinalize()

    if not np.allclose(out, golden, atol=1e-5, rtol=1e-5):
        diff = float(np.max(np.abs(out.astype(np.float64) - golden.astype(np.float64))))
        raise SystemExit(f"FAIL regkeep-e{E}-k{K}-t{threads}-simt max_abs={diff}")
    print(f"PASS regkeep-e{E}-k{K}-t{threads}-simt max_abs={float(np.max(np.abs(out - golden))):.3e} so={so}", flush=True)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
