# CF2 baseline — remat + kill-in-shared (publish tax)

Case: CF2. Each pass k rematerializes `scores` from shared, compares against
scalar `thr[k]`, and the kill writes `s[i] = NEG` into shared; a final copy
publishes Out. SIMT (`T.SimtVF`, Ascend) vs SIMD (`T.SimdVF`, PTO).
**Focus size E = 2048** (scores per launch). An earlier pass used E = 256;
that cell was too small for warp occupancy and is archived, not deleted
(`exploration.md` + earlier `flow-note.md` sections).

## Formula match

- No formula matched (`block-scale`, `column-scale`, `dot-product`,
  `group-scale-broadcast` checked).
- Math:

```text
for k in 0..K-1:
  scores[i] = s[i]                              # remat: reload from shared
  s[i] = (scores[i] > thr[k]) ? NEG : s[i]      # kill into the shared home
Out[i] = s[i]
```

- `NEG = -3.402823e38` (float32 sentinel). `thr[k]` is a scalar per pass.
- Case set: **E = 2048**, K ∈ {1, 8}. **Focus shape: E = 2048, K = 8.**

## Accepted SIMT body

Remat, `build_cf2` (`original/cf2_remat_thresh_kill_shared.py`). One short core:

```text
T.copy(A -> s); T.copy(Thresh -> thr_ub)
with T.SimtVF(threads=T):
  scores = frag(E)
  for k in serial(K): thr = thr_ub[k]
    for i in Parallel(E): scores[i] = s[i]           # remat
    for i in Parallel(E): if scores[i] > thr: s[i] = NEG   # predicated STS
  for i in Parallel(E): out_ub[i] = s[i]
T.copy(out_ub -> Out)
```

## Accepted SIMD body

Remat, `build_cf2v` (`original/cf2v_remat_thresh_kill_shared.py`). One short core:

```text
T.copy(A -> s); T.copy(Thresh -> thr_ub)
with T.SimdVF(lanes=64):
  scores = shared(E)
  for k in serial(K): thr = thr_ub[k]
    for i in Parallel(E): scores[i] = s[i]           # remat (VLD+VST)
    for i in Parallel(E): s[i] = Select(scores[i] > thr, NEG, s[i])
  for i in Parallel(E): out_ub[i] = s[i]
T.copy(out_ub -> Out)
```

## Focus opcodes (from the kernel flow)

- SIMT — the kill work plus its remat data movement:
  - `SIMT_LDS` — remat load of `scores[i]` plus `thr[k]` loads
  - `SIMT_FSETP` — fp compare `scores[i] > thr`
  - `SIMT_STS` — predicated kill-store `s[i] = NEG` (no SEL in Base: the
    `if` lowers to a predicated store, unlike CF1's keep)
- SIMD — same roles on the vector pipe:
  - `RV_VLD` — remat / kill load from shared
  - `RV_VDUPS` — broadcast scalar `thr[k]` across lanes
  - `RV_VCMP_LT` — vector fp compare
  - `RV_VSEL` — vector select (keep vs `NEG`)
  - `RV_VST` — vector store to shared

Barriers (`SIMT_BAR_THREAD_BLOCK`, `RV_SMEM_BAR`), address adds, `MOV*`,
`END` stay out of the uarch sections.

## Shapes

- Case set: E = 2048 with K ∈ {1, 8}. **Focus shape: E = 2048, K = 8.**
- One sweep holds E fixed and varies threads; the other holds threads fixed
  and varies K.
- Threads are powers of 2 (32 + 128 / 256 / 512 / 1024).
- SIMD: lanes 64, no thread sweep.

## SIMT thread sweep (focus shape E = 2048, K = 8)

VF window = `VF_SIMT` completion − issue + 1. Kernel span = first popped to
last completion on veccore0. Issue counts are inside the VF window.

| threads | VF window (cyc) | kernel span (cyc) | LDS | FSETP | STS | BAR |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 32 | 10034 | 12151 | 304 | 512 | 544 | 8 |
| 128 | 3604 | 5709 | 320 | 512 | 544 | 32 |
| **256** | **2946** | **5052** | 352 | 512 | 544 | 64 |
| 512 | 2957 | 5067 | 416 | 512 | 544 | 128 |
| 1024 | 2978 | 5103 | 544 | 512 | 544 | 256 |

- **Best thread: 256.** Lowest VF window. t32 is one warp with 64 el/thread
  and is latency-bound (10034 cyc). t512/t1024 add LDS + BAR issues without
  shrinking FSETP/STS (still 512 / 544).
- At E = 2048 the occupancy the single-op LDS cells need (8 warps at t256)
  is in flight; that is why this size replaced E = 256.
- Logs: `runs/simt/remat-e2048-k8-t{32,128,256,512,1024}/logs/` (three
  veccore0 files each).

## Baseline cells at the best thread / SIMD lanes

| run | cell | VF window (cyc) | kernel span (cyc) |
| --- | --- | ---: | ---: |
| SIMT remat, E=2048 K=8, t256 | focus shape | 2946 | 5052 |
| SIMT remat, E=2048 K=1, t256 | K sweep | 793 | 2924 |
| SIMD remat, E=2048 K=8, lanes 64 | focus shape | 5132 | 7235 |
| SIMD remat, E=2048 K=1, lanes 64 | K sweep | 1137 | 3241 |

SIMD focus-opcode counts (issues inside VF window):

| run | VLD | VST | VCMP_LT | VSEL | VDUPS | SMEM_BAR |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| SIMD K=8 | 288 | 544 | 256 | 256 | 9 | 265 |
| SIMD K=1 | 32 | 96 | 32 | 32 | 2 | 64 |

- VST 544 = 256 remat + 256 kill + 32 publish (E/64 = 32 vectors). The math
  without remat names 288 — same doubled-store tax the E=256 pass flagged
  (68 vs 36). Climb target: kill-direct.
- Head-to-head preview (not the conclusion): K=8 SIMT 2946 vs SIMD 5132;
  K=1 SIMT 793 vs SIMD 1137. Remat's shared round-trip tax hits SIMD harder
  at K=8 (SMEM_BAR busy + doubled VST), consistent with the archived E=256
  pass.
- Archived E = 256 baseline lives in `exploration.md` (best was also t256,
  VF 757 / SIMD 846).
