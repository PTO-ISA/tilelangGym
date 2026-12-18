"""CF4 SIMT Serial — multiply band, then the nested if, back to back."""
from __future__ import annotations


def build(E: int, threads: int):
    import tilelang.ascend.language as T

    @T.prim_func
    def main(
        A: T.Tensor((E,), "float32"),
        Scale: T.Tensor((E,), "float32"),
        Lo: T.Tensor((1,), "float32"),
        Hi: T.Tensor((1,), "float32"),
        Y: T.Tensor((E,), "float32"),
    ):
        with T.Kernel(1):
            a_ub = T.alloc_shared((E,), "float32")
            sc_ub = T.alloc_shared((E,), "float32")
            lo_ub = T.alloc_shared((1,), "float32")
            hi_ub = T.alloc_shared((1,), "float32")
            y_ub = T.alloc_shared((E,), "float32")
            T.copy(A, a_ub)
            T.copy(Scale, sc_ub)
            T.copy(Lo, lo_ub)
            T.copy(Hi, hi_ub)
            with T.SimtVF(threads=threads):
                x = T.alloc_fragment((E,), "float32")
                sc = T.alloc_fragment((E,), "float32")
                y = T.alloc_fragment((E,), "float32")
                for i in T.Parallel(E):
                    x[i] = a_ub[i]
                    sc[i] = sc_ub[i]
                for i in T.Parallel(E):
                    y[i] = x[i] * sc[i]
                for i in T.Parallel(E):
                    hi = hi_ub[0]
                    lo = lo_ub[0]
                    if x[i] > hi:
                        y[i] = hi
                    elif x[i] < lo:
                        y[i] = lo
                for i in T.Parallel(E):
                    y_ub[i] = y[i]
            T.copy(y_ub, Y)

    return main
