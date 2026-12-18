#!/usr/bin/env python3
"""CF3 case runner — compile, launch, and record the remat-index kernels.

Modes:
  compile <simt|simd> <E> <K> <threads> <run_dir>
      Build from original/, PASS-gate against the golden, write kernel.so
      and kernel.cpp into <run_dir>.
  launch <simt|simd> <E> <K> <threads> <run_dir>
      Load <run_dir>/kernel.so and launch it. This is the process npusim wraps.
  record <simt|simd> <E> <K> <threads> <run_dir>
      Wrap launch in `npusim record`, then keep the three veccore0 files
      in <run_dir>/logs/.

SIMT uses the Ascend checkout venv (target ascend).
SIMD uses the PTO checkout venv (target pto).
"""

from __future__ import annotations

import ctypes
import os
import shutil
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
WORK = HERE.parent.parent  # .../tilelang/work
ORIGINALS = HERE / "original"
for _p in (str(WORK), str(ORIGINALS)):
    if _p not in sys.path:
        sys.path.insert(0, _p)

ASC = "/mnt/fluxdata/Ascend/cann_92b2/cann-9.2.0-beta.2"
SIM = f"{ASC}/tools/simulator/Ascend950PR_9599/lib"

MODES = ("simt", "simd")

_ACL_MEM_MALLOC_HUGE_FIRST = 0
_ACL_MEMCPY_HOST_TO_DEVICE = 1
_ACL_MEMCPY_DEVICE_TO_HOST = 2


def make_data(E: int, K: int):
    """Deterministic scores and K distinct victim indices in 0..E-1."""
    import numpy as np

    neg = np.float32(-3.402823e38)
    rng = np.random.RandomState(2026)
    scores = rng.uniform(-3, 3, E).astype(np.float32)
    victims = rng.choice(E, size=K, replace=False).astype(np.int32)
    golden = scores.copy()
    golden[victims] = neg
    return scores, victims, golden


def build_prim(mode: str, E: int, K: int, threads: int):
    """Import the kernel builder; CF3_VARIANT=serial|opmatch picks climb bodies."""
    variant = os.environ.get("CF3_VARIANT", "remat")
    if mode == "simt":
        if variant == "serial":
            import importlib

            sys.path.insert(0, str(ORIGINALS.parent / "variants"))
            m = importlib.import_module("cf3_remat_idx_serial")
            return m.build_cf3_serial(E, K, threads)
        if variant == "opmatch":
            import importlib

            sys.path.insert(0, str(ORIGINALS.parent / "variants"))
            m = importlib.import_module("cf3_remat_idx_opmatch")
            return m.build_cf3_opmatch(E, K, threads)
        if variant == "unroll":
            import importlib

            sys.path.insert(0, str(ORIGINALS.parent / "variants"))
            m = importlib.import_module("cf3_remat_idx_unroll")
            return m.build_cf3_unroll(E, K, threads)
        import cf3_remat_idx as m

        return m.build_cf3(E, K, threads)
    if variant == "serial":
        import importlib

        sys.path.insert(0, str(ORIGINALS.parent / "variants"))
        m = importlib.import_module("cf3v_remat_idx_serial")
        return m.build_cf3v_serial(E, K, lanes=threads)
    if variant == "opmatch":
        import importlib

        sys.path.insert(0, str(ORIGINALS.parent / "variants"))
        m = importlib.import_module("cf3v_remat_idx_opmatch")
        return m.build_cf3v_opmatch(E, K, lanes=threads)
    if variant == "rfres":
        import importlib

        sys.path.insert(0, str(ORIGINALS.parent / "variants"))
        m = importlib.import_module("cf3v_remat_idx_rfres")
        return m.build_cf3v_rfres(E, K, lanes=threads)
    import cf3v_remat_idx as m

    return m.build_cf3v(E, K, lanes=threads)


