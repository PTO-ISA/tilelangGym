#!/usr/bin/env python3
"""CF2 climb try — SIMT no-sync (tl.disable_thread_storage_sync).

The Base kernel source (runs/simt/remat-e256-k8-t256/kernel.cpp) shows
asc_syncthreads() inside the k-loop (8 barriers) although every thread touches
only its own s[threadIdx.x] (thr_ub read-only, out_ub written 1:1). This try
enables the sanctioned pass opt-in and re-checks PASS.

Usage: cf2_nosync.py <E> <K> <threads> <run_dir>
Compile + golden-gate only; recording goes through the SIMT .venv npusim env.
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


def build_nosync(E: int, K: int, threads: int):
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
                scores = T.alloc_fragment((E,), "float32")
                for k in T.serial(K):
                    thr = thr_ub[k]
                    for i in T.Parallel(E):
                        scores[i] = s[i]
                    for i in T.Parallel(E):
                        if scores[i] > thr:
                            s[i] = NEG
                for i in T.Parallel(E):
                    out_ub[i] = s[i]
            T.copy(out_ub, Out)

    return main


def main() -> int:
    E, K, threads, run_dir = int(sys.argv[1]), int(sys.argv[2]), int(sys.argv[3]), sys.argv[4]
    harness.boot()

    tilelang = harness._import_tilelang()
    compiled = tilelang.compile(
        build_nosync(E, K, threads),
        target="ascend",
        out_idx=-1,
        execution_backend="cython",
        pass_configs={
            "tl.disable_data_race_check": True,
            "tl.disable_thread_storage_sync": True,
        },
    )
    run = Path(run_dir)
    so = harness._write_artifacts(compiled, run, f"nosync-e{E}-k{K}-t{threads}-simt")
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
        raise SystemExit(f"FAIL nosync-e{E}-k{K}-t{threads}-simt max_abs={diff}")
    print(f"PASS nosync-e{E}-k{K}-t{threads}-simt max_abs={float(np.max(np.abs(out - golden))):.3e} so={so}", flush=True)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
