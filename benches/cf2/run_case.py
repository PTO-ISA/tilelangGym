#!/usr/bin/env python3
"""CF2 case runner — compile / launch / record for the ST study.

Modes:
  compile <simt|simd> <E> <K> <threads> <run_dir>
      Build the kernel from original/, compile+launch+compare (PASS gate),
      write kernel.so / kernel.cpp into <run_dir>.
  launch <simt|simd> <E> <K> <threads> <run_dir>
      Load <run_dir>/kernel.so and launch it (no compile). Standalone ctypes,
      no harness import — this is the process the recorder wraps.
  record <simt|simd> <E> <K> <threads> <run_dir>
      Wrap the launch in `npusim record`, then sweep the three kept
      veccore0 files into <run_dir>/logs/.

SIMT runs under the tilelang checkout venv (target ascend).
SIMD runs under the simd_exploration checkout venv (target pto, VMI body).
"""

from __future__ import annotations

import ctypes
import os
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
WORK = HERE.parent.parent          # .../work
ORIGINALS = HERE / "original"
for _p in (str(WORK), str(ORIGINALS)):
    if _p not in sys.path:
        sys.path.insert(0, _p)

ASC = "/mnt/fluxdata/Ascend/cann_92b2/cann-9.2.0-beta.2"
SIM = f"{ASC}/tools/simulator/Ascend950PR_9599/lib"

# The harnesses build PATH from Path(sys.executable).resolve(); a venv python
# reached through symlinks (python -> python3.12 -> /usr/bin/python3.12) would
# resolve away the venv bin — where ptoas and the PTO toolchain wrappers live.
# Prepend the literal interpreter dir before any harness import (the harness
# re-execs and keeps the existing PATH).
_venv_bin = str(Path(sys.executable).parent)
if _venv_bin and _venv_bin not in os.environ.get("PATH", "").split(":"):
    os.environ["PATH"] = _venv_bin + ":" + os.environ.get("PATH", "")

MODES = ("simt", "simd")

_ACL_MEM_MALLOC_HUGE_FIRST = 0
_ACL_MEMCPY_HOST_TO_DEVICE = 1
_ACL_MEMCPY_DEVICE_TO_HOST = 2


def make_data(E: int, K: int):
    """Deterministic inputs shared by every CF2 run (CF1's pattern)."""
    import numpy as np

    NEG = np.float32(-3.402823e38)
    rng = np.random.RandomState(2026)
    scores = rng.uniform(-3, 3, E).astype(np.float32)
    thresh = rng.uniform(-1, 1, K).astype(np.float32)
    golden = scores.copy()
    for thr in thresh:
        golden = np.where(golden > thr, NEG, golden)
    return scores, thresh, golden


def build_prim(mode: str, E: int, K: int, threads: int):
    """Import the original kernel builder (pulls the right checkout venv)."""
    if mode == "simt":
        import cf2_remat_thresh_kill_shared as m

        return m.build_cf2(E, K, threads)
    else:
        import cf2v_remat_thresh_kill_shared as m

        return m.build_cf2v(E, K, lanes=threads)


def cmd_compile(mode: str, E: int, K: int, threads: int, run_dir: str) -> int:
    run = Path(run_dir)
    run.mkdir(parents=True, exist_ok=True)
    if mode == "simt":
        from common_asc_harness import boot, check_tilelang
    else:
        from common_pto_harness import boot, check_tilelang

    boot()
    prim = build_prim(mode, E, K, threads)
    scores, thresh, golden = make_data(E, K)
    tag = f"remat-e{E}-k{K}-t{threads}-{mode}"
    target = "ascend" if mode == "simt" else "pto"
    so = check_tilelang(
        prim, [scores, thresh], golden,
        target=target, run_dir=run, tag=tag, atol=1e-5, rtol=1e-5,
    )
    print(f"COMPILED {tag} so={so}", flush=True)
    return 0


# --- launch: standalone, the process the recorder wraps ---------------------

