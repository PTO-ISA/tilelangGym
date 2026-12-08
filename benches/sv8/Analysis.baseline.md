# SV8 baseline

Formula match: `group-scale-broadcast`.

Math, in the symbols this note uses:

- `X[R, C]` is the input. TileLang stores it as float16. PTO-DSL stores it as float32.
- `G` is the group width. `CG = C / G`.
- `scale[i, g] = max(1e-6, max |X[i, g*G : (g+1)*G]|)`
- `Out[i, j] = X[i, j] * (1 / scale[i, j // G])`
- One element is one value of `X`. VF is the `VF_SIMT` or `VF` window. el/cyc divides the element count by VF.

Rows do not mix. Groups do not mix.

## Bodies

The baseline arm is `live`. `spill_dist` is in the same source files and is not the baseline.

- SIMT source: `sv8_case3_bcast.py`, `T.SimtVF`, Ascend backend.
- SIMD source: `sv8v_case3_bcast.py`, `T.SimdVF(lanes=64)`, PTO backend. This body replaces the copied SIMT loops. One lane owns one group.
- PTO-DSL source: `sv8d_case3_bcast.py`, included by request. Float32, vector length 64.

SIMT live core:

```text
sf_inv[R, CG] in fragment
for each (i, g):
    m = max |X[i, g*G : (g+1)*G]|
    sf_inv[i, g] = 1 / max(m, 1e-6)
for each (i, g):
    s = sf_inv[i, g]
    for t in 0..G-1:
        Out[i, g*G+t] = fp16(fp32(X[i, g*G+t]) * s)
```

SIMD baseline core. `N = R * (C / G)`. Element `t` of group `n = i*N_groups + g` is stored at `xt[t, n]`.

```text
pack X[R, C] into xt[G, N]
with SimdVF lanes 64:
    scale[n] = absmax over t of xt[t, n]
    inv = 1 / max(scale[n], 1e-6)
    yt[t, n] = xt[t, n] * inv
unpack yt back to Out[R, C]
```

Focus-shape check, PTO backend, lanes 64: max abs difference 0 against the reference.

PTO-DSL live core: each group scale is a size-1 register. Each chunk of 64 columns expands four scales with compare and select, then multiplies the float32 vector.

## Focus shape

`R=64`, `C=128`, `G=16`. One element is one value of `X`. The tile holds `8192` elements.

## Focus opcodes

Taken from the instructions issued inside the VF window on the focus shape.

SIMT, thread 512, `runs/simt-live-r64c128g16-t512/logs/`:

- `SIMT_LDS` loads `X`
- `SIMT_F2F` casts between float16 and float32
- `SIMT_FMNMX` takes the absolute value and the group max
- `SIMT_FDIV_I` forms the reciprocal
- `SIMT_FMUL` multiplies each element by that reciprocal
- `SIMT_STS` stores `Out`

SIMD, lanes 64, `runs/simd-live-r64c128g16-t64/logs/`:

- `RV_VLD` loads the packed group
- `RV_VABS_FP` and `RV_VMAX` form the group absmax
- `RV_VCMP_GT` and `RV_VSEL` apply the `1e-6` floor
- `RV_VDIV` forms the reciprocal
- `RV_VMUL` multiplies each element by that reciprocal
- `RV_VST` stores the packed result

## SIMT thread sweep

`VF` is `completion − start + 1` for the one `VF_SIMT` in the window. Every row matched the reference with max abs 0.

**Table 1. SIMT live thread sweep, focus shape.**

| threads | VF | run |
| --- | ---: | --- |
| 128 | 16032 | `runs/simt-live-r64c128g16-t128/logs/` |
| 256 | 15434 | `runs/simt-live-r64c128g16-t256/logs/` |
| **512** | **15417** | `runs/simt-live-r64c128g16-t512/logs/` |
| 1024 | 17623 | `runs/simt-live-r64c128g16-t1024/logs/` |

The best thread is **512**.

SIMD at lanes 64, same shape: `VF` 917 for the one `VF`. `runs/simd-live-r64c128g16-t64/logs/`.

## Working body

SIMT climb working body is **Warp reduce** (`warp_reduce`), VF **2810**, thread **1024** (G=16 half-warp + `T.warp_reduce_max`). At stock thread 512: VF 3819 vs Pack X 6929. Ladder and discarded tries: `simt-uarch/SV8-theoretical-simt.md`. SIMD climb has not started: `simd-uarch/SV8-theoretical-simd.md`.
