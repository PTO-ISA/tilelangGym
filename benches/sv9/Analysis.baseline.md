# SV9 baseline

No formula matched. The math is a serial top-K selection: K iterations, each
finding the maximum score and, on ties, the minimum index; the winner is
killed with NEG before the next round. None of the four shelf formulas
(dot-product, block-/column-/group-scale) reduce-and-combine like this; the
argmax structure is a reduce plus a second reduce over candidate indices.

Math, in the symbols this note uses:

- `A[E]` float32 scores in; `IdxOut[K]` int32 indices out.
- One element is one score of `A`. VF is the `VF_SIMT` (SIMT) or `VF` (SIMD)
  window, `completion − start + 1`. el/cyc = `E×K / VF`.
- Semantics per round k: `m = max(A)`; `w = min{ i : A[i] = m }`;
  `IdxOut[k] = w`; `A[w] = NEG`. Ties take the smaller index.

Case set: focus shape `E=256`, `K∈{1,8}`, SIMT sweep 128 / 256 / 512 / 1024
(plus the pinned launch config t32 for K=1); SIMD lanes 64, no thread sweep.
E ladder `512 / 1024 / 2048` (K=8) feeds the head-to-head growth check.

## Bodies

- SIMT source: `sv9_topk_e2e.py`, `T.SimtVF(threads=T)`, Ascend backend
  (checkout `~/workspace/tilelang`, main@562cbc7c, prebuilt). Arm `keep`:
  scores and indices stay in fragment registers; the winner is killed in RF.
- SIMD source: `sv9w_topk_e2e.py` (+ generated `sv9w_gen.py`), pure
  `T.SimdVF()` + `T.simd.*` intrinsics, PTO backend (checkout
  `~/workspace/simd_exploration/tilelang`, pto-parallel@ebed0aa4, prebuilt).
  E=256 is four 64-lane strips held in vector registers across K; per round a
  within-strip `vcmax` folded across strips (`vmax`), broadcast `vdupv`,
  `vcmp`/`vsel` candidates on INT_MAX, within-strip `vcmin` folded across
  strips (`vmin`), one scalar store, kill by `vsel` NEG. Drafted from
  `sv9v_topk_e2e.py` (VMI) per the user's instruction.

Both bodies verified against the serial reference: `PASS max_abs=0.000e+00`
(`runs/verify-simt-e256-k8-t32-keep/`, `runs/verify-simd-e256-k8-t64-keep/`).

SIMT core:

```text
scores, idxs in fragment RF (idxs = lane id)
for k in 0..K-1:
    amax = reduce_max(scores)
    cand[i] = idxs[i] if scores[i]==amax else INT_MAX
    best = reduce_min(cand)
    IdxOut[k] = best
    scores[i] = NEG where idxs[i]==best
```

SIMD core (E=256, 4 strips x 64 lanes; strip m holds scores 64m..64m+63):

```text
sv[m] = vld UB strip m ; iv[m] = m*64 + vci arange
for k in 0..K-1:
    top = vdupv( vmax over m of vcmax(sv[m]) )
    cand[m] = vsel(iv[m], INT_MAX, vcmp(sv[m]==top))
    win = vdupv( vmin over m of vcmin(cand[m]) )
    vsts idx_ub[k] = win (scalar lane)
    sv[m] = vsel(NEG, sv[m], vcmp(iv[m]==win))
```

## Focus shape

`E=256`, `K=8` (and `K=1` as the degenerate single-round check). The tile
holds 256 scores; work is E×K = 2048 element-rounds.

## Focus opcodes

From the kernel flow (the work, not address arithmetic or barriers).

SIMT, K=8 t32 (`runs/verify-simt-e256-k8-t32-keep/logs/core0.veccore0.*`):

- `SIMT_FMNMX` / `SIMT_FMNMX_I` — the max reduce work (fp32 max)
- `SIMT_IMNMX` / `SIMT_ISETP` — min-index candidate logic (int min / compare)
- `SIMT_FSETP` — score vs amax compare feeding the select
- `SIMT_SEL` — candidate select (idx vs INT_MAX) and kill select (NEG)
- `SIMT_REDUX` — cross-warp reduce step of max/min
- `SIMT_LDS` / `SIMT_STS` — UB round trip (working-set load; idx store out)

SIMD, K=8 lanes 64 (`runs/sweep-simd-e256-k8-t64-keep/logs/core0.veccore0.*`):

- `RV_VMAX` / `RV_VCMAX` — max tree (within-strip, cross-strip)
- `RV_VMIN` / `RV_VCMIN` — min tree over candidate indices
- `RV_VCMP_EQ` / `RV_VSEL` — equality compare + candidate/kill selects
- `RV_VLD` / `RV_VST` — working-set UB traffic; `RV_VLDS`/`RV_VSTI` scalar
  lane moves for the winner store
- (`RV_SMEM_BAR`, `RV_VLOOP`, `RV_SZEROEXT` are plumbing, not the work)

## Live kernels recorded (bin VF, `runs/rec-*`)

