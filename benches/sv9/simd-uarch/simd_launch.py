"""Launch one SIMD CCE .so on the camodel and print PASS.

Arguments: so src_bytes dst_bytes. Same ACL shape as simt-uarch/cce_launch.py
but for a __simd_vf__ body (no thread grid argument in call()).
"""

from __future__ import annotations

import ctypes
import sys
from pathlib import Path

CASE = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(CASE))

import numpy as np  # noqa: E402

import common_pto_harness as harness  # noqa: E402


def main(argv: list[str]) -> int:
    so, src_n, dst_n = argv
    src = np.random.RandomState(8).uniform(0.5, 3.0, int(src_n) // 4).astype(np.float32)
    src_bytes = np.zeros(int(src_n), dtype=np.uint8)
    src_bytes[: min(len(src_bytes), src.nbytes)] = np.frombuffer(src.tobytes(), dtype=np.uint8)[: src_bytes.size]
    dst = np.zeros(int(dst_n), dtype=np.uint8)
    acl = harness._load_acl()
    harness._chk(acl.aclInit(None), "aclInit")
    harness._chk(acl.aclrtSetDevice(0), "aclrtSetDevice")
    lib = ctypes.CDLL(so, mode=ctypes.RTLD_GLOBAL)
    lib.get_last_error.restype = ctypes.c_char_p
    rc = lib.init()
    if rc != 0:
        raise RuntimeError(f"init {rc} {lib.get_last_error()}")
    stream = ctypes.c_void_p()
    src_ptr = ctypes.c_void_p()
    dst_ptr = ctypes.c_void_p()
    lib.call.argtypes = [ctypes.c_void_p, ctypes.c_void_p, ctypes.c_void_p]
    lib.call.restype = ctypes.c_int
    try:
        harness._chk(acl.aclrtCreateStream(ctypes.byref(stream)), "stream")
        harness._chk(acl.aclrtMalloc(ctypes.byref(src_ptr), src_bytes.nbytes, 0), "src")
        harness._chk(acl.aclrtMalloc(ctypes.byref(dst_ptr), dst.nbytes, 0), "dst")
        harness._chk(
            acl.aclrtMemcpy(src_ptr, src_bytes.nbytes, src_bytes.ctypes.data_as(ctypes.c_void_p), src_bytes.nbytes, 1),
            "h2d",
        )
        rc = lib.call(dst_ptr, src_ptr, stream)
        if rc != 0:
            raise RuntimeError(f"call {rc} {lib.get_last_error()}")
        harness._chk(acl.aclrtSynchronizeStream(stream), "sync")
        harness._chk(
            acl.aclrtMemcpy(dst.ctypes.data_as(ctypes.c_void_p), dst.nbytes, dst_ptr, dst.nbytes, 2),
            "d2h",
        )
    finally:
        if src_ptr.value:
            acl.aclrtFree(src_ptr)
        if dst_ptr.value:
            acl.aclrtFree(dst_ptr)
        if stream.value:
            acl.aclrtDestroyStream(stream)
        acl.aclrtResetDevice(0)
        acl.aclFinalize()
    print(f"PASS {Path(so).name} src={src_n} dst={dst_n}", flush=True)
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
