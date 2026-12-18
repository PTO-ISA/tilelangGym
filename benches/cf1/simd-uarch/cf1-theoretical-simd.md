# CF1 — theoretical model (SIMD, lanes 64)

Stage model for CF1 SIMD at **N = 2048, K = 8**, lanes **64** (32 vectors).
Cycle term: `ceil(issues / pops-per-cycle) + latency − 1`. Lines from `simd-uarch.md` (climbed).

**Expected** (capacity / long-burst terms). Consistency: case Effective ≤ Expected.

| Op | Expected | Source |
| --- | --- | --- |
| RV_VLD | 512 B/cyc (2 pop/cyc × 256 B) | climbed offset VLD shape |
| RV_VST | 256 B/cyc (1–2 pop; capacity cite) | climbed; case pairs ~2 |
| RV_VCMP_LT / RV_VCMPS_GT | 62.5 el/cyc (= 16384/262 term) | 1 pop/cyc, act 7, 256 issues |
| RV_VSEL | 62.5 el/cyc | same pipe as VCMP |
| RV_VDUPS | not held | in-kernel act 7 only |

## 1. Kernel flow

```text
GM scores(2048), GM thr(8)
  │ MTE2
  ▼
UB ──► SIMD VF (lanes 64, 32 vectors):
  │      hoist thr[0..7] scalars once
  │      for q in 0..31:
  │        VLD s[q] → VRF
  │        for k in 0..7 (unrolled SSA): VCMPS → VSEL (v stays in RF)
  │        VST out[q]
  ▼
UB ──► MTE3 ──► GM out(2048)
```

**Kept schedule = RF-resident (`rfres`).** Pure TileLang SIMD dialect
(`T.SimdVF` + `tilelang.ascend.language.simd` — `T.simd.vld` / `S.vcmps` /
`S.vsel` / `T.simd.vsts`); not hand PTO, not `T.vmi`. Scores stay in VRF
across k → **no** `RV_SMEM_BAR`. (KEEP’s high-level `T.Parallel`/`T.Select`
on shared is §3.2 — fences + remat.)

**Table 1.** Issue sizes and case counts (VF window).

| Op | el / issue | Ideal | RFRES | KEEP |
| --- | --- | --- | --- | --- |
| RV_VLD | 64 (256 B) | 32 | **32** | 320 |
| RV_VST | 64 | 32 | **32** | 320 |
| RV_VCMP* | 64 | 256 | 256 | 256 |
| RV_VSEL | 64 | 256 | 256 | 256 |
| RV_VDUPS | 64 | 8 | **1** | 9 |
| RV_SMEM_BAR | — | 0 | **0** | 10 |
| RV_SLDI | — | 0 | 8 (thr hoist) | — |
| RV_SZEROEXT | — | 0 | **0** | 8 |

## 2. Theoretical estimation

Unique traffic for the serial sum.

**Table 2.** Serial model terms.

| Op | unique work | issues | line | term |
| --- | --- | --- | --- | --- |
| VLD | 8192 B | 32 | 2 pop/cyc, act 10 | `ceil(32/2)+9 = 25` |
| VST | 8192 B | 32 | 2 pop/cyc, act 10 | `ceil(32/2)+9 = 25` |
| VCMP | 16384 el (N×K) | 256 | 1 pop/cyc, act 7 | `256+6 = 262` |
| VSEL | 16384 el | 256 | 1 pop/cyc, act 7 | `256+6 = 262` |
| VDUPS | 8 vec | 8 | act 7 (in-kernel) | `8+6 = 14` |
| **full serial** | | | | **588 cyc** |

**Table 3.** SIMD theoretical range.

| Bound | role | assumption | cyc |
| --- | --- | --- | --- |
| Overlap | **min** | longest term only (VCMP/VSEL dominate; mem hidden) | **262** |
| Full serial | **max** | all terms added | **588** |

Predicted VF ∈ **[262, 588]**. RFRES measures **411** → **inside range** (1.57× min, 0.70× max).

### 2.1 Ideal vs case issues

