# CF3 — ST analysis

Case CF3: index kill with **ReCalc** semantics (rematerialize parallel
index `i` at the compare; no IndexVec buffer),
`scores[i] = (i == Victim[k]) ? NEG : scores[i]`, on Ascend.
**E = 2048** scores per launch (the published focus), **K = 8** victims.
No formula matched. Both modes ran: SIMT (`T.SimtVF` + divergent `if`,
Ascend) and SIMD (`T.SimdVF` + TileLang SIMD dialect, PTO). Hand-written
skipped. Theoretical model and roof: requested. Single-opcode studies and
staged models live in the two uarch folders (named in the appendix).

Naming: **ReCalc** = old “remat_idx”; **IndexVec** = unused KEEP-idxs
alternative (not measured). CF1’s “KEEP scores” ≠ IndexVec.

## 1. Test-case design

- Formula: per pass `k`, kill the element at victim index:
  `scores[i] = (i == Victim[k]) ? NEG : scores[i]` for `i` in `0..E-1`;
  `NEG = -3.402823e38`. Index `i` is recomputed at the compare.
- One element is one fp32 score; VF is the `VF_SIMT` / `VF` window,
  completion − issue + 1; el/cyc = E ÷ VF.
- Case set: **E = 2048, K = 8** only. **Focus shape: E = 2048, K = 8.**
- **Best thread: 512** — winner of the SIMT thread sweep (VF 816 vs
  1700 / 894 / 1164). Every SIMT chart and table below is at t512.
- SIMD runs at full vector length lanes 64; no thread sweep.
- Shared single-op lines for LDS/STS/VLD/VST/VSEL/VDUPS cited from CF1 /
  registry; CF3 climbed IADD_I, ISETP, VCMP_EQ, VCI, SADDI.

## 2. Layout and schedule

- **SIMT — ReCalc (base / kept), t512.** Sixteen warps. Thread `t` holds
  4 scores via float2 packs. Copy-in; per k remat `i` and divergent `if`;
  store-back once. VF **816**.
- **SIMT — Unroll.** Same owners; `T.unroll(K)`. VF **816** (tied with
  ReCalc; same focus busy). ReCalc kept as the ranked name.
- **SIMD — ReCalc (base), lanes 64.** High-level `T.Parallel`/`T.Select`
  on shared: remat VLD each k. VF **826**; `RV_SMEM_BAR` n=10, busy 362.
- **SIMD — RFRES (kept), lanes 64.** Pure TileLang SIMD (`T.simd.vld` /
  `S.vcmps` / `S.vsel` / `T.simd.vsts`): one load per vector, k as SSA
  chain in VRF, victims hoisted, one store. **No `SMEM_BAR`.** VF **481**.
- **Not kept.** SIMT: Serial Select (972), Opmatch victim pre-band (1057).
  SIMD: Serial (no-op of Base), Opmatch slab-8 (541, beaten by RFRES).

## 3. SIMD performance

**Kept schedule = RFRES** (K=8). Source `variants/cf3v_remat_idx_rfres.py`.

```python
with T.SimdVF(lanes=lanes):
    mask = S.pset(32)
    neg_b = S.vdup(T.float32(NEG), "float32", mask)
    arange = T.simd.vci(0, "int32")
    v0, v1, v2, v3 = vic_ub[0], vic_ub[1], vic_ub[2], vic_ub[3]
    v4, v5, v6, v7 = vic_ub[4], vic_ub[5], vic_ub[6], vic_ub[7]
    for q in T.serial(NV):  # NV = E / 64
        vec = T.simd.vld(s[q * VL], dist="NORM_B32")
        idx = T.simd.vadd(T.simd.vdup(q * VL, "int32"), arange)
        p = S.vcmps(idx, v0, op="eq"); vec = S.vsel(neg_b, vec, p)
        p = S.vcmps(idx, v1, op="eq"); vec = S.vsel(neg_b, vec, p)
        p = S.vcmps(idx, v2, op="eq"); vec = S.vsel(neg_b, vec, p)
        p = S.vcmps(idx, v3, op="eq"); vec = S.vsel(neg_b, vec, p)
        p = S.vcmps(idx, v4, op="eq"); vec = S.vsel(neg_b, vec, p)
        p = S.vcmps(idx, v5, op="eq"); vec = S.vsel(neg_b, vec, p)
        p = S.vcmps(idx, v6, op="eq"); vec = S.vsel(neg_b, vec, p)
        p = S.vcmps(idx, v7, op="eq"); vec = S.vsel(neg_b, vec, p)
        T.simd.vsts(out_ub[q * VL], vec)
```

**Table 1. SIMD cells (E = 2048, lanes 64).**