The launch wrap confirmed the sweep: t32 (the case's pinned config) beats
every swept thread at E=256 — 1103 vs 4098. The 128..1024 sweep measured the
fragment-RF pressure, and t32 keeps all 256 scores in one warp's registers.

**Table B1b. SIMT, bin VF.**

| E | K | threads | VF | el/cyc | run |
| --- | ---: | ---: | ---: | ---: | --- |
| 256 | 8 | 32 | 1103 | 1.86 | `runs/rec-simt-e256-k8-t32-keep/` |
| 256 | 8 | 128 | 4123 | 0.50 | `runs/rec-simt-e256-k8-t128-keep/` |
| 256 | 1 | 128 | 613 | 0.42 | `runs/rec-simt-e256-k1-t128-keep/` |
| 512 | 8 | 32 | 1696 | 2.42 | `runs/rec-simt-e512-k8-t32-keep/` |
| 1024 | 8 | 32 | 3313 | 2.47 | `runs/rec-simt-e1024-k8-t32-keep/` |
| 2048 | 8 | 32 | 30756 | 0.53 | `runs/rec-simt-e2048-k8-t32-keep/` (E2048 > RF: spills) |
| 2048 | 8 | 128 | 6286 | 2.61 | `runs/rec-simt-e2048-k8-t128-keep/` |

- **Best SIMT thread: 32** at the focus shape (VF 1103, el/cyc 1.86). The
  t128 sweep line stays as the fragment-pressure sensitivity study.
- E ladder at t32 climbs 1.86 → 2.47 el/cyc through E=1024, then t32
  collapses at E=2048 (RF capacity: 2048 scores over 8 fp32/thread spill to
  UB); t128 carries E=2048 at 2.61 el/cyc.

**Table B2b. SIMD, bin VF (matches the text VF exactly).**

| E | K | VF | el/cyc | run |
| --- | ---: | ---: | ---: | --- |
| 256 | 1 | 210 | 1.22 | `runs/rec-simd-e256-k1-t64-keep/` |
| 256 | 8 | 1582 | 1.29 | `runs/rec-simd-e256-k8-t64-keep/` |
| 512 | 8 | 1846 | 2.22 | `runs/rec-simd-e512-k8-t64-keep/` |
| 1024 | 8 | 2374 | 3.45 | `runs/rec-simd-e1024-k8-t64-keep/` |
| 2048 | 8 | 3662 | 4.47 | `runs/rec-simd-e2048-k8-t64-keep/` |

## Head-to-head (best-vs-best, bin VF)

**Table B3. Best SIMT vs SIMD, K=8.**

| E | SIMT best (VF) | SIMD (VF) | SIMD/SIMT |
| --- | ---: | ---: | ---: |
| 256 | 1103 (t32) | 1582 | 0.70× |
| 512 | 1696 (t32) | 1846 | 0.92× |
| 1024 | 3313 (t32) | 2374 | 1.40× |
| 2048 | 6286 (t128) | 3662 | 1.72× |

- Focus shape: **SIMT wins** (1103 vs 1582). Crossover between E=512 and
  E=1024; by E=2048 SIMD is 1.72× ahead and still climbing (4.47 el/cyc,
  growing with E — no spills), while SIMT saturates around 2.5–2.6 el/cyc.

## SIMT thread sweep

Text VF from the launch dump (`vf_text.py` on `core0.veccore0.*`); the bin
VF needs a recorder wrap and is measured in the uarch stage.

**Table B1. SIMT thread sweep, E=256 K=8 keep.**

| threads | VF (text) | el/cyc | Run |
| --- | ---: | ---: | --- |
| 128 | 4098 | 0.50 | `runs/sweep-simt-e256-k8-t128-keep/logs/` |
| 256 | 4301 | 0.48 | `runs/sweep-simt-e256-k8-t256-keep/logs/` |
| 512 | 5270 | 0.39 | `runs/sweep-simt-e256-k8-t512-keep/logs/` |
| 1024 | 7634 | 0.27 | `runs/sweep-simt-e256-k8-t1024-keep/logs/` |

- Best swept thread: **128** (VF 4098). el/cyc = 2048 / VF. But see Table
  B1b: the pinned t32 config beats the whole sweep at the focus shape.
- Note: the study's 128..1024 ladder per procedure item 4; t32 is outside
  the ladder and wins because the whole tile fits one warp's RF.

## SIMD lanes 64 (K sweep + E ladder)

**Table B2. SIMD, E ladder K=8 keep (lanes 64).**

| E | K | VF (text) | el/cyc | Run |
| --- | ---: | ---: | ---: | --- |
| 256 | 1 | 210 | 1.22 | `runs/sweep-simd-e256-k1-t64-keep/logs/` |
| 256 | 8 | 1582 | 1.29 | `runs/sweep-simd-e256-k8-t64-keep/logs/` |
| 512 | 8 | 1846 | 2.22 | `runs/sweep-simd-e512-k8-t64-keep/logs/` |
| 1024 | 8 | 2374 | 3.45 | `runs/sweep-simd-e1024-k8-t64-keep/logs/` |
| 2048 | 8 | 3662 | 4.47 | `runs/sweep-simd-e2048-k8-t64-keep/logs/` |

- On the focus shape the SIMD VF is 1.4× longer than the recorded SIMT best
  (1582 vs 1103) but 2.6× shorter than the swept t128 line. SIMD pulls ahead
  from E=1024 (Table B3).