def cmd_compile(mode: str, E: int, K: int, threads: int, run_dir: str) -> int:
    run = Path(run_dir).resolve()
    log_ca = run / "log_ca"
    log_ca.mkdir(parents=True, exist_ok=True)
    # Import the harness before chdir. Its first import re-execs the process,
    # and a relative argv only resolves from the caller's cwd.
    if mode == "simt":
        from common_asc_harness import boot, check_tilelang
    else:
        from common_pto_harness import boot, check_tilelang

    # The camodel writes text dumps into the process cwd. Keep them inside
    # this run so a compile cannot clobber the case root. The PTO target
    # invokes `ptoas` from the checkout venv; put that bin on PATH.
    venv_bin = str(Path(sys.prefix) / "bin")
    os.environ["PATH"] = venv_bin + ":" + os.environ.get("PATH", "")
    os.environ["CAMODEL_LOG_PATH"] = str(log_ca)
    os.environ["CORE_LOG_PATH"] = str(log_ca)
    os.chdir(log_ca)
    boot()
    prim = build_prim(mode, E, K, threads)
    scores, victims, golden = make_data(E, K)
    variant = os.environ.get("CF3_VARIANT", "remat")
    tag = f"{variant}-{mode}-e{E}-k{K}-t{threads}"
    target = "ascend" if mode == "simt" else "pto"
    so = check_tilelang(
        prim,
        [scores, victims],
        golden,
        target=target,
        run_dir=run,
        tag=tag,
        atol=1e-5,
        rtol=1e-5,
    )
    print(f"COMPILED {tag} so={so}", flush=True)
    return 0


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
    lib.aclrtDestroyStream.argtypes = [ctypes.c_void_p]
    lib.aclrtDestroyStream.restype = ctypes.c_int
    lib.aclrtMalloc.argtypes = [ctypes.POINTER(ctypes.c_void_p), ctypes.c_size_t, ctypes.c_int]
    lib.aclrtMalloc.restype = ctypes.c_int
    lib.aclrtFree.argtypes = [ctypes.c_void_p]
    lib.aclrtFree.restype = ctypes.c_int
    lib.aclrtMemcpy.argtypes = [
        ctypes.c_void_p,
        ctypes.c_size_t,
        ctypes.c_void_p,
        ctypes.c_size_t,
        ctypes.c_int,
    ]
    lib.aclrtMemcpy.restype = ctypes.c_int
    lib.aclrtSynchronizeStream.argtypes = [ctypes.c_void_p]
    lib.aclrtSynchronizeStream.restype = ctypes.c_int
    return lib


def _chk(rc: int, what: str) -> None:
    if rc != 0:
        raise RuntimeError(f"{what} failed {rc}")


def cmd_launch(mode: str, E: int, K: int, threads: int, run_dir: str) -> int:
    import numpy as np

    if "TL_CAMODEL_LIB" not in os.environ:
        _prepare_launch_env()

    run = Path(run_dir).resolve()
    log_ca = run / "log_ca"
    log_ca.mkdir(parents=True, exist_ok=True)
    os.environ["CAMODEL_LOG_PATH"] = str(log_ca)
    os.environ["CORE_LOG_PATH"] = str(log_ca)
    os.chdir(run)

    scores, victims, golden = make_data(E, K)
    out = np.zeros_like(golden)
    arrays = [np.ascontiguousarray(scores), np.ascontiguousarray(victims), out]

    lib = _load_acl()
    _chk(lib.aclInit(None), "aclInit")
    _chk(lib.aclrtSetDevice(0), "aclrtSetDevice")
    kern = ctypes.CDLL(str(run / "kernel.so"))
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
                    lib.aclrtMemcpy(
                        ptr,
                        arr.nbytes,
                        arr.ctypes.data_as(ctypes.c_void_p),
                        arr.nbytes,
                        _ACL_MEMCPY_HOST_TO_DEVICE,
                    ),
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
            lib.aclrtMemcpy(
                out.ctypes.data_as(ctypes.c_void_p),
                out.nbytes,
                device[-1],
                out.nbytes,
                _ACL_MEMCPY_DEVICE_TO_HOST,
            ),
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

    variant = os.environ.get("CF3_VARIANT", "remat")
    tag = f"{variant}-{mode}-e{E}-k{K}-t{threads}"
    if rc != 0:
        return 1
    if not np.allclose(out, golden, atol=1e-5, rtol=1e-5):
        diff = float(np.max(np.abs(out.astype(np.float64) - golden.astype(np.float64))))
        print(f"FAIL {tag} max_abs={diff}", flush=True)
        return 1
    diff = float(np.max(np.abs(out.astype(np.float64) - golden.astype(np.float64))))
    print(f"PASS {tag} max_abs={diff:.3e}", flush=True)
    return 0


