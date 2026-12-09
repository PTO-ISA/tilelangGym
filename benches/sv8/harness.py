"""Compile and launch SV8 on the Ascend 950 camodel.

The case folder is the whole toolchain surface. SIMT is compiled with the
Ascend checkout (target ``ascend``, cython). SIMD and PTO-DSL are compiled
with the PTO checkout (target ``pto``). ``record_one.sh`` picks the interpreter.
"""

from __future__ import annotations

import ctypes
import os
import shutil
import sys
from pathlib import Path

_ASC = "/mnt/fluxdata/Ascend/cann_92b2/cann-9.2.0-beta.2"
_SIM = f"{_ASC}/tools/simulator/Ascend950PR_9599/lib"
_CANN_SITE = f"{_ASC}/python/site-packages"

_ACL_MEM_MALLOC_HUGE_FIRST = 0
_ACL_MEMCPY_HOST_TO_DEVICE = 1
_ACL_MEMCPY_DEVICE_TO_HOST = 2

_OUT: Path | None = None


def _prepare_process_env() -> None:
    """Re-exec once so camodel is visible to later dlopen calls."""
    if os.environ.get("SV_CAMODEL_READY") == "1":
        return
    ld = [item for item in os.environ.get("LD_LIBRARY_PATH", "").split(":") if item]
    ld = [item for item in ld if not item.endswith("/runtime/lib64") and "/Ascend/driver/" not in item]
    os.environ["LD_LIBRARY_PATH"] = ":".join([_SIM, f"{_ASC}/lib64", f"{_ASC}/devlib", *ld])
    os.environ["TL_CAMODEL_LIB"] = _SIM
    os.environ["ASCEND_HOME_PATH"] = _ASC
    os.environ["ASCEND_TOOLKIT_HOME"] = _ASC
    os.environ["ASCEND_OPP_PATH"] = f"{_ASC}/opp"
    os.environ["ASCEND_AICPU_PATH"] = _ASC
    os.environ["TOOLCHAIN_HOME"] = f"{_ASC}/toolkit"
    os.environ["TILELANG_PTODSL_PYTHON"] = sys.executable
    os.environ["TILELANG_DISABLE_CACHE"] = "1"
    os.environ["TILELANG_DISABLE_DATA_RACE_CHECK"] = "1"
    bin_dir = str(Path(sys.executable).resolve().parent)
    extra = f"{bin_dir}:{_ASC}/bin:{_ASC}/tools/ccec_compiler/bin"
    os.environ["PATH"] = extra + ":" + os.environ.get("PATH", "")
    os.environ["SV_CAMODEL_READY"] = "1"
    os.execv(sys.executable, [sys.executable, *sys.argv])


def _drop_cann_site_from_sys_path() -> None:
    """npusim needs cannsim on PYTHONPATH. TileLang must not import it."""
    sys.path[:] = [item for item in sys.path if item != _CANN_SITE and not item.endswith("/python/site-packages")]


def _add_checkout_to_sys_path() -> None:
    """The venv does not install TileLang. The package lives in the checkout that owns ``.venv``."""
    prefix = Path(sys.prefix)
    if prefix.name != ".venv":
        raise RuntimeError(f"expected a checkout .venv, got sys.prefix={prefix}")
    checkout = str(prefix.parent)
    if checkout not in sys.path:
        sys.path.insert(0, checkout)


def set_out(path: str | os.PathLike[str]) -> None:
    global _OUT
    _OUT = Path(path)
    _OUT.mkdir(parents=True, exist_ok=True)


def boot() -> None:
    """Load the camodel runtime. ``_prepare_process_env`` already re-execs."""
    _load_camodel()


def _load_camodel() -> None:
    ctypes.CDLL(os.path.join(os.environ["TL_CAMODEL_LIB"], "libruntime_camodel.so"), mode=ctypes.RTLD_GLOBAL)


def _load_acl():
    _load_camodel()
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


def _import_tilelang():
    import torch

    try:
        torch.utils.rename_privateuse1_backend("npu")
    except RuntimeError:
        pass
    import tilelang

    return tilelang


def _compile(prim, *, target: str, execution_backend: str):
    tilelang = _import_tilelang()
    return tilelang.compile(
        prim,
        target=target,
        out_idx=-1,
        execution_backend=execution_backend,
        pass_configs={"tl.disable_data_race_check": True},
    )