| Op | Ideal | RFRES | KEEP | RFRES Iss/Ideal |
| --- | --- | --- | --- | --- |
| VLD | 32 | 32 | 320 | **1.00** |
| VST | 32 | 32 | 320 | **1.00** |
| VCMP | 256 | 256 | 256 | 1.00 |
| VSEL | 256 | 256 | 256 | 1.00 |
| VDUPS | 8 | 1 | 9 | 0.13 (one hoist) |

### 2.2 Reading §3 tables

- **Issues / Ideal / Iss/Ideal** — Table 2.1.
- **Effective / Expected / Eff/Exp** — Work÷Busy vs Expected. VCMP/VSEL Work = N×K.

### 2.3 Plumbing: `RV_SMEM_BAR` and `RV_SZEROEXT`

**`RV_SMEM_BAR`.** Shared-memory fence on the vector pipe. KEEP keeps scores in
**UB shared** inside `SimdVF`, so stash `VLD`/`VST` are shared accesses — barriers
order copy-in / per-k update / copy-out (n=10, busy ≈ 325). RFRES carries the
vector in VRF across k → **zero** `SMEM_BAR`.

**`RV_SZEROEXT`.** Scalar zero-extend for k index address math on KEEP (n=8,
busy ≈ 16). RFRES hard-unrolls k and hoists thr → **zero**.

**`RV_SLDI` on RFRES (n=8, busy ≈ 88).** One scalar load per hoisted threshold.
Not a rate line; cheap vs the old fence tax.

## 3. Case implementation

### 3.1 RFRES (kept)

VF **411**. Pure TileLang SIMD source (`variants/cf1v_pred_thresh_rfres.py`,
`CF1_VARIANT=rfres`): `T.simd.vld` once per vector; k expanded as an SSA
`v = S.vsel(...)` chain (eager builder cannot rebind `v` across `T.serial` /
`T.unroll` For frames); thr scalars hoisted once; `T.simd.vsts` once.

```text
t0..t7 = thr_ub[0..7]; neg = S.vdup(NEG)
for q: v = T.simd.vld(s[q]); k=0..7: v = S.vsel(neg, v, S.vcmps(v, tk)); T.simd.vsts(out[q], v)
```

**Table 4.** RFRES rates.

| Op | Issues | Ideal | Iss/Ideal | Work | Busy | Effective | Expected | Eff/Exp |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| RV_VLD | 32 | 32 | 1.00 | 8192 B | 249 | 32.9 B/cyc | 512 | 0.06 |
| RV_VST | 32 | 32 | 1.00 | 8192 B | 210 | 39.0 B/cyc | 256 | 0.15 |
| RV_VCMPS_GT | 256 | 256 | 1.00 | 16384 el | 278 | 58.9 el/cyc | 62.5 | 0.94 |
| RV_VSEL | 256 | 256 | 1.00 | 16384 el | 278 | 58.9 el/cyc | 62.5 | 0.94 |
| RV_VDUPS | 1 | 8 | 0.13 | 1 vec | 7 | — | not held | — |
| RV_SMEM_BAR | 0 | 0 | — | — | 0 | — | — | — |
| RV_SLDI | 8 | 0 | — | — | 88 | — | — | — |

VF 411 / 262 = **1.57×** overlap min; 411 / 588 = **0.70×** serial max.

VLD/VST Eff/Exp look low because mem is **hidden** under the compare chain
(busy unions sit inside the VCMP/VSEL band) — that is the overlap the min
bound assumes.

**Figure 0.** RFRES Instr IPC. ![RFRES Instr IPC](plots/rfres-k8-instr)

### 3.2 KEEP (archived)

VF **624**. Shared stash; per-(k,q) VLD→VCMP→VSEL→VST; remat Iss/Ideal = 10.

| Op | Issues | Busy | notes |
| --- | --- | --- | --- |
| RV_VLD / VST | 320 / 320 | 539 / 412 | remat each k |
| RV_VCMP_LT / VSEL | 256 / 256 | 288 / 288 | Eff/Exp 0.91 |
| RV_SMEM_BAR | 10 | 325 | shared-stash fences |
| RV_SZEROEXT | 8 | 16 | k index zext |

