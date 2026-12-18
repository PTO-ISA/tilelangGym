# CF3 — theoretical model (SIMD, lanes 64)

Stage model for CF3 SIMD at **E = 2048, K = 8**, lanes **64** (32 vectors).
ReCalc = rematerialize lane index at the compare. Cycle term:
`ceil(issues / pops) + latency − 1`. Shared VLD/VST/VSEL/VDUPS lines cited
from CF1; VCMP_EQ / VCI / SADDI climbed under CF3.

**Expected** (capacity / long-burst terms). Consistency: Effective ≤ Expected.

| Op | Expected | Source |
| --- | --- | --- |
| RV_VLD | 512 B/cyc | CF1 cite (2 pop × 256 B) |
| RV_VST | 256 B/cyc | CF1 cite |
| RV_VCMPS_EQ / RV_VCMP_EQ | 62.5 el/cyc (= 16384/262) | 1 pop/cyc, act 7, 256 issues |
| RV_VSEL | 62.5 el/cyc | same pipe |
| RV_VDUPS | not held | in-kernel act 7 |

## 1. Kernel flow

```text
GM A(2048), GM Victim(8)
  │ MTE2
  ▼
UB ──► SIMD VF (VL=64):
  │      hoist victims + NEG
  │      for q: VLD → remat idx → K× (VCMPS_EQ → VSEL) → VST
  ▼
UB ──► MTE3 ──► GM Out
```

**Kept schedule = RFRES.** CF1 RFRES spelling adapted to index kill
(`variants/cf3v_remat_idx_rfres.py`): one load per vector, K hard-unrolled
SSA select, one store; victims hoisted. **No `RV_SMEM_BAR`.**

| Op | el/issue | Ideal | RFRES | Base ReCalc |
| --- | --- | --- | --- | --- |
| RV_VLD | 64 (256 B) | 32 | **32** | 320 |
| RV_VST | 64 | 32 | **32** | 320 |
| RV_VCMP* | 64 | 256 | 256 | 256 |
| RV_VSEL | 64 | 256 | 256 | 256 |
| RV_VDUPS | 64 | 8 | 33 | 9 |
| RV_SMEM_BAR | — | 0 | **0** | 10 |
| RV_SLDI | — | 0 | 8 | 8 |

## 2. Theoretical estimation

**Table 2.** Serial model terms (ideal mem issues).

| Op | unique work | issues | line | term |
| --- | --- | --- | --- | --- |
| VLD | 8192 B | 32 | 2 pop/cyc, act 10 | `ceil(32/2)+9 = 25` |
| VST | 8192 B | 32 | 2 pop/cyc, act 10 | `ceil(32/2)+9 = 25` |
| VCMP | 16384 el | 256 | 1 pop/cyc, act 7 | `256+6 = 262` |
| VSEL | 16384 el | 256 | 1 pop/cyc, act 7 | `256+6 = 262` |
| VDUPS | ~8 vec | 8 | act 7 | `8+6 = 14` |
| **full serial** | | | | **588 cyc** |

**Table 3.** SIMD theoretical range.

| Bound | role | assumption | cyc |
| --- | --- | --- | --- |
| Overlap | **min** | longest term (VCMP/VSEL); mem hidden | **262** |
| Full serial | **max** | all terms added | **588** |

Predicted VF ∈ **[262, 588]**. RFRES measures **481** → **inside**
(1.84× min, 0.82× max).

### 2.1 Ideal vs case issues

| Op | Ideal | RFRES | Base | RFRES Iss/Ideal |
| --- | --- | --- | --- | --- |
| VLD | 32 | 32 | 320 | **1.00** |
| VST | 32 | 32 | 320 | **1.00** |
| VCMP | 256 | 256 | 256 | 1.00 |
| VSEL | 256 | 256 | 256 | 1.00 |
| SMEM_BAR | 0 | **0** | 10 | — |

### 2.2 Plumbing