def _write_artifacts(compiled, dest: Path, tag: str) -> str:
    dest.mkdir(parents=True, exist_ok=True)
    so_src = Path(compiled.adapter.libpath)
    so_dst = dest / "kernel.so"
    shutil.copy2(so_src, so_dst)
    source = compiled.get_kernel_source()
    if source:
        (dest / "kernel.cpp").write_text(source)
    (dest / "tag.txt").write_text(tag + "\n")
    return str(so_dst)


def compile_prim(prim, tag: str, target: str = "ascend") -> str | None:
    """Compile ``prim`` and write ``kernel.so`` / ``kernel.cpp`` under ``set_out``."""
    if _OUT is None:
        raise RuntimeError("set_out() was not called")
    execution_backend = "pto" if target == "pto" else "cython"
    acl = _load_acl()
    _chk(acl.aclInit(None), "aclInit")
    _chk(acl.aclrtSetDevice(0), "aclrtSetDevice")
    try:
        compiled = _compile(prim, target=target, execution_backend=execution_backend)
        return _write_artifacts(compiled, _OUT / tag, tag)
    finally:
        acl.aclrtResetDevice(0)
        acl.aclFinalize()


def reference(X, R: int, C: int, G: int):
    """fp32 golden. ``Out[i, j] = X[i, j] / max(absmax(group), 1e-6)``."""
    import numpy as np

    out = np.empty((R, C), dtype=np.float32)
    x32 = np.ascontiguousarray(X).astype(np.float32)
    cg = C // G
    for i in range(R):
        for g in range(cg):
            chunk = x32[i, g * G : (g + 1) * G]
            scale = max(float(np.max(np.abs(chunk))), 1e-6)
            out[i, g * G : (g + 1) * G] = chunk / np.float32(scale)
    return out


def _launch_ptrs(acl, lib, arrays: list, stream) -> list:
    device = []
    for arr in arrays:
        ptr = ctypes.c_void_p()
        _chk(acl.aclrtMalloc(ctypes.byref(ptr), arr.nbytes, _ACL_MEM_MALLOC_HUGE_FIRST), "aclrtMalloc")
        device.append(ptr)
        if arr is not arrays[-1]:
            _chk(
                acl.aclrtMemcpy(
                    ptr,
                    arr.nbytes,
                    arr.ctypes.data_as(ctypes.c_void_p),
                    arr.nbytes,
                    _ACL_MEMCPY_HOST_TO_DEVICE,
                ),
                "h2d",
            )
    nptr = len(device)
    lib.call.argtypes = [ctypes.c_void_p] * (nptr + 1)
    lib.call.restype = ctypes.c_int
    lib.get_last_error.restype = ctypes.c_char_p
    rc = lib.call(*device, stream)
    if rc != 0:
        err = lib.get_last_error()
        raise RuntimeError(f"call failed {rc}: {err}")
    _chk(acl.aclrtSynchronizeStream(stream), "aclrtSynchronizeStream")
    out = arrays[-1]
    _chk(
        acl.aclrtMemcpy(
            out.ctypes.data_as(ctypes.c_void_p),
            out.nbytes,
            device[-1],
            out.nbytes,
            _ACL_MEMCPY_DEVICE_TO_HOST,
        ),
        "d2h",
    )
    return device


def check_tilelang(prim, inputs: list, golden, *, target: str, run_dir: Path, tag: str, atol: float, rtol: float) -> str:
    """Compile, launch, and compare. Writes ``kernel.so`` and ``kernel.cpp`` into ``run_dir``."""
    import numpy as np

    execution_backend = "pto" if target == "pto" else "cython"
    acl = _load_acl()
    _chk(acl.aclInit(None), "aclInit")
    _chk(acl.aclrtSetDevice(0), "aclrtSetDevice")
    device: list = []
    stream = ctypes.c_void_p()
    try:
        compiled = _compile(prim, target=target, execution_backend=execution_backend)
        so = _write_artifacts(compiled, run_dir, tag)
        arrays = [np.ascontiguousarray(arr) for arr in inputs]
        out = np.zeros_like(np.ascontiguousarray(golden))
        arrays.append(out)
        _chk(acl.aclrtCreateStream(ctypes.byref(stream)), "aclrtCreateStream")
        device = _launch_ptrs(acl, compiled.adapter.lib, arrays, stream)
    finally:
        for ptr in device:
            acl.aclrtFree(ptr)
        if stream.value:
            acl.aclrtDestroyStream(stream)
        acl.aclrtResetDevice(0)
        acl.aclFinalize()

    if not np.allclose(out, golden, atol=atol, rtol=rtol):
        diff = float(np.max(np.abs(out.astype(np.float64) - golden.astype(np.float64))))
        raise SystemExit(f"FAIL {tag} max_abs={diff}")
    diff = float(np.max(np.abs(out.astype(np.float64) - golden.astype(np.float64))))
    print(f"PASS {tag} max_abs={diff:.3e} so={so}", flush=True)
    return so


