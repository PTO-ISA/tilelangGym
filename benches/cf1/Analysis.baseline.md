# CF1 baseline — thresh kill, KEEP schedule

Case: CF1. One `T.Parallel` loop with a real `if` on SIMT (`T.SimtVF`, Ascend
backend) vs the mask-select twin on SIMD (`T.SimdVF`, PTO backend).
**Focus size N = 2048** (scores per launch). An earlier pass used N = 256;
that cell was too small for warp occupancy and is archived, not deleted
(exploration + ANALYSIS appendix).

## Formula match

- No formula matched (`block-scale`, `column-scale`, `dot-product`,
  `group-scale-broadcast` checked).
- Math:

```text
for k in 0..K-1:  scores[i] = (scores[i] > thr[k]) ? NEG : scores[i]     # i in 0..N-1
Out[i] = scores[i]
```

- `NEG = -3.402823e38` (float32 -inf sentinel). `thr[k]` is a scalar per pass.
- Case set: **N = 2048**, K ∈ {1, 8}. **Focus shape: N = 2048, K = 8.**

## Accepted SIMT body

KEEP, `build_cf1`. One short core:

```text
T.copy(A -> s); T.copy(Thresh -> thr_ub)
with T.SimtVF(threads=T):
  scores = frag(s)
  for k in serial(K): thr = thr_ub[k]
    for i in Parallel(N): if scores[i] > thr: scores[i] = NEG
  out_ub = scores
T.copy(out_ub -> Out)
```

## Accepted SIMD body

KEEP, `build_cf1v`. One short core:

```text
T.copy(A -> s); T.copy(Thresh -> thr_ub)
with T.SimdVF(lanes=64):
  scores = shared(s)
  for k in serial(K): thr = thr_ub[k]
    for i in Parallel(N): scores[i] = Select(scores[i] > thr, NEG, scores[i])
  out_ub = scores
T.copy(out_ub -> Out)
```

## Focus opcodes (from the kernel flow)

- SIMT — the kill work plus its window data movement:
  - `SIMT_LDS` — load `scores[i]` / `thr[k]` from shared
  - `SIMT_FSETP` — fp compare `scores[i] > thr`
  - `SIMT_SEL` — predicated select (keep vs `NEG`)
  - `SIMT_STS` — store result to shared
- SIMD — same roles on the vector pipe:
  - `RV_VLD` — vector load from shared
  - `RV_VDUPS` — broadcast scalar `thr[k]` across lanes
  - `RV_VCMP_LT` — vector fp compare
  - `RV_VSEL` — vector select (keep vs `NEG`)
  - `RV_VST` — vector store to shared

Barriers, address adds, `MOV*`, `END` stay out of the uarch sections.

## Shapes

- Case set: N = 2048 with K ∈ {1, 8}. **Focus shape: N = 2048, K = 8.**
- One sweep holds N fixed and varies threads; the other holds threads fixed
  and varies K.
- Threads are powers of 2 (32 + 128 / 256 / 512 / 1024).
- SIMD: lanes 64, no thread sweep.

## SIMT thread sweep (focus shape N = 2048, K = 8)

VF window = `VF_SIMT` completion − issue + 1. Kernel span = first popped to
last completion on veccore0.

| threads | VF window (cyc) | kernel span (cyc) | popped in VF | LDS | FSETP | SEL | STS |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 32 | 7877 | 13770 | 2284 | 40 | 512 | 512 | 32 |
| 128 | 1215 | 7133 | 1409 | 64 | 512 | 512 | 32 |
| **256** | **648** | **6566** | **1329** | 96 | 512 | 512 | 32 |
| 512 | 745 | 6654 | 1505 | 160 | 512 | 512 | 32 |
| 1024 | 869 | 6774 | 1857 | 288 | 512 | 512 | 32 |

- **Best thread: 256.** Lowest VF window. t32 is one warp with 64 el/thread
  and is latency-bound (7877 cyc). t512/t1024 add LDS issues without shrinking
  FSETP/SEL (still 512+512).
- At N = 2048 the occupancy the single-op LDS cells need (8 warps at t256) is
  in flight; that is why this size replaced N = 256.

## Baseline cells at the best thread / SIMD lanes

| run | cell | VF window (cyc) | kernel span (cyc) |
| --- | --- | --- | --- |
| SIMT keep, N=2048 K=8, t256 | focus shape | 648 | 6566 |
| SIMT keep, N=2048 K=1, t256 | K sweep | 619 | 6558 |
| SIMD keep, N=2048 K=8, lanes 64 | focus shape | 624 | 6510 |
| SIMD keep, N=2048 K=1, lanes 64 | K sweep | 190 | 6100 |

- SIMT K=1 (619) is close to SIMT K=8 (648): at t256 the window is occupancy +
  launch, not a post-`END` drain dominating K=1 (that drain was the N=256
  anomaly, archived).
- Head-to-head preview (not the conclusion): K=8 SIMT 648 vs SIMD 624; K=1
  SIMT 619 vs SIMD 190.
