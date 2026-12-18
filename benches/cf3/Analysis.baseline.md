# CF3 baseline — ReCalc index kill

Case: CF3. Scores stay live. Each of K victim indices is compared against the parallel index at the use, and that lane is written to `NEG`. **ReCalc** = rematerialize `i` at the compare (no IndexVec buffer).

All numbers below come from the kept logs in `runs/remat-<mode>-e2048-k8-t<T>/logs/` (the three veccore0 files). VF window = completion − issue + 1 on the paired `VF_SIMT` / `VF` marker. Kernel span = last veccore0 tick − first popped tick + 1. Issue counts are popped issues inside the VF window.

## Formula match

No formula matched (`tilelang/formulas/{block-scale,column-scale,dot-product,group-scale-broadcast}` checked). The math:

```text
scores[i] = A[i]                                          # i in 0..E-1
for k in 0..K-1:  if i == Victim[k]: scores[i] = NEG
Out[i] = scores[i]
```

`NEG = -3.402823e38` (float32 sentinel). `Victim[k]` is an int32 index. The index `i` is rematerialized at the compare.

## Accepted SIMT body

`original/cf3_remat_idx.py` (`build_cf3`). Import is `tilelang.ascend.language` so `T.SimtVF` resolves on the Ascend checkout. One short core:

```text
T.copy(A -> s); T.copy(Victim -> vic_ub)
with T.SimtVF(threads=T):
  scores = frag(s)
  for k in serial(K): v = vic_ub[k]
    for i in Parallel(E): if i == v: scores[i] = NEG
  out_ub = scores
T.copy(out_ub -> Out)
```

## Accepted SIMD body

`original/cf3v_remat_idx.py` (`build_cf3v`). Same import, PTO checkout, `target="pto"`, lanes 64. One short core:

```text
T.copy(A -> s); T.copy(Victim -> vic_ub)
with T.SimdVF(lanes=64):
  scores = shared(s)
  for k in serial(K): v = vic_ub[k]
    for i in Parallel(E): scores[i] = Select(i == v, NEG, scores[i])
  out_ub = scores
T.copy(out_ub -> Out)
```

PASS on every recorded launch, `max_abs=0`.

## Focus opcodes (from the kernel flow)

- SIMT — the kill, plus the index formed at the compare:
  - `SIMT_LDS` — load `scores[i]` and `Victim[k]`
  - `SIMT_IADD_I` — form the parallel index `i` (with `SIMT_LEA`)
  - `SIMT_ISETP` — integer compare `i == v`
  - `SIMT_SEL` — select `NEG` or the kept score
  - `SIMT_STS` — store `scores` out
- SIMD — the same roles on the vector pipe:
  - `RV_VLD` — vector load of `scores` (and the victim)
  - `RV_VCI` — rematerialize the lane index
  - `RV_SADDI` — add that index up to element `i`
  - `RV_VDUPS` — broadcast scalar `Victim[k]`
  - `RV_VCMP_EQ` — compare `i == v`
  - `RV_VSEL` — select `NEG` or the kept score
  - `RV_VST` — vector store of `scores`

Barriers, `END`, `RV_VLOOP`, `RV_SMEM_BAR`, and scalar bookkeeping stay out of the uarch sections.

## Shapes

Case set: **E=2048, K=8** only. **Focus shape: E=2048, K=8.** SIMT threads are 128 / 256 / 512 / 1024. SIMD lanes stay 64.

## SIMT thread sweep (focus shape E=2048, K=8)

| threads | VF window (cyc) | kernel span (cyc) | instr popped | LDS | IADD_I | ISETP | SEL | STS |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 128 | 1700 | 7599 | 1533 | 64 | 100 | 512 | 512 | 32 |
| 256 | 894 | 6791 | 1449 | 96 | 128 | 512 | 512 | 32 |
| **512** | **816** | **6731** | **1617** | 160 | 192 | 512 | 512 | 32 |
| 1024 | 1164 | 7063 | 1953 | 288 | 320 | 512 | 512 | 32 |

**Best thread: 512.** Shortest `VF_SIMT` window (816 cyc). It is not 128 or 256. 256 is the next, 78 cycles longer. `ISETP` and `SEL` stay at 512 issues (one compare and one select per warp per `k`: 64 warps × 8). `LDS` and `IADD_I` grow with the thread count.

t128 also issues 32 `SIMT_ISETP_I` and 32 `SIMT_BRANCH` inside the window. Those two are absent at 256, 512, and 1024.

Logs: `runs/remat-simt-e2048-k8-t128/logs/`, `runs/remat-simt-e2048-k8-t256/logs/`, `runs/remat-simt-e2048-k8-t512/logs/`, `runs/remat-simt-e2048-k8-t1024/logs/`.

## SIMD at lanes 64 (same shape)

| lanes | VF window (cyc) | kernel span (cyc) | instr popped | VLD | VCI | SADDI | VDUPS | VCMP_EQ | VSEL | VST |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 64 | 826 | 6725 | 1752 | 320 | 256 | 256 | 9 | 256 | 256 | 320 |

`VCMP_EQ`, `VSEL`, `VCI`, and `SADDI` are 256 issues: 2048/64 = 32 vectors × 8 passes. `VLD` and `VST` are 320 (the K loop plus the copy in and the copy out). `VDUPS` is 9 (one broadcast of each victim, plus one extra).

Logs: `runs/remat-simd-e2048-k8-t64/logs/`.
