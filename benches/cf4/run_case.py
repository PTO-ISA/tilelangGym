#!/usr/bin/env python3
"""CF4 case runner — compile, launch, and record the nested-if kernels.

  build   <simt|simd> <E> <threads> <run_dir>   compile only
  compile <simt|simd> <E> <threads> <run_dir>   compile, launch, golden
  launch  <simt|simd> <E> <threads> <run_dir>   launch kernel.so (npusim wraps this)
  record  <simt|simd> <E> <threads> <run_dir>   npusim record + three veccore0 logs

SIMT: Ascend checkout, target ascend.
SIMD: PTO checkout, target pto.
CF4_VARIANT selects a climb body (base | serial | opmatch).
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
SRC = HERE / "src"
for _p in (str(WORK), str(SRC)):
    if _p not in sys.path:
        sys.path.insert(0, _p)

ASC = "/mnt/fluxdata/Ascend/cann_92b2/cann-9.2.0-beta.2"
SIM = f"{ASC}/tools/simulator/Ascend950PR_9599/lib"
MODES = ("simt", "simd")
PFAT = 5

_ACL_MEM_MALLOC_HUGE_FIRST = 0
_ACL_MEMCPY_HOST_TO_DEVICE = 1
_ACL_MEMCPY_DEVICE_TO_HOST = 2


def make_data(E: int, pfat: int = PFAT):
    """Host skew from the original CF4 recipe. pfat is not a kernel argument."""
    import numpy as np

    lo = np.float32(-1.0)
    hi = np.float32(1.0)
    rng = np.random.default_rng(14)
    scale = (rng.standard_normal((E,)).astype(np.float32) * 0.5 + 1.0)
    n_fat = max(1, int(round(E * pfat / 100.0)))
    a = np.empty(E, np.float32)
    a[:n_fat] = rng.uniform(-0.99, 0.99, size=n_fat).astype(np.float32)
    n_hi = (E - n_fat) // 2
    a[n_fat : n_fat + n_hi] = rng.uniform(1.01, 3.0, size=n_hi).astype(np.float32)
    a[n_fat + n_hi :] = rng.uniform(-3.0, -1.01, size=E - n_fat - n_hi).astype(np.float32)
    rng.shuffle(a)
    lo_t = np.array([lo], np.float32)
    hi_t = np.array([hi], np.float32)
    golden = np.where(a > hi, hi, np.where(a < lo, lo, a * scale)).astype(np.float32)
    return a, scale, lo_t, hi_t, golden


def build_prim(mode: str, E: int, threads: int):
    variant = os.environ.get("CF4_VARIANT", "base")
    if variant not in ("base", "serial", "opmatch"):
        raise SystemExit(f"unknown CF4_VARIANT {variant}")
    if variant == "base":
        if mode == "simt":
            from cf4_nested_if import build_cf4

            return build_cf4(E, threads)
        from cf4_simd import build_cf4_simd

        return build_cf4_simd(E, threads)
    import importlib

    sys.path.insert(0, str(HERE / "variants"))
    name = {
        ("simt", "serial"): "cf4_serial",
        ("simt", "opmatch"): "cf4_opmatch",
        ("simd", "serial"): "cf4_simd_serial",
        ("simd", "opmatch"): "cf4_simd_opmatch",
    }[(mode, variant)]
    mod = importlib.import_module(name)
    fn = getattr(mod, "build")
    return fn(E, threads)


def _tag(mode: str, E: int, threads: int) -> str:
    variant = os.environ.get("CF4_VARIANT", "base")
    return f"{variant}-{mode}-e{E}-t{threads}"


def _venv_on_path() -> None:
    venv_bin = str(Path(sys.prefix) / "bin")
    os.environ["PATH"] = venv_bin + ":" + os.environ.get("PATH", "")
    os.environ["TILELANG_DISABLE_CACHE"] = "1"


def cmd_build(mode: str, E: int, threads: int, run_dir: str) -> int:
    run = Path(run_dir).resolve()
    log_ca = run / "log_ca"
    log_ca.mkdir(parents=True, exist_ok=True)
    if mode == "simt":
        from common_asc_harness import boot, compile_prim, set_out
    else:
        from common_pto_harness import boot, compile_prim, set_out

    # Camodel dumps land in cwd. Keep them under the run, never the case root.
    _venv_on_path()
    os.environ["CAMODEL_LOG_PATH"] = str(log_ca)
    os.environ["CORE_LOG_PATH"] = str(log_ca)
    os.chdir(log_ca)
    boot()
    set_out(run)
    prim = build_prim(mode, E, threads)
    tag = _tag(mode, E, threads)
    so = compile_prim(prim, tag, target="ascend" if mode == "simt" else "pto")
    src = run / tag / "kernel.so"
    if src.exists():
        shutil.copy2(src, run / "kernel.so")
        cpp = run / tag / "kernel.cpp"
        if cpp.exists():
            shutil.copy2(cpp, run / "kernel.cpp")
    print(f"BUILT {tag} so={so}", flush=True)
    return 0 if so else 1


def cmd_compile(mode: str, E: int, threads: int, run_dir: str) -> int:
    run = Path(run_dir).resolve()
    log_ca = run / "log_ca"
    log_ca.mkdir(parents=True, exist_ok=True)
    if mode == "simt":
        from common_asc_harness import boot, check_tilelang
    else:
        from common_pto_harness import boot, check_tilelang

    _venv_on_path()
    os.environ["CAMODEL_LOG_PATH"] = str(log_ca)
    os.environ["CORE_LOG_PATH"] = str(log_ca)
    os.chdir(log_ca)
    boot()
    prim = build_prim(mode, E, threads)
    a, scale, lo_t, hi_t, golden = make_data(E)
    tag = _tag(mode, E, threads)
    so = check_tilelang(
        prim,
        [a, scale, lo_t, hi_t],
        golden,
        target="ascend" if mode == "simt" else "pto",
        run_dir=run,
        tag=tag,
        atol=1e-4,
        rtol=1e-4,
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
    # Resolve via LD_LIBRARY_PATH. A direct launch puts the 9599 sim first.
    # `npusim record` puts the 9589 camodel first; that is the one that
    # writes instr.bin. Loading 9599 by absolute path skips that log.
    ctypes.CDLL("libruntime_camodel.so", mode=ctypes.RTLD_GLOBAL)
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


def cmd_launch(mode: str, E: int, threads: int, run_dir: str) -> int:
    import numpy as np

    run = Path(run_dir).resolve()
    log_ca = run / "log_ca"
    log_ca.mkdir(parents=True, exist_ok=True)
    # npusim record already points these at its record dir and puts its own
    # camodel first on LD_LIBRARY_PATH. Overwriting either drops instr.bin.
    if "CAMODEL_LOG_PATH" not in os.environ:
        os.environ["CAMODEL_LOG_PATH"] = str(log_ca)
        os.environ["CORE_LOG_PATH"] = str(log_ca)
    os.chdir(run)

    a, scale, lo_t, hi_t, golden = make_data(E)
    out = np.zeros_like(golden)
    arrays = [np.ascontiguousarray(x) for x in (a, scale, lo_t, hi_t, out)]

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

    tag = _tag(mode, E, threads)
    if rc != 0:
        return 1
    if not np.allclose(out, golden, atol=1e-4, rtol=1e-4):
        diff = float(np.max(np.abs(out.astype(np.float64) - golden.astype(np.float64))))
        print(f"FAIL {tag} max_abs={diff}", flush=True)
        return 1
    diff = float(np.max(np.abs(out.astype(np.float64) - golden.astype(np.float64))))
    print(f"PASS {tag} max_abs={diff:.3e}", flush=True)
    return 0


def _keep_logs(run: Path) -> int:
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
        copied.append("instr.bin")
    bin_path = logs / "instr.bin"
    if bin_path.exists():
        ctypes.CDLL("libruntime_camodel.so", mode=ctypes.RTLD_GLOBAL)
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
            copied.append(name)
    missing = [
        n
        for n in (
            "core0.veccore0.instr_popped_log.dump",
            "core0.veccore0.instr_log.dump",
            "instr.bin",
        )
        if not (logs / n).exists() or (logs / n).stat().st_size == 0
    ]
    if missing:
        print(f"MISSING_LOGS {missing}", flush=True)
        return 1
    print(f"LOGS_OK {logs}", flush=True)
    return 0


def _record_env(run: Path) -> dict:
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
    return env


def cmd_record(mode: str, E: int, threads: int, run_dir: str) -> int:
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
    inner = f"cd '{run}' && {py} {here} launch {mode} {E} {threads} {run}"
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
    proc = subprocess.run(cmd, env=_record_env(run), capture_output=True, text=True, cwd=str(run))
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
    # A bare launch has no camodel on the library path. npusim record puts
    # its own camodel first; do not replace that path or the binary log is lost.
    ld = os.environ.get("LD_LIBRARY_PATH", "")
    if "simulator" not in ld and "camodel" not in ld:
        _prepare_launch_env()
        os.execv(sys.executable, [sys.executable, *sys.argv])
    cmd = sys.argv[1]
    if cmd not in ("build", "compile", "launch", "record"):
        raise SystemExit(f"unknown command {cmd}")
    mode, E, threads, run_dir = sys.argv[2], int(sys.argv[3]), int(sys.argv[4]), sys.argv[5]
    if mode not in MODES:
        raise SystemExit(f"mode must be one of {MODES}")
    if cmd == "build":
        return cmd_build(mode, E, threads, run_dir)
    if cmd == "compile":
        return cmd_compile(mode, E, threads, run_dir)
    if cmd == "launch":
        return cmd_launch(mode, E, threads, run_dir)
    return cmd_record(mode, E, threads, run_dir)


if __name__ == "__main__":
    raise SystemExit(main())