def _prepare_launch_env() -> None:
    ld = [p for p in os.environ.get("LD_LIBRARY_PATH", "").split(":") if p]
    ld = [p for p in ld if not p.endswith("/runtime/lib64") and "/Ascend/driver/" not in p]
    os.environ["LD_LIBRARY_PATH"] = ":".join([SIM, f"{ASC}/lib64", f"{ASC}/devlib", *ld])
    os.environ["TL_CAMODEL_LIB"] = SIM
    os.environ["ASCEND_HOME_PATH"] = ASC
    os.environ["ASCEND_TOOLKIT_HOME"] = ASC
    os.environ["ASCEND_OPP_PATH"] = f"{ASC}/opp"
    os.environ["ASCEND_AICPU_PATH"] = ASC
    os.environ["TOOLCHAIN_HOME"] = f"{ASC}/toolkit"
    bin_dir = str(Path(sys.executable).resolve().parent)
    os.environ["PATH"] = f"{bin_dir}:{ASC}/bin:{ASC}/tools/ccec_compiler/bin:" + os.environ.get("PATH", "")


def _load_acl():
    ctypes.CDLL(os.path.join(SIM, "libruntime_camodel.so"), mode=ctypes.RTLD_GLOBAL)
    lib = ctypes.CDLL("libascendcl.so", mode=ctypes.RTLD_GLOBAL)
    for name, arg in [
        ("aclInit", ctypes.c_char_p),
        ("aclFinalize", None),
        ("aclrtSetDevice", ctypes.c_int),
        ("aclrtResetDevice", ctypes.c_int),
    ]:
        fn = getattr(lib, name)
        fn.argtypes = [arg] if arg else []
        fn.restype = ctypes.c_int
    lib.aclrtCreateStream.argtypes = [ctypes.POINTER(ctypes.c_void_p)]
    lib.aclrtCreateStream.restype = ctypes.c_int
    lib.aclrtDestroyStream.argtypes = [ctypes.POINTER(ctypes.c_void_p)]
    lib.aclrtDestroyStream.restype = ctypes.c_int
    lib.aclrtMalloc.argtypes = [ctypes.POINTER(ctypes.c_void_p), ctypes.c_size_t, ctypes.c_int]
    lib.aclrtMalloc.restype = ctypes.c_int
    lib.aclrtFree.argtypes = [ctypes.c_void_p]
    lib.aclrtFree.restype = ctypes.c_int
    lib.aclrtMemcpy.argtypes = [ctypes.c_void_p, ctypes.c_size_t, ctypes.c_void_p, ctypes.c_size_t, ctypes.c_int]
    lib.aclrtMemcpy.restype = ctypes.c_int
    lib.aclrtSynchronizeStream.argtypes = [ctypes.c_void_p]
    lib.aclrtSynchronizeStream.restype = ctypes.c_int
    return lib


def _chk(rc: int, what: str) -> None:
    if rc != 0:
        raise RuntimeError(f"{what} failed {rc}")


