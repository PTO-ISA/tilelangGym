# CF3 — theoretical model (SIMT, thread 512)

Stage model for CF3 SIMT at **E = 2048, K = 8**, best thread **512**
(16 warps). ReCalc = rematerialize parallel index `i` at the compare (no
IndexVec buffer).

**Expected** (single-op lines). Consistency: case Effective ≤ Expected.

| Op | Expected | Source |
| --- | --- | --- |
| LDS.b32 | **95.95 B/cyc** | cited CF1/registry @ t512 |
| IADD_I | **47.08 el/cyc** | climbed CF3 late-PC band @ t512 |
| ISETP | **35.46 el/cyc** | climbed CF3 @ t512 |
| SEL | **26.7 el/cyc** | study ceiling = max case Effective (Base); registry two-select 12.98 is stale for one-select |
| STS | **95.34 B/cyc** | cited CF1/registry @ t512 |

Ideal issues at t512 (ReCalc): LDS **160** (32 float2 scores + 128 scalar
victim loads), ISETP/SEL **512**, STS **32**, IADD_I **192**.

## 1. Kernel flow

```text
GM A(2048), GM Victim(8)
  │ MTE2
  ▼
UB ──► SIMT VF (t512, 16 warps, 4 el/thread):
  │      LDS   scores (float2) + Victim[k]
  │      IADD_I / LEA  remat i
  │      ISETP i == v
  │      SEL   kill ? NEG : score
  │      STS   scores (float2)
  ▼
UB ──► MTE3 ──► GM Out(2048)
```

| Op | dtype | per warp issue | ReCalc issues |
| --- | --- | --- | --- |
| LDS | fp32 / int32 | 256 B float2 / 128 B scalar | 160 |
| IADD_I | int32 | 32 el | 192 |
| ISETP | int32 | 32 el | 512 |
| SEL | fp32 | 32 el | 512 |
| STS | fp32 | 256 B float2 | 32 |

## 2. Theoretical estimation

Compare/select work = **E×K**. LDS/STS Work in §3 = **issued bytes**
(float2 = 256 B, scalar = 128 B). Model terms use unique bytes + E×K.

**Table 2.** Serial model terms.

| Op | work | Expected | term |
| --- | --- | --- | --- |
| LDS | 8224 B (scores + victims) | 95.95 B/cyc | 85.7 cyc |
| IADD_I | 6144 el (issued × 32) | 47.08 el/cyc | 130.5 cyc |
| ISETP | 16384 el | 35.46 el/cyc | 462.0 cyc |
| SEL | 16384 el | 26.7 el/cyc | 613.6 cyc |
| STS | 8192 B | 95.34 B/cyc | 85.9 cyc |
| **full serial** | | | **1377.7 cyc** |

**Table 3.** SIMT theoretical range.

| Bound | role | assumption | cyc |
| --- | --- | --- | --- |
| Dual-issue | **min** | ISETP ‖ SEL; LDS/IADD/STS still serial | **915** |
| Full serial | **max** | all focus terms added | **1378** |

Predicted VF ∈ **[915, 1378]**. Dual-issue = LDS + IADD + max(ISETP, SEL) +
STS = 85.7 + 130.5 + 613.6 + 85.9. ReCalc measures **816** → **below min**
(mem/IADD hide under the compare band more than the dual-issue model
assumes). A tighter floor = SEL-only term **614**; 816 = **1.33×** that
floor / **0.59×** serial max.

### 2.1 Ideal issue counts

| Op | Ideal | Logic | ReCalc | Iss/Ideal |
| --- | --- | --- | --- | --- |
| LDS | 160 | 32 float2 scores + 16×8 victim | 160 | 1.00 |
| IADD_I | 192 | address / remat tax at t512 | 192 | 1.00 |
| ISETP | 512 | (E×K)/32 | 512 | 1.00 |
| SEL | 512 | one SEL per ISETP | 512 | 1.00 |
| STS | 32 | 8192 B ÷ 256 B/issue | 32 | 1.00 |

### 2.2 Reading §3 tables

- **Issues / Ideal / Iss/Ideal** — Table 2.1.
- **Effective / Expected / Eff/Exp** — Work÷Busy vs Expected. **Eff/Exp ≤ 1**.

## 3. Case implementation

### 3.1 ReCalc (Base) — kept

VF **816**. Divergent `if i == v`. Scores in fragment across k.

```text
16 warps × 4 el/thread (float2 packs)
preload scores; for k: remat i; if i==v: NEG; store float2
```

| Op | Issues | Ideal | Iss/Ideal | Busy | Work | Effective | Expected | Eff/Exp | act_med |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| SIMT_LDS | 160 | 160 | 1.00 | 497 | 24576 B | 49.4 B/cyc | 95.95 | 0.51 | 38 |
| SIMT_IADD_I | 192 | 192 | 1.00 | 465 | 6144 el | 13.2 el/cyc | 47.08 | 0.28 | 9 |
| SIMT_ISETP | 512 | 512 | 1.00 | 627 | 16384 el | 26.1 el/cyc | 35.46 | 0.74 | 9 |
| SIMT_SEL | 512 | 512 | 1.00 | 614 | 16384 el | 26.7 el/cyc | 26.7 | 1.00 | 9 |
| SIMT_STS | 32 | 32 | 1.00 | 299 | 8192 B | 27.4 B/cyc | 95.34 | 0.29 | 30 |

LDS Work = 32×256 + 128×128. Hole check: post-`END` blank (~450 ticks);
no mid-body all-warp 0-IPC hole.

Logs: `runs/remat-simt-e2048-k8-t512/logs/`.

![ReCalc t512 Instr IPC](plots/base-remat-t512-instr.png)

![ReCalc t512 Warp IPC](plots/base-remat-t512-warp.png)

### 3.2 Serial (Select) — discarded

VF **972**. `T.Select` rewrite. Same issue counts; LDS/STS busy grew.
Discarded. See `../exploration.md`.

![Serial t512 Instr IPC](plots/serial-t512-instr.png)

### 3.3 Opmatch (victim pre-band) — discarded

VF **1057**. LDS 160→96 but ISETP/SEL busy up. Discarded.

![Opmatch t512 Instr IPC](plots/opmatch-t512-instr.png)

### 3.4 Unroll — tied with ReCalc

VF **816** (same focus busy as Base). `T.unroll(K)` on the ReCalc `if`
body. Not ranked separately; ReCalc remains the kept name.

![Unroll t512 Instr IPC](plots/unroll-t512-instr.png)

## Conclusion metrics

| Schedule | VF | el/cyc | vs dual-min (915) | vs serial (1378) | keep? |
| --- | --- | --- | --- | --- | --- |
| Dual-issue (**min**) | 915 | 2.24 | 1.00 | 0.66 | — |
| **ReCalc (kept)** | **816** | **2.51** | **0.89** | **0.59** | **kept** |
| Unroll | 816 | 2.51 | 0.89 | 0.59 | tied |
| Serial Select | 972 | 2.11 | 1.06 | 0.71 | discarded |
| Opmatch pre-band | 1057 | 1.94 | 1.16 | 0.77 | discarded |
| Full serial (**max**) | 1378 | 1.49 | 1.51 | 1.00 | — |

## 4. Limitations

- SEL Expected is a study ceiling from case Effective (registry two-select
  12.98 understates one-select). Open: climb a one-select microbench.
- Dual-issue min (915) sits above measured 816 — mem/IADD overlap with
  compare is stronger than the dual-issue assumption.
- Post-`END` blank inside VF (retirement).

## 5. Exploration Notes

See `../exploration.md`. Serial / Opmatch discarded; Unroll tied.