| K | schedule | VF (cyc) | el/cyc | popped in VF | VLD | VST | VCMP* | VSEL | SMEM_BAR |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **8** | **RFRES** | **481** | **4.26** | **686** | **32** | **32** | **256** | **256** | **0** |
| 8 | Opmatch slab-8 | 541 | 3.79 | 762 | 32 | 32 | 256 | 256 | 0 |
| 8 | ReCalc (base) | 826 | 2.48 | 1738 | 320 | 320 | 256 | 256 | 10 |

### 3.1 Instruction breakdown — SIMD RFRES (kept)

Whole-kernel: VF **481** → **4.26 el/cyc**. Theoretical range **[262, 588]**;
481 = **1.84×** overlap min / **0.82×** serial max.

**Table 1b. Focus-op breakdown — SIMD RFRES, l64, E=2048, K=8.**

| Op | Issues | Ideal | Iss/Ideal | Busy | Work | Effective | Expected | Eff/Exp | act |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| RV_VLD | 32 | 32 | 1.00 | 286 | 8192 B | 28.6 B/cyc | 512 | 0.06 | 10 |
| RV_VST | 32 | 32 | 1.00 | 294 | 8192 B | 27.9 B/cyc | 256 | 0.11 | 10 |
| RV_VCMPS_EQ | 256 | 256 | 1.00 | 325 | 16384 el | 50.4 el/cyc | 62.5 | 0.81 | 7 |
| RV_VSEL | 256 | 256 | 1.00 | 334 | 16384 el | 49.1 el/cyc | 62.5 | 0.78 | 7 |
| RV_VDUPS | 33 | 8 | — | 163 | — | — | not held | — | 7 |
| RV_SLDI | 8 | 0 | — | 88 | — | — | — | — | 11 |
| RV_SMEM_BAR | 0 | 0 | — | 0 | — | — | — | — | — |

**Table 1c. Full VF census — SIMD RFRES (every popped opcode).**

| Opcode | Issues | Role |
| --- | --- | --- |
| RV_VCMPS_EQ | 256 | compare remat index vs victim (E×K / 64) |
| RV_VSEL | 256 | kill / keep lane |
| RV_VLD | 32 | one load per vector (ideal) |
| RV_VST | 32 | one store per vector (ideal) |
| RV_VDUPS | 33 | NEG + victim-related broadcasts |
| RV_VADD / SADDI | 32 / 32 | index base = q×64 + arange |
| RV_SLDI | 8 | hoist Victim[0..7] scalars |
| RV_VCI | 1 | lane arange once |
| RV_VLOOP / PSET / SEND | 1 each | control |

- **Issue geometry.** Ideal mem = E/64 = 32. Compare/select = (E×K)/64 =
  256. RFRES matches both; Base rematted mem to 320 and paid `SMEM_BAR`.
- **Why VLD/VST Eff/Exp look low.** Mem busy sits inside the VCMP/VSEL
  band — traffic is hidden (overlap min assumes this).
- **Residual above 262.** Outer-`q` SSA + index `VADD`/`SADDI` + SLDI
  (~88 busy) → VF 481.

## 4. SIMT performance

Source `original/cf3_remat_idx.py`. Thread **512**.

```python
with T.SimtVF(threads=threads):
    scores = T.alloc_fragment((E,), "float32")
    for i in T.Parallel(E):
        scores[i] = s[i]
    for k in T.serial(K):
        v = vic_ub[k]
        for i in T.Parallel(E):
            if i == v:  # remat index at use — no IndexVec buffer
                scores[i] = NEG
    for i in T.Parallel(E):
        out_ub[i] = scores[i]
```

- Kept SIMT schedule: **ReCalc**, best thread **512**, focus E=2048, K=8.
- Whole-kernel: VF **816 cyc** → **2.51 el/cyc**.
- Theoretical range **[915, 1378]** (dual-issue min … full serial max);
  measured sits **below** dual-issue min (mem/IADD hide under compare).
  Vs SEL-only floor 614: **1.33×**; vs serial max: **0.59×**.

### 4.1 Instruction breakdown — SIMT ReCalc (kept)

**Table 2. Focus-op breakdown — SIMT ReCalc, t512, E=2048, K=8.**

| Op | Issues | Ideal | Iss/Ideal | Busy | Work | Effective | Expected | Eff/Exp | act_med |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| SIMT_LDS | 160 | 160 | 1.00 | 497 | 24576 B | 49.4 B/cyc | 95.95 | 0.51 | 38 |
| SIMT_IADD_I | 192 | 192 | 1.00 | 465 | 6144 el | 13.2 el/cyc | 47.08 | 0.28 | 9 |
| SIMT_ISETP | 512 | 512 | 1.00 | 627 | 16384 el | 26.1 el/cyc | 35.46 | 0.74 | 9 |
| SIMT_SEL | 512 | 512 | 1.00 | 614 | 16384 el | 26.7 el/cyc | 26.7 | 1.00 | 9 |
| SIMT_STS | 32 | 32 | 1.00 | 299 | 8192 B | 27.4 B/cyc | 95.34 | 0.29 | 30 |