def cmd_launch(mode: str, E: int, K: int, threads: int, run_dir: str) -> int:
    import numpy as np

    # Env contract: `record` (or the caller) has already prepared
    # LD_LIBRARY_PATH (npusim prepends the camodel dir in front of SIM —
    # the order decides which simulation model libascendcl resolves, so
    # this process must NOT rebuild it), TL_CAMODEL_LIB and the ASCEND_*
    # vars. Only fall back to the defaults when run standalone.
    if "TL_CAMODEL_LIB" not in os.environ:
        _prepare_launch_env()

    # The model writes the per-core text dumps under CORE_LOG_PATH and the
    # binary instr.bin into its cwd (Simd-Exploration SV3 recipe). Pin both
    # to the run dir so every launch keeps its traces in one place. This
    # runs after npusim's env setup on purpose: the model reads these at
    # dlopen time, inside this process.
    run = Path(run_dir).resolve()
    log_ca = run / "log_ca"
    log_ca.mkdir(parents=True, exist_ok=True)
    os.environ["CAMODEL_LOG_PATH"] = str(log_ca)
    os.environ["CORE_LOG_PATH"] = str(log_ca)
    os.chdir(run)

    so_path = run / "kernel.so"
    scores, thresh, golden = make_data(E, K)
    out = np.zeros_like(golden)
    arrays = [np.ascontiguousarray(scores), np.ascontiguousarray(thresh), out]

    lib = _load_acl()
    _chk(lib.aclInit(None), "aclInit")
    _chk(lib.aclrtSetDevice(0), "aclrtSetDevice")
    kern = ctypes.CDLL(str(so_path))
    kern.call.restype = ctypes.c_int
    kern.get_last_error.restype = ctypes.c_char_p

    device: list[ctypes.c_void_p] = []
    stream = ctypes.c_void_p()
    rc = 1
    try:
        for arr in arrays:
            ptr = ctypes.c_void_p()
            _chk(lib.aclrtMalloc(ctypes.byref(ptr), arr.nbytes, _ACL_MEM_MALLOC_HUGE_FIRST), "aclrtMalloc")
            device.append(ptr)
            if arr is not arrays[-1]:
                _chk(
                    lib.aclrtMemcpy(ptr, arr.nbytes, arr.ctypes.data_as(ctypes.c_void_p), arr.nbytes, _ACL_MEMCPY_HOST_TO_DEVICE),
                    "h2d",
                )
        _chk(lib.aclrtCreateStream(ctypes.byref(stream)), "aclrtCreateStream")
        kern.call.argtypes = [ctypes.c_void_p] * len(device) + [ctypes.c_void_p]
        r = kern.call(*device, stream)
        if r != 0:
            err = kern.get_last_error()
            raise RuntimeError(f"call failed {r}: {err}")
        _chk(lib.aclrtSynchronizeStream(stream), "sync")
        _chk(
            lib.aclrtMemcpy(out.ctypes.data_as(ctypes.c_void_p), out.nbytes, device[-1], out.nbytes, _ACL_MEMCPY_DEVICE_TO_HOST),
            "d2h",
        )
        rc = 0
    finally:
        for ptr in device:
            lib.aclrtFree(ptr)
        if stream.value:
            lib.aclrtDestroyStream(stream)
        lib.aclrtResetDevice(0)
        lib.aclFinalize()

    if rc != 0:
        return 1
    if not np.allclose(out, golden, atol=1e-5, rtol=1e-5):
        diff = float(np.max(np.abs(out.astype(np.float64) - golden.astype(np.float64))))
        print(f"FAIL remat-e{E}-k{K}-t{threads}-{mode} max_abs={diff}", flush=True)
        return 1
    print(f"PASS remat-e{E}-k{K}-t{threads}-{mode}", flush=True)
    return 0