def check_ptodsl(kernel, inputs: list, golden, *, run_dir: Path, tag: str, atol: float = 1e-4, rtol: float = 1e-4) -> None:
    """Launch a ``@pto.jit`` kernel. Arguments are ``(out, *inputs)``."""
    import numpy as np

    run_dir.mkdir(parents=True, exist_ok=True)
    acl = _load_acl()
    _chk(acl.aclInit(None), "aclInit")
    _chk(acl.aclrtSetDevice(0), "aclrtSetDevice")
    compiled = kernel.compile()
    mlir = getattr(compiled, "mlir_text", None)
    if callable(mlir):
        (run_dir / "kernel.mlir").write_text(mlir())
    arrays = [np.ascontiguousarray(arr) for arr in inputs]
    out = np.zeros_like(np.ascontiguousarray(golden))
    stream = ctypes.c_void_p()
    _chk(acl.aclrtCreateStream(ctypes.byref(stream)), "aclrtCreateStream")
    device_in: list = []
    out_ptr = ctypes.c_void_p()
    try:
        for arr in arrays:
            ptr = ctypes.c_void_p()
            _chk(acl.aclrtMalloc(ctypes.byref(ptr), arr.nbytes, _ACL_MEM_MALLOC_HUGE_FIRST), "aclrtMalloc")
            device_in.append(ptr)
            _chk(
                acl.aclrtMemcpy(
                    ptr,
                    arr.nbytes,
                    arr.ctypes.data_as(ctypes.c_void_p),
                    arr.nbytes,
                    _ACL_MEMCPY_HOST_TO_DEVICE,
                ),
                "h2d",
            )
        _chk(acl.aclrtMalloc(ctypes.byref(out_ptr), out.nbytes, _ACL_MEM_MALLOC_HUGE_FIRST), "aclrtMalloc")
        compiled[1, stream](int(out_ptr.value), *[int(ptr.value) for ptr in device_in])
        _chk(acl.aclrtSynchronizeStream(stream), "aclrtSynchronizeStream")
        _chk(
            acl.aclrtMemcpy(
                out.ctypes.data_as(ctypes.c_void_p),
                out.nbytes,
                out_ptr,
                out.nbytes,
                _ACL_MEMCPY_DEVICE_TO_HOST,
            ),
            "d2h",
        )
    finally:
        for ptr in device_in:
            acl.aclrtFree(ptr)
        if out_ptr.value:
            acl.aclrtFree(out_ptr)
        if stream.value:
            acl.aclrtDestroyStream(stream)
        acl.aclrtResetDevice(0)
        acl.aclFinalize()

    if not np.allclose(out, golden, atol=atol, rtol=rtol):
        diff = float(np.max(np.abs(out.astype(np.float64) - golden.astype(np.float64))))
        raise SystemExit(f"FAIL {tag} max_abs={diff}")
    diff = float(np.max(np.abs(out.astype(np.float64) - golden.astype(np.float64))))
    print(f"PASS {tag} max_abs={diff:.3e}", flush=True)
    (run_dir / "tag.txt").write_text(tag + "\n")


def copy_kept_logs(search_root: Path, logs_dir: Path) -> list[str]:
    """Copy the three veccore0 files into ``logs_dir``. ``chip0_instr.bin`` is stored as ``instr.bin``."""
    logs_dir.mkdir(parents=True, exist_ok=True)
    wanted = {
        "core0.veccore0.instr_popped_log.dump": "core0.veccore0.instr_popped_log.dump",
        "core0.veccore0.instr_log.dump": "core0.veccore0.instr_log.dump",
        "instr.bin": "instr.bin",
        "chip0_instr.bin": "instr.bin",
    }
    found: dict[str, Path] = {}
    for path in search_root.rglob("*"):
        if not path.is_file():
            continue
        dest_name = wanted.get(path.name)
        if dest_name is None or dest_name in found:
            continue
        found[dest_name] = path
    copied = []
    for dest_name, src in found.items():
        dest = logs_dir / dest_name
        if dest.exists():
            dest.chmod(0o644)
        shutil.copy2(src, dest)
        copied.append(dest_name)
    return copied


_drop_cann_site_from_sys_path()
_add_checkout_to_sys_path()
_prepare_process_env()
