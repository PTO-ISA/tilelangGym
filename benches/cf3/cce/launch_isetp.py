#!/usr/bin/env python3
"""Launch isetp_s1.so — three int32 vectors, (a==w)?a:b, XOR sink."""

from __future__ import annotations

import ctypes
import os
import sys

import numpy as np

ASC = "/mnt/fluxdata/Ascend/cann_92b2/cann-9.2.0-beta.2"
SIM = f"{ASC}/tools/simulator/Ascend950PR_9599/lib"
_ACL_MEM_MALLOC_HUGE_FIRST = 0
_ACL_MEMCPY_HOST_TO_DEVICE = 1
_ACL_MEMCPY_DEVICE_TO_HOST = 2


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
        ctypes.c_void_p, ctypes.c_size_t, ctypes.c_void_p, ctypes.c_size_t, ctypes.c_int,
    ]
    lib.aclrtMemcpy.restype = ctypes.c_int
    lib.aclrtSynchronizeStream.argtypes = [ctypes.c_void_p]
    lib.aclrtSynchronizeStream.restype = ctypes.c_int
    return lib


def _chk(rc: int, what: str) -> None:
    if rc != 0:
        raise RuntimeError(f"{what} failed {rc}")


def golden(a, b, w, threads, wpt):
    g = np.uint32(a[0])
    sink = np.empty(threads, dtype=np.uint32)
    for tid in range(threads):
        acc = g
        for i in range(wpt):
            idx = tid + i * threads
            val = a[idx] if a[idx] == w[idx] else b[idx]
            acc ^= np.uint32(np.int32(val))
        sink[tid] = acc
    return sink.view(np.int32)


def main() -> int:
    so, threads, wpt = sys.argv[1], int(sys.argv[2]), int(sys.argv[3])
    n = threads * wpt
    rng = np.random.RandomState(2026)
    a = rng.randint(-(2**31), 2**31 - 1, n, dtype=np.int32)
    b = rng.randint(-(2**31), 2**31 - 1, n, dtype=np.int32)
    w = rng.randint(-(2**31), 2**31 - 1, n, dtype=np.int32)
    src = np.concatenate([a, b, w])
    expect = golden(a, b, w, threads, wpt)
    out = np.zeros(threads, dtype=np.int32)

    lib = _load_acl()
    _chk(lib.aclInit(None), "aclInit")
    _chk(lib.aclrtSetDevice(0), "aclrtSetDevice")
    kern = ctypes.CDLL(so)
    _chk(kern.init(), "init")
    kern.get_last_error.restype = ctypes.c_char_p
    kern.call.argtypes = [ctypes.c_void_p, ctypes.c_void_p, ctypes.c_void_p]
    kern.call.restype = ctypes.c_int

    device: list[ctypes.c_void_p] = []
    stream = ctypes.c_void_p()
    try:
        for arr, copy in ((src, True), (out, False)):
            ptr = ctypes.c_void_p()
            _chk(lib.aclrtMalloc(ctypes.byref(ptr), arr.nbytes, _ACL_MEM_MALLOC_HUGE_FIRST), "malloc")
            device.append(ptr)
            if copy:
                _chk(
                    lib.aclrtMemcpy(
                        ptr, arr.nbytes, arr.ctypes.data_as(ctypes.c_void_p), arr.nbytes, _ACL_MEMCPY_HOST_TO_DEVICE
                    ),
                    "h2d",
                )
        _chk(lib.aclrtCreateStream(ctypes.byref(stream)), "stream")
        rc = kern.call(device[1], device[0], stream)
        if rc != 0:
            raise RuntimeError(f"call failed {rc}: {kern.get_last_error()}")
        _chk(lib.aclrtSynchronizeStream(stream), "sync")
        _chk(
            lib.aclrtMemcpy(
                out.ctypes.data_as(ctypes.c_void_p), out.nbytes, device[1], out.nbytes, _ACL_MEMCPY_DEVICE_TO_HOST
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

    if not np.array_equal(out, expect):
        bad = int(np.argmax(out != expect))
        print(f"FAIL isetp t{threads} at {bad} got {out[bad]} expect {expect[bad]}", flush=True)
        return 1
    print(f"PASS isetp t{threads} wpt={wpt}", flush=True)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