def _keep_logs(run: Path) -> int:
    """Keep the newest instr.bin, then render the veccore0 text pair from it.

    Does not import the shared harness: that import re-execs the process.
    """
    logs = run / "logs"
    logs.mkdir(parents=True, exist_ok=True)
    copied: list[str] = []
    bins = [p for p in run.rglob("instr.bin") if p.is_file() and p.parent != logs]
    if bins:
        newest = max(bins, key=lambda p: p.stat().st_mtime)
        dest = logs / "instr.bin"
        if dest.exists():
            dest.chmod(0o644)
        shutil.copy2(newest, dest)
        if "instr.bin" not in copied:
            copied.append("instr.bin")
    bin_path = logs / "instr.bin"
    if bin_path.exists():
        sys.path.insert(0, f"{ASC}/python/site-packages")
        from cannsim.core.public.instr_decoder import decode_instr_logs_from_file

        sub = [e for e in decode_instr_logs_from_file(bin_path) if e.core == 0 and e.sub == 1]
        sub.sort(key=lambda e: (e.is_popped, e.time))
        for is_popped, name in (
            (1, "core0.veccore0.instr_popped_log.dump"),
            (0, "core0.veccore0.instr_log.dump"),
        ):
            dst = logs / name
            if dst.exists():
                dst.chmod(0o644)
            dst.write_text("".join(str(e) + "\n" for e in sub if e.is_popped == is_popped))
            if name not in copied:
                copied.append(name)
    missing = [
        n
        for n in (
            "core0.veccore0.instr_popped_log.dump",
            "core0.veccore0.instr_log.dump",
            "instr.bin",
        )
        if n not in copied or not (logs / n).exists() or (logs / n).stat().st_size == 0
    ]
    if missing:
        print(f"MISSING_LOGS {missing}", flush=True)
        return 1
    print(f"LOGS_OK {logs}", flush=True)
    return 0


def cmd_record(mode: str, E: int, K: int, threads: int, run_dir: str) -> int:
    run = Path(run_dir).resolve()
    for stale_dir in (run / "log_ca", run / "npusim"):
        if stale_dir.exists():
            shutil.rmtree(stale_dir)
        stale_dir.mkdir(parents=True, exist_ok=True)
    stale = run / "instr.bin"
    if stale.exists():
        stale.unlink()
    py = sys.executable
    here = str(Path(__file__).resolve())
    inner = f"cd '{run}' && {py} {here} launch {mode} {E} {K} {threads} {run}"
    env = dict(os.environ)
    ld = [p for p in env.get("LD_LIBRARY_PATH", "").split(":") if p]
    ld = [p for p in ld if not p.endswith("/runtime/lib64") and "/Ascend/driver/" not in p]
    env["LD_LIBRARY_PATH"] = ":".join([SIM, f"{ASC}/lib64", f"{ASC}/devlib", *ld])
    env["TL_CAMODEL_LIB"] = SIM
    env["ASCEND_HOME_PATH"] = ASC
    env["ASCEND_TOOLKIT_HOME"] = ASC
    env["ASCEND_OPP_PATH"] = f"{ASC}/opp"
    env["ASCEND_AICPU_PATH"] = ASC
    env["TOOLCHAIN_HOME"] = f"{ASC}/toolkit"
    env["CAMODEL_LOG_PATH"] = str(run / "log_ca")
    env["CORE_LOG_PATH"] = str(run / "log_ca")
    env["TILELANG_DISABLE_CACHE"] = "1"
    venv_bin = str(Path(sys.prefix) / "bin")
    env["PATH"] = f"{venv_bin}:{ASC}/bin:" + env.get("PATH", "")
    env["PYTHONPATH"] = f"{ASC}/python/site-packages:" + env.get("PYTHONPATH", "")
    cmd = [
        "npusim",
        "record",
        "-s",
        "Ascend950",
        "-o",
        str(run / "npusim"),
        "-g",
        "-n",
        "0",
        inner,
    ]
    proc = subprocess.run(cmd, env=env, capture_output=True, text=True, cwd=str(run))
    (run / "npusim.log").write_text(proc.stdout + "\n--- stderr ---\n" + proc.stderr)
    blob = proc.stdout + proc.stderr
    if "PASS " not in blob:
        print(blob[-4000:], flush=True)
        print(f"RECORD_FAIL rc={proc.returncode}", flush=True)
        return 1
    for ln in blob.splitlines():
        if "PASS " in ln or "FAIL " in ln:
            print(ln.split("»", 1)[-1].strip(), flush=True)
    return _keep_logs(run)


