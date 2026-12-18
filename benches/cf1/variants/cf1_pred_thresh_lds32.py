#!/usr/bin/env python3
"""ST-CF1 LDS32 — Opmatch stages, scalar coalesced LDS.b32 (exploration).

A never-taken ``if`` after each load blocks float2 packing so codegen
emits ``tid + i*threads`` scalar loads (128 B/warp) instead of float2
(256 B/warp). VF 1000 vs Opmatch 620 — not the final schedule; kept as
theoretical §3.7 exploration.
"""
from __future__ import annotations

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))

from common_asc_harness import NEG, boot, set_out  # noqa: E402


def build_cf1_lds32(E: int, K: int, threads: int):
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
                thr_f = T.alloc_fragment((K,), "float32")
                for k in T.Parallel(K):
                    thr_f[k] = thr_ub[k]
                # load + never-taken if: blocks float2 packing (Select still
                # vectorizes); same path as fused pipeline → tid+i*threads
                for i in T.Parallel(E):
                    scores[i] = s[i]
                    if scores[i] < scores[i]:
                        scores[i] = NEG
                for k in T.serial(K):
                    thr = thr_f[k]
                    for i in T.Parallel(E):
                        if scores[i] > thr:
                            scores[i] = NEG
                for i in T.Parallel(E):
                    out_ub[i] = scores[i]
            T.copy(out_ub, Out)

    return main


def compile_lds32(E: int, K: int, threads: int, run_dir: Path) -> str:
    import shutil

    import torch

    try:
        torch.utils.rename_privateuse1_backend("npu")
    except RuntimeError:
        pass

    import tilelang
    from common_asc_harness import _chk, _load_acl

    boot()
    acl = _load_acl()
    _chk(acl.aclInit(None), "aclInit")
    _chk(acl.aclrtSetDevice(0), "aclrtSetDevice")
    run_dir = Path(run_dir)
    run_dir.mkdir(parents=True, exist_ok=True)
    try:
        prim = build_cf1_lds32(E, K, threads)
        compiled = tilelang.compile(
            prim,
            target="ascend",
            out_idx=-1,
            execution_backend="cython",
            pass_configs={"tl.disable_data_race_check": True},
        )
        src = compiled.get_kernel_source() or ""
        (run_dir / "kernel.cpp").write_text(src)
        shutil.copy2(compiled.adapter.libpath, run_dir / "kernel.so")
        (run_dir / "tag.txt").write_text(f"lds32-e{E}-k{K}-t{threads}\n")
        return str(run_dir / "kernel.so")
    finally:
        acl.aclrtResetDevice(0)
        acl.aclFinalize()


def main():
    set_out("/tmp/st_simtvf_lds32")
    E = int(sys.argv[1]) if len(sys.argv) > 1 else 2048
    K = int(sys.argv[2]) if len(sys.argv) > 2 else 8
    threads = int(sys.argv[3]) if len(sys.argv) > 3 else 256
    run = Path(sys.argv[4]) if len(sys.argv) > 4 else Path(
        f"runs/simt/lds32-e{E}-k{K}-t{threads}"
    )
    so = compile_lds32(E, K, threads, run)
    src = (run / "kernel.cpp").read_text()
    print("SO", so)
    print("float2_count", src.count("float2"))
    start = src.find("__simt_vf__")
    print(src[start : start + 2200])
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