**`RV_SMEM_BAR`.** Base keeps scores in shared → fences (n=10, busy **362**).
RFRES carries scores in VRF → **zero**.

**`RV_SLDI`.** RFRES: 8 issues (victim hoist), busy **88** — same tax class
as CF1 thr SLDI.

## 3. Case implementation

### 3.1 RFRES (kept)

VF **481**. Source: `variants/cf3v_remat_idx_rfres.py`.

```text
v0..v7 = Victim[0..7]; neg = vdup(NEG); arange = vci(0)
for q: vec = vld(s[q]); idx = vdup(q*64)+arange
       k=0..7: vec = vsel(neg, vec, vcmps(idx, vk, eq))
       vsts(out[q], vec)
```

| Op | Issues | Ideal | Iss/Ideal | Work | Busy | Effective | Expected | Eff/Exp | act |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| RV_VLD | 32 | 32 | 1.00 | 8192 B | 286 | 28.6 B/cyc | 512 | 0.06 | 10 |
| RV_VST | 32 | 32 | 1.00 | 8192 B | 294 | 27.9 B/cyc | 256 | 0.11 | 10 |
| RV_VCMPS_EQ | 256 | 256 | 1.00 | 16384 el | 325 | 50.4 el/cyc | 62.5 | 0.81 | 7 |
| RV_VSEL | 256 | 256 | 1.00 | 16384 el | 334 | 49.1 el/cyc | 62.5 | 0.78 | 7 |
| RV_VDUPS | 33 | 8 | — | — | 163 | — | not held | — | 7 |
| RV_SLDI | 8 | 0 | — | — | 88 | — | — | — | 11 |
| RV_SMEM_BAR | 0 | 0 | — | — | 0 | — | — | — | — |

VF 481 / 262 = **1.84×** overlap min; 481 / 588 = **0.82×** serial max.
Mem Eff/Exp looks low because busy unions sit inside the compare band
(hidden under overlap min).

Logs: `runs/rfres-simd-e2048-k8-t64/logs/`.

![RFRES l64 Instr IPC](plots/rfres-l64-instr.png)

### 3.2 Opmatch slab-8 — not kept (beaten by RFRES)

VF **541**. Keep-across-K in `alloc_local` slabs of 8. Ideal VLD/VST 32,
but SLDI 32 busy 348. RFRES cuts SLDI 32→8 and VF 541→481.

![Opmatch l64 Instr IPC](plots/opmatch-l64-instr.png)

### 3.3 Base ReCalc — archived

VF **826**. Shared stash; VLD/VST 320; `SMEM_BAR` n=10 busy 362; emits
`RV_VCMP_EQ` (vector–vector) not `VCMPS_EQ`. Above serial max (1.40×)
from remat + fences — same class as CF1 KEEP.

![Base remat l64 Instr IPC](plots/base-remat-l64-instr.png)

### 3.4 Serial — no-op

`kernel.cpp` byte-identical to Base. VF 826. Discarded.

## Conclusion metrics

| Schedule | VF | el/cyc | vs min (262) | vs max (588) | in range? |
| --- | --- | --- | --- | --- | --- |
| Overlap (**min**) | 262 | 7.82 | 1.00 | 0.45 | — |
| **RFRES (kept)** | **481** | **4.26** | **1.84** | **0.82** | **yes** |
| Opmatch slab-8 | 541 | 3.79 | 2.06 | 0.92 | yes |
| Full serial (**max**) | 588 | 3.48 | 2.24 | 1.00 | — |
| Base ReCalc | 826 | 2.48 | 3.15 | 1.40 | no (> max) |

## 4. Limitations

- VDUPS not held as a pure band (CF1 cite).
- RFRES expands K=8 in source (SSA).
- Index remat adds `VCI`/`VADD`/`SADDI` vs CF1 thr-only RFRES — residual
  above 262 includes that + SLDI (~88) + outer-`q` chain.

## 5. Exploration Notes

See `../exploration.md`. Base / Serial / Opmatch recorded; RFRES kept.