def build_vmi_prim(op: str, nvec: int):
    """Pure VMI band — same surface as cf3v (PTO target).

    Arms:
      vld / vst / vsel — same shapes CF1 already measured (cite those; do not
      re-run unless a CF3 re-check is needed).
      vcmp_eq — Select(i == scalar) so RV_VCMP_EQ stays live (CF1 climbed LT).
      vci — rematerialize lane index via Select(i == v, …) over the tile.
      vdups — broadcast one scalar per vector (may fold; CF1 found no pure band).
    """
    N = nvec * 64
    import tilelang.ascend.language as T

    @T.prim_func
    def main_three(
        X: T.Tensor((N,), "float32"),
        B: T.Tensor((N,), "float32"),
        C: T.Tensor((N,), "float32"),
        Out: T.Tensor((N,), "float32"),
    ):
        with T.Kernel(1):
            x = T.alloc_shared((N,), "float32")
            b = T.alloc_shared((N,), "float32")
            c = T.alloc_shared((N,), "float32")
            y = T.alloc_shared((N,), "float32")
            T.copy(X, x)
            T.copy(B, b)
            T.copy(C, c)
            with T.SimdVF(lanes=64):
                if op == "vld":
                    for i in T.Parallel(N):
                        y[i] = x[i]
                elif op == "vst":
                    for i in T.Parallel(N):
                        y[i] = T.float32(1.0)
                elif op == "vsel":
                    for i in T.Parallel(N):
                        y[i] = T.Select(x[i] < b[i], b[i], x[i])
                elif op == "vcmp_eq":
                    # equality compare feeding a select — predicate stays live
                    for i in T.Parallel(N):
                        y[i] = T.Select(x[i] == b[i], c[i], x[i])
                elif op == "vci":
                    # remat index i, compare to a fixed in-range victim
                    v = T.int32(3)
                    for i in T.Parallel(N):
                        y[i] = T.Select(i == v, T.float32(-3.402823e38), x[i])
                elif op == "vdups":
                    for v in T.serial(nvec):
                        thr = x[v * 64]
                        for i in T.Parallel(64):
                            y[v * 64 + i] = thr
                else:
                    for i in T.Parallel(N):
                        y[i] = x[i]
            T.copy(y, Out)

    return main_three


def vmi_data(n: int):
    import numpy as np

    rng = np.random.RandomState(2026)
    x = rng.uniform(-3, 3, n).astype(np.float32)
    b = rng.uniform(-3, 3, n).astype(np.float32)
    c = rng.uniform(-3, 3, n).astype(np.float32)
    return x, b, c


def cmd_compile_vmi(op: str, nvec: int, run_dir: str) -> int:
    import numpy as np

    if "common_pto_harness" not in sys.modules:
        # import before chdir — harness re-execs once
        pass
    from common_pto_harness import boot, check_tilelang

    run = Path(run_dir).resolve()
    log_ca = run / "log_ca"
    log_ca.mkdir(parents=True, exist_ok=True)
    venv_bin = str(Path(sys.prefix) / "bin")
    os.environ["PATH"] = venv_bin + ":" + os.environ.get("PATH", "")
    os.environ["CAMODEL_LOG_PATH"] = str(log_ca)
    os.environ["CORE_LOG_PATH"] = str(log_ca)
    boot()
    os.chdir(log_ca)
    prim = build_vmi_prim(op, nvec)
    x, b, c = vmi_data(nvec * 64)
    N = nvec * 64
    if op == "vld":
        golden = x
    elif op == "vst":
        golden = np.ones(N, dtype=np.float32)
    elif op == "vsel":
        golden = np.where(x < b, b, x)
    elif op == "vcmp_eq":
        golden = np.where(x == b, c, x)
    elif op == "vci":
        golden = x.copy()
        golden[3] = np.float32(-3.402823e38)
    elif op == "vdups":
        golden = np.empty(N, dtype=np.float32)
        for v in range(nvec):
            golden[v * 64 : (v + 1) * 64] = x[v * 64]
    else:
        golden = x
    so = check_tilelang(
        prim,
        [x, b, c],
        golden,
        target="pto",
        run_dir=run,
        tag=f"vmi-{op}-n{nvec}",
        atol=1e-5,
        rtol=1e-5,
    )
    print(f"COMPILED vmi-{op}-n{nvec} so={so}", flush=True)
    return 0