**Table 2b. Full VF census — SIMT ReCalc (every popped opcode).**

| Opcode | Issues | Role |
| --- | --- | --- |
| SIMT_ISETP | 512 | compare remat `i` vs victim |
| SIMT_SEL | 512 | kill / keep |
| SIMT_IADD_I | 192 | remat / float2 address math |
| SIMT_LDS | 160 | scores float2 + victim scalars |
| SIMT_MOVI | 64 | immediates |
| SIMT_LEA | 48 | address helpers |
| SIMT_S2R / SHFI | 32 each | special-reg / shift |
| SIMT_STS | 32 | float2 store-back (ideal) |
| SIMT_LOP3 / END | 16 each | logic / warp end |

- LDS Work = 32×256 B (float2 scores) + 128×128 B (victim scalars).
  Compare/select Work = **E×K**. STS Work = 32×256 B.
- **Coverage** — focus busy unions over-cover the 816 window (16-warp
  overlap). Hole check: post-`END` blank (~450 ticks); no mid-body hole.
- **IADD_I (192)** is the ReCalc + address tax CF1 never paid for
  thresholds (CF1 used FSETP on scores already in RF).

**Table 3. Roof — SIMT ReCalc at t512.**

| Op | Effective | Expected (t512 / study) |
| --- | --- | --- |
| SIMT_LDS | 49.4 B/cyc | 95.95 B/cyc |
| SIMT_ISETP | 26.1 el/cyc | 35.46 el/cyc |
| SIMT_SEL | 26.7 el/cyc | 26.7 el/cyc |
| SIMT_STS | 27.4 B/cyc | 95.34 B/cyc |

- Unique-traffic roof = max(8224÷95.95, 8192÷95.34, 16384÷26.7) =
  **613.6 cyc** (select-bound). Measured 816 → **1.33×**.
- Saturation-line variant (ISETP 35.46 @512): **462 cyc**; 816 → **1.77×**.
  Details: `roof-note.md`.

## 5. Running IPC

Kept schedules on E = 2048, K = 8. Issue rate = issues inside VF ÷ VF.

- SIMT ReCalc t512: 1617 issues ÷ 816 cyc = **1.98 issues/cyc**.
- SIMD RFRES l64: 686 issues ÷ 481 cyc = **1.43 issues/cyc**.

![Figure 1. SIMT ReCalc t512, Instr IPC](plots/kept-simt-recalc-t512-instr.png)

![Figure 2. SIMT ReCalc t512, Warp IPC](plots/kept-simt-recalc-t512-warp.png)

- SIMT: `--pipes RVEC`, bins of 20, from
  `runs/remat-simt-e2048-k8-t512/logs/instr.bin`.

![Figure 3. SIMD RFRES l64 K=8, Instr IPC](plots/kept-simd-rfres-l64-instr.png)

- SIMD: `--kind simd`, bins of 20, from
  `runs/rfres-simd-e2048-k8-t64/logs/instr.bin`.

## 6. Hand-written

- Skipped at ask-first: no hand-written CCE body in this study.

## 7. Head-to-head

**Table 4. Head-to-head — kept schedules (E = 2048, K = 8).**

| Shape | SIMT VF (cyc) | SIMD VF (cyc) | Delta | Ratio |
| --- | --- | --- | --- | --- |
| K=8 | **816** (ReCalc) | **481** (RFRES) | **+335 (SIMD first)** | **1.70** |

- Delta = SIMD VF − SIMT VF; Ratio = SIMT ÷ SIMD.
- Focus: SIMD first after RFRES (was a near-tie on Base ReCalc 826 vs
  SIMT 816).

### 7.1 Instruction census (focus shape)

**Table 5. Instruction census (E = 2048, K = 8, kept schedules).**

| Role | Unique work | SIMT ReCalc | SIMD RFRES | Why the counts differ |
| --- | --- | --- | --- | --- |
| load | 8192 B scores | `SIMT_LDS` **160** | `RV_VLD` **32** | SIMT also loads victims per warp; SIMD ideal 32 |
| compare | 16384 el | `SIMT_ISETP` **512** | `RV_VCMPS_EQ` **256** | lane width 32 vs 64 → 2× SIMT issues |
| select | 16384 el | `SIMT_SEL` **512** | `RV_VSEL` **256** | same 2× lane effect |
| store | 8192 B | `SIMT_STS` **32** | `RV_VST` **32** | both ideal float2 / VL packs |
| index / fence | — | `IADD_I` 192 | `SMEM_BAR` **0**, `VADD` 32, `SLDI` 8 | SIMT pays remat math; SIMD RFRES drops fences |