def cmd_record(mode: str, E: int, K: int, threads: int, run_dir: str) -> int:
    run = Path(run_dir).resolve()
    log_ca = run / "log_ca"
    log_ca.mkdir(parents=True, exist_ok=True)
    # The model appends the binary trace into its cwd across record
    # invocations; drop the stale one so every record holds exactly one
    # launch's worth of instructions.
    stale = run / "instr.bin"
    if stale.exists():
        stale.unlink()
    py = sys.executable
    here = str(Path(__file__).resolve())
    inner = f"cd '{run}' && {py} {here} launch {mode} {E} {K} {threads} {run}"
    env = dict(os.environ)
    # The recorder itself must resolve the simulator libs (env.txt recipe):
    # LD_LIBRARY_PATH with SIM first, no silicon runtime / driver paths.
    ld = [p for p in env.get("LD_LIBRARY_PATH", "").split(":") if p]
    ld = [p for p in ld if not p.endswith("/runtime/lib64") and "/Ascend/driver/" not in p]
    env["LD_LIBRARY_PATH"] = ":".join([SIM, f"{ASC}/lib64", f"{ASC}/devlib", *ld])
    env["TL_CAMODEL_LIB"] = SIM
    env["ASCEND_HOME_PATH"] = ASC
    env["ASCEND_TOOLKIT_HOME"] = ASC
    env["ASCEND_OPP_PATH"] = f"{ASC}/opp"
    env["ASCEND_AICPU_PATH"] = ASC
    env["TOOLCHAIN_HOME"] = f"{ASC}/toolkit"
    env["CAMODEL_LOG_PATH"] = str(log_ca)
    env["CORE_LOG_PATH"] = str(log_ca)
    env["TILELANG_DISABLE_CACHE"] = "1"
    # npusim lives in CANN/bin; its decoder needs cannsim importable.
    env["PATH"] = f"{ASC}/bin:" + env.get("PATH", "")
    env["PYTHONPATH"] = f"{ASC}/python/site-packages:" + env.get("PYTHONPATH", "")
    cmd = [
        "npusim", "record", "-s", "Ascend950",
        "-o", str(run / "npusim"), "-g", "-n", "0", inner,
    ]
    proc = subprocess.run(cmd, env=env, capture_output=True, text=True)
    (run / "npusim.log").write_text(proc.stdout + "\n--- stderr ---\n" + proc.stderr)
    body = lambda ln: ln.split("»", 1)[-1].strip()
    tail = list(dict.fromkeys(body(ln) for ln in (proc.stdout + proc.stderr).splitlines() if "PASS" in ln or "FAIL" in ln))
    for ln in tail:
        print(ln, flush=True)

    if mode == "simt":
        from common_asc_harness import copy_kept_logs
    else:
        from common_pto_harness import copy_kept_logs

    copied = copy_kept_logs(run, run / "logs")
    # The two text dumps are a rendering of instr.bin (env.txt: SV1/SV3's
    # popped dump was decoded from instr.bin; SV9's charts read instr.bin
    # directly with the same decoder). The model only writes the text dumps
    # for the log-enabled core set, so regenerate the veccore0 pair from the
    # binary with cannsim's decoder — the trace content is identical.
    bin_path = run / "logs" / "instr.bin"
    if bin_path.exists():
        sys.path.insert(0, f"{ASC}/python/site-packages")
        from cannsim.core.public.instr_decoder import decode_instr_logs_from_file

        sub = [e for e in decode_instr_logs_from_file(bin_path) if e.core == 0 and e.sub == 1]
        sub.sort(key=lambda e: (e.is_popped, e.time))
        for is_popped, name in ((1, "core0.veccore0.instr_popped_log.dump"), (0, "core0.veccore0.instr_log.dump")):
            dst = run / "logs" / name
            dst.write_text("".join(str(e) + "\n" for e in sub if e.is_popped == is_popped))
            if name not in copied:
                copied.append(name)
    missing = [
        n for n in ("core0.veccore0.instr_popped_log.dump", "core0.veccore0.instr_log.dump", "instr.bin")
        if n not in copied
    ]
    if missing:
        print(f"MISSING_LOGS {missing}", flush=True)
        return 1
    print(f"LOGS_OK {run / 'logs'}", flush=True)
    return 0


def main() -> int:
    cmd = sys.argv[1]
    mode, E, K, threads, run_dir = sys.argv[2], int(sys.argv[3]), int(sys.argv[4]), int(sys.argv[5]), sys.argv[6]
    if mode not in MODES:
        raise SystemExit(f"mode must be one of {MODES}")
    if cmd == "compile":
        return cmd_compile(mode, E, K, threads, run_dir)
    if cmd == "launch":
        return cmd_launch(mode, E, K, threads, run_dir)
    if cmd == "record":
        return cmd_record(mode, E, K, threads, run_dir)
    raise SystemExit(f"unknown command {cmd}")


if __name__ == "__main__":
    raise SystemExit(main())