624 / 588 = **1.06×** serial max (above range from remat + barriers).

**Figure 1.** KEEP Instr IPC. ![KEEP Instr IPC](plots/base-keep-k8-instr)

### 3.3 Kill-direct (discarded)

In-place kill on home `s` (no separate scores scratch). Still **shared** →
SMEM_BAR remains (n=9, busy 298). VF **580** (−44 vs KEEP only). Remat
Iss/Ideal still ~9. Not kept.

### 3.4 Serial / Op-matched / Fragment

- Serial / Op-matched: archived N = 256 no-ops of KEEP. See `../exploration.md`.
- `alloc_fragment` under `SimdVF`: rejected by VerifyParallelToPTO (UB/local only).
- `alloc_local` + `T.Parallel`: semantic check rejects Parallel-indexed local.

**Figure 2.** Op-matched (archived) Instr IPC. ![Opmatch Instr IPC](plots/opmatch-k8-instr)

## Conclusion

Kept: **RFRES** lanes 64, VF **411**. Theoretical range **[262, 588]**; measured
**inside**. Removing shared-stash traffic drops `SMEM_BAR` and remat; compare
pipe Eff/Exp **0.94**.

**Table 5.** Ranking.

| Schedule | VF | el/cyc | vs min (262) | vs max (588) | in range? |
| --- | --- | --- | --- | --- | --- |
| Overlap (**min**) | 262 | 7.82 | 1.00 | 0.45 | — |
| **RFRES (kept)** | **411** | **4.97** | **1.57** | **0.70** | **yes** |
| Full serial (**max**) | 588 | 3.48 | 2.24 | 1.00 | — |
| Kill-direct | 580 | 3.52 | 2.21 | 0.99 | yes |
| KEEP | 624 | 3.28 | 2.38 | 1.06 | no (> max) |

**Table 6.** Effective summary (RFRES).

| Op | Expected | RFRES Eff/Exp |
| --- | --- | --- |
| RV_VLD | 512 B/cyc | 32.9 (0.06, hidden) |
| RV_VST | 256 B/cyc | 39.0 (0.15, hidden) |
| RV_VCMPS_GT | 62.5 el/cyc | 58.9 (0.94) |
| RV_VSEL | 62.5 el/cyc | 58.9 (0.94) |

### Why RFRES is 411 vs [262, 588]

1. **VCMP/VSEL Iss/Ideal = 1.00**, Eff/Exp **0.94** — near the long-burst line.
2. **VLD/VST Iss/Ideal = 1.00** — no stash remat (KEEP was 10×).
3. **`SMEM_BAR` = 0** — RF-carried scores; KEEP’s ~325 busy fence tax gone.
4. Residual above min: outer-`q` dependency chain + 8× SLDI thr hoist (~88 busy)
   prevent a pure 262-cycle overlap floor.

## 4. Limitations

- VDUPS: no pure band; RFRES hoists to 1 issue.
- Short-burst VCMP n=8 rate is the wrong Expected at 256 issues; use 62.5.
- RFRES expands K = 8 in source (SSA cannot rebind `v` across a TIR `For`;
  `T.unroll(..., explicit=True)` still leaves a For frame in the eager builder).
- Not the high-level `T.Parallel`/`T.Select` KEEP surface — that path cannot
  drop `SMEM_BAR` under current SimdVF (shared remat; fragment rejected).
- Serial/Op-matched not re-run at N = 2048.
- Fragment / Parallel-local storage not available under this SimdVF surface.

## 5. Exploration notes

1. VLD/VST/VCMP/VSEL climbed under `runs/mb-simd/`; not re-run for N = 2048.
2. N = 256 Serial/Op-matched no-ops — `../exploration.md`.
3. N = 2048 KEEP: VF 624; `SMEM_BAR` n=10 busy 325; `SZEROEXT` n=8 busy 16.
4. Kill-direct: VF 580; still shared; SMEM_BAR n=9 busy 298.
5. RFRES first cut (thr loaded inside `q`): VF 2892, 256× SLDI — discarded.
6. RFRES kept (thr hoisted): VF **411**; SMEM_BAR 0; VLD/VST 32/32.