### 7.2 Where SIMT and SIMD differ

| Axis | SIMT ReCalc (VF 816) | SIMD RFRES (VF 481) | What it means for CF3 |
| --- | --- | --- | --- |
| **Execution model** | 16 warps × 32; divergent `if` | 1 vector pipe, VL 64; mask select | Same math; width + residency differ |
| **Compare opcode** | `ISETP` (int) | `VCMPS_EQ` (int vs scalar) | Not CF1’s `FSETP` / `VCMPS_GT` |
| **Score residency** | Fragment across k | VRF across k (SSA) | Both avoid score remat on kept spelling |
| **Mem issues** | LDS 160 + STS 32 | VLD 32 + VST 32 | SIMD at ideal; SIMT pays victim LDS |
| **Theoretical floor** | Dual-issue min **915** (loose) / SEL **614** | Overlap min **262** | SIMD floor much lower |
| **Measured vs floor** | 816 = **1.33×** SEL floor | 481 = **1.84×** overlap | SIMT closer to its select wall |
| **Issue rate** | 1.98 iss/cyc | 1.43 iss/cyc | SIMT more narrow issues |
| **el/cyc** | 2.51 | 4.26 | SIMD wins focus by **1.70×** |

**Reading the focus-shape gap (816 → 481).**

1. **Width.** 64-wide compare/select halves issue count (512→256).
2. **No shared-stash tax.** RFRES killed remat + `SMEM_BAR` that held Base
   SIMD at 826 (near-tie with SIMT).
3. **Index path.** Both rematerialize `i`; SIMD folds it into one
   `VCI`+`VADD` per vector, SIMT pays `IADD_I`×192 across warps.

- Suggestions, one line each:
  - Table 3: SIMT residual above 614 is mem/IADD stagger + post-`END`
    blank; IADD_I×192 is the ReCalc tax.
  - Table 1b: SIMD RFRES already at 32+32; residual to 262 is outer-`q` +
    index math + SLDI (~88).
  - Table 4: pick SIMD RFRES at the published focus.

## Appendix

- **Figure paths.** Case-root kept charts: `plots/kept-simt-recalc-t512-{instr,warp}`,
  `plots/kept-simd-rfres-l64-instr`. Uarch charts under
  `simt-uarch/plots/` and `simd-uarch/plots/`.
- **Toolchains.** SIMT: `/home/onasismelchiorjeyakumar/workspace/tilelang/.venv/bin/python`,
  Ascend. SIMD: `/home/onasismelchiorjeyakumar/workspace/simd_exploration/tilelang/.venv/bin/python`,
  PTO. CANN 9.2.0-beta.2; `npusim record`, Ascend950.
- **How to run.** `run_case.py compile|launch|record simt|simd E K T <run-dir>`;
  `CF3_VARIANT=remat|serial|opmatch|unroll|rfres`.
- **Kept bodies.** SIMT ReCalc: `original/cf3_remat_idx.py`.
  SIMD RFRES: `variants/cf3v_remat_idx_rfres.py`.
- **Not-kept sources.** SIMT: `variants/cf3_remat_idx_{serial,opmatch,unroll}.py`.
  SIMD: `original/cf3v_remat_idx.py`, `variants/cf3v_remat_idx_{serial,opmatch}.py`.
- **Runs (three veccore0 files in each `logs/`).**
  - SIMT sweep: `runs/remat-simt-e2048-k8-t{128,256,512,1024}/`
  - SIMT ReCalc kept: `runs/remat-simt-e2048-k8-t512/`
  - SIMT exploration: `runs/serial-simt-…`, `runs/opmatch-simt-…`, `runs/unroll-simt-…`
  - SIMD RFRES kept: `runs/rfres-simd-e2048-k8-t64/`
  - SIMD Base / Opmatch: `runs/remat-simd-…`, `runs/opmatch-simd-…`
- **Uarch + theory.** `simt-uarch/simt-uarch.md`,
  `simt-uarch/cf3-theoretical-simt.md` (range **[915, 1378]**; kept VF **816**),
  `simd-uarch/simd-uarch.md`,
  `simd-uarch/cf3-theoretical-simd.md` (range **[262, 588]**; kept VF **481**).
  Roof: `roof-note.md`. Climb log: `flow-note.md`. Exploration:
  `exploration.md`.