def cmd_launch_vmi(op: str, nvec: int, run_dir: str) -> int:
    import numpy as np

    if "TL_CAMODEL_LIB" not in os.environ:
        _prepare_launch_env()
    run = Path(run_dir).resolve()
    log_ca = run / "log_ca"
    log_ca.mkdir(parents=True, exist_ok=True)
    os.environ["CAMODEL_LOG_PATH"] = str(log_ca)
    os.environ["CORE_LOG_PATH"] = str(log_ca)
    os.chdir(run)

    N = nvec * 64
    x, b, c = vmi_data(N)
    out = np.zeros(N, dtype=np.float32)
    arrays = [np.ascontiguousarray(a) for a in (x, b, c, out)]

    lib = _load_acl()
    _chk(lib.aclInit(None), "aclInit")
    _chk(lib.aclrtSetDevice(0), "aclrtSetDevice")
    kern = ctypes.CDLL(str(run / "kernel.so"))
    kern.call.restype = ctypes.c_int
    kern.get_last_error.restype = ctypes.c_char_p

    device: list[ctypes.c_void_p] = []
    stream = ctypes.c_void_p()
    try:
        for arr in arrays:
            ptr = ctypes.c_void_p()
            _chk(lib.aclrtMalloc(ctypes.byref(ptr), arr.nbytes, _ACL_MEM_MALLOC_HUGE_FIRST), "malloc")
            device.append(ptr)
            if arr is not arrays[-1]:
                _chk(
                    lib.aclrtMemcpy(
                        ptr,
                        arr.nbytes,
                        arr.ctypes.data_as(ctypes.c_void_p),
                        arr.nbytes,
                        _ACL_MEMCPY_HOST_TO_DEVICE,
                    ),
                    "h2d",
                )
        _chk(lib.aclrtCreateStream(ctypes.byref(stream)), "stream")
        kern.call.argtypes = [ctypes.c_void_p] * len(device) + [ctypes.c_void_p]
        r = kern.call(*device, stream)
        if r != 0:
            raise RuntimeError(f"call failed {r}: {kern.get_last_error()}")
        _chk(lib.aclrtSynchronizeStream(stream), "sync")
        _chk(
            lib.aclrtMemcpy(
                out.ctypes.data_as(ctypes.c_void_p),
                out.nbytes,
                device[-1],
                out.nbytes,
                _ACL_MEMCPY_DEVICE_TO_HOST,
            ),
            "d2h",
        )
    finally:
        for ptr in device:
            lib.aclrtFree(ptr)
        if stream.value:
            lib.aclrtDestroyStream(stream)
        lib.aclrtResetDevice(0)
        lib.aclFinalize()

    if op == "vld":
        golden = x
    elif op == "vst":
        golden = np.ones(N, dtype=np.float32)
    elif op == "vsel":
        golden = np.where(x < b, b, x)
    elif op == "vcmp_eq":
        golden = np.where(x == b, c, x)
    elif op == "vci":
        golden = x.copy()
        golden[3] = np.float32(-3.402823e38)
    elif op == "vdups":
        golden = np.empty(N, dtype=np.float32)
        for v in range(nvec):
            golden[v * 64 : (v + 1) * 64] = x[v * 64]
    else:
        golden = x
    tag = f"vmi-{op}-n{nvec}"
    if not np.allclose(out, golden, atol=1e-5, rtol=1e-5):
        diff = float(np.max(np.abs(out.astype(np.float64) - golden.astype(np.float64))))
        print(f"FAIL {tag} max_abs={diff}", flush=True)
        return 1
    print(f"PASS {tag}", flush=True)
    return 0


