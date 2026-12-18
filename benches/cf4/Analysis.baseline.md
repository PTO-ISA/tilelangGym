# CF4 baseline — nested if

- Case: one element `x[i]`, scalar bounds `lo` and `hi`, per-element `scale[i]`.
- Math: `y[i] = (x[i] > hi) ? hi : ((x[i] < lo) ? lo : x[i] * scale[i])`.
- Focus shape: **E = 2048**. One launch. `pfat = 5` is host data only.
- SIMT threads swept: 128 / 256 / 512 / 1024. SIMD lanes: 64.

## Formula match

- No formula matched (`block-scale`, `column-scale`, `dot-product`, `group-scale-broadcast`).
- The math is the nested compare above. The in-range path is a multiply. Nothing is reduced or broadcast as a scale of a group.

## Accepted SIMT body

- `src/cf4_nested_if.py`. Ascend, `T.SimtVF`.
- One core:

```text
copy A, Scale, Lo, Hi into UB
with T.SimtVF(threads=T):
  x = fragment(A)
  for i in Parallel(E):
    if x[i] > hi: y[i] = hi
    else if x[i] < lo: y[i] = lo
    else: y[i] = x[i] * scale[i]
  store y
copy y out
```

- Every recorded launch: PASS, `max_abs = 0`.

## Accepted SIMD body

- `src/cf4_simd.py`. PTO, `T.SimdVF`, pure `T.simd` (no `T.Select`, no `T.vmi`).
- The VMI file in `original/` was the reference for this spelling.
- One core. Full VL 64 on every issue. `lo` and `hi` broadcast once.

```text
copy A, Scale, Lo, Hi into UB
with T.SimdVF(lanes=64):
  lo_b, hi_b = broadcast
  for q in serial(E/64):
    x, sc = load
    fat = x * sc
    mid = (x < lo) ? lo : fat
    y = (x > hi) ? hi : mid
    store y
copy y out
```

- PASS, `max_abs = 0`.

## Focus opcodes

- SIMT, from the kernel flow:
  - `SIMT_LDS` — load `x`, `scale`, `lo`, `hi`
  - `SIMT_FSETP` — the two compares
  - `SIMT_FMUL` — the in-range multiply
  - `SIMT_STS` — store `y`
  - `SIMT_BRANCH`, `SIMT_START_DVG`, `SIMT_END_DVG` — the nested `if` lowered to divergence, not to `SIMT_SEL`
- SIMD, same roles on the vector pipe:
  - `RV_VLD` — load `x` and `scale`
  - `RV_VDUPS` — broadcast `lo` and `hi`
  - `RV_VMUL` — the in-range multiply
  - `RV_VCMP_GT`, `RV_VCMP_LT` — the two compares
  - `RV_VSEL` — the two selects
  - `RV_VST` — store `y`
- `SIMT_IADD_I`, `SIMT_MOV`, `END`, `RV_VLOOP`, `RV_PSET` stay out of the uarch sections.

## SIMT thread sweep (E = 2048)

- VF = `VF_SIMT` completion − issue + 1.
- Span = last veccore0 completion − first popped tick + 1.
- Counts are popped issues inside that VF window.
- **Best thread: 512** (VF 740).

| threads | VF (cyc) | span (cyc) | popped | LDS | FSETP | FMUL | STS | BRANCH | START_DVG | END_DVG |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 128 | 1698 | 3848 | 981 | 104 | 188 | 64 | 32 | 64 | 64 | 128 |
| 256 | 1446 | 3604 | 1017 | 112 | 184 | 64 | 32 | 64 | 64 | 128 |
| **512** | **740** | **2865** | **1073** | 128 | 176 | 64 | 32 | 64 | 64 | 128 |
| 1024 | 763 | 2884 | 1185 | 160 | 160 | 64 | 32 | 64 | 64 | 128 |

- `SIMT_FMUL` stays 64 issues at every thread count. `SIMT_SEL` is absent.
- Output rate at the best thread: 2048 / 740 = 2.77 el/cyc.

## SIMD (E = 2048, lanes 64)

- One VF window: **150** cyc. Span 2283. Popped inside VF: 264.
- Issues: `RV_VLD` 64, `RV_VST` 32, `RV_VMUL` 32, `RV_VCMP_GT` 32, `RV_VCMP_LT` 32, `RV_VSEL` 64, `RV_VDUPS` 2.
- Output rate: 2048 / 150 = 13.65 el/cyc.
- 32 vectors. Each vector loads `x` and `scale`, multiplies, compares twice, selects twice, stores once.

## Appendix

- SIMT checkout: `/home/onasismelchiorjeyakumar/workspace/tilelang`, `target="ascend"`, library dated 2026-12-15, not rebuilt.
- SIMD checkout: `/home/onasismelchiorjeyakumar/workspace/simd_exploration/tilelang`, `target="pto"`, library dated 2026-12-03, not rebuilt. PTOAS not used.
- CANN `/mnt/fluxdata/Ascend/cann_92b2/cann-9.2.0-beta.2`. Record uses the npusim Ascend950 camodel (`Ascend950PR_9589`). Text dumps are regenerated from `instr.bin`.
- Kept logs:

| cell | logs |
| --- | --- |
| SIMT t128 | `runs/base-simt-e2048-t128/logs/` |
| SIMT t256 | `runs/base-simt-e2048-t256/logs/` |
| SIMT t512 | `runs/base-simt-e2048-t512/logs/` |
| SIMT t1024 | `runs/base-simt-e2048-t1024/logs/` |
| SIMD lanes 64 | `runs/base-simd-e2048-t64/logs/` |