def cmd_record_vmi(op: str, nvec: int, run_dir: str) -> int:
    run = Path(run_dir).resolve()
    for stale_dir in (run / "log_ca", run / "npusim"):
        if stale_dir.exists():
            shutil.rmtree(stale_dir)
        stale_dir.mkdir(parents=True, exist_ok=True)
    stale = run / "instr.bin"
    if stale.exists():
        stale.unlink()
    py = sys.executable
    here = str(Path(__file__).resolve())
    inner = f"cd '{run}' && {py} {here} launch-vmi {op} {nvec} {run}"
    env = dict(os.environ)
    ld = [p for p in env.get("LD_LIBRARY_PATH", "").split(":") if p]
    ld = [p for p in ld if not p.endswith("/runtime/lib64") and "/Ascend/driver/" not in p]
    env["LD_LIBRARY_PATH"] = ":".join([SIM, f"{ASC}/lib64", f"{ASC}/devlib", *ld])
    env["TL_CAMODEL_LIB"] = SIM
    env["ASCEND_HOME_PATH"] = ASC
    env["ASCEND_TOOLKIT_HOME"] = ASC
    env["ASCEND_OPP_PATH"] = f"{ASC}/opp"
    env["ASCEND_AICPU_PATH"] = ASC
    env["TOOLCHAIN_HOME"] = f"{ASC}/toolkit"
    env["CAMODEL_LOG_PATH"] = str(run / "log_ca")
    env["CORE_LOG_PATH"] = str(run / "log_ca")
    env["TILELANG_DISABLE_CACHE"] = "1"
    venv_bin = str(Path(sys.prefix) / "bin")
    env["PATH"] = f"{venv_bin}:{ASC}/bin:" + env.get("PATH", "")
    env["PYTHONPATH"] = f"{ASC}/python/site-packages:" + env.get("PYTHONPATH", "")
    cmd = [
        "npusim",
        "record",
        "-s",
        "Ascend950",
        "-o",
        str(run / "npusim"),
        "-g",
        "-n",
        "0",
        inner,
    ]
    proc = subprocess.run(cmd, env=env, capture_output=True, text=True, cwd=str(run))
    (run / "npusim.log").write_text(proc.stdout + "\n--- stderr ---\n" + proc.stderr)
    blob = proc.stdout + proc.stderr
    if "PASS " not in blob:
        print(blob[-4000:], flush=True)
        print(f"RECORD_FAIL rc={proc.returncode}", flush=True)
        return 1
    for ln in blob.splitlines():
        if "PASS " in ln or "FAIL " in ln:
            print(ln.split("»", 1)[-1].strip(), flush=True)
    return _keep_logs(run)


def main() -> int:
    cmd = sys.argv[1]
    if cmd == "compile-vmi":
        return cmd_compile_vmi(sys.argv[2], int(sys.argv[3]), sys.argv[4])
    if cmd == "launch-vmi":
        return cmd_launch_vmi(sys.argv[2], int(sys.argv[3]), sys.argv[4])
    if cmd == "record-vmi":
        return cmd_record_vmi(sys.argv[2], int(sys.argv[3]), sys.argv[4])
    if cmd not in ("compile", "launch", "record"):
        raise SystemExit(f"unknown command {cmd}")
    mode, E, K, threads, run_dir = (
        sys.argv[2],
        int(sys.argv[3]),
        int(sys.argv[4]),
        int(sys.argv[5]),
        sys.argv[6],
    )
    if mode not in MODES:
        raise SystemExit(f"mode must be one of {MODES}")
    if cmd == "compile":
        return cmd_compile(mode, E, K, threads, run_dir)
    if cmd == "launch":
        return cmd_launch(mode, E, K, threads, run_dir)
    return cmd_record(mode, E, K, threads, run_dir)


if __name__ == "__main__":
    raise SystemExit(main())
