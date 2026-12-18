# CF1 — ST analysis

Case CF1: threshold kill with KEEP semantics,
`scores[i] = (scores[i] > thr[k]) ? NEG : scores[i]`, on Ascend.
**N = 2048** scores per launch (the published focus). No formula matched.
Both modes ran: SIMT (`T.SimtVF` + divergent `if`, Ascend backend) and SIMD
(`T.SimdVF` + TileLang SIMD dialect, PTO). Hand-written PTO-DSL: skipped.
Theoretical model and roof: requested. Single-opcode studies and staged
models live in the two uarch folders (named in the appendix, not pasted).

## 1. Test-case design

- Formula: per pass `k`, kill elements above the threshold:
  `scores[i] = (scores[i] > thr[k]) ? NEG : scores[i]` for `i` in `0..N-1`;
  `NEG = -3.402823e38`.
- One element is one fp32 score; VF is the `VF_SIMT` (SIMT) / `VF` (SIMD)
  window, completion − issue + 1; el/cyc = N ÷ VF.
- Case set: **N = 2048**, K ∈ {1, 8}. **Focus shape: N = 2048, K = 8.**
- **Best thread: 256** — winner of the SIMT thread sweep (VF 648 vs
  7877 / 1215 / 745 / 869). Every SIMT chart and table below is at t256;
  the sweep is not repeated.
- SIMD runs at full vector length lanes 64; no thread sweep.
- One sweep holds N fixed and varies threads; the other holds threads
  fixed and varies K.
- An earlier N = 256 pass is archived (too small: t32 won because one warp
  was enough; the 90+ B/cyc LDS cells never had warps in flight). Those
  runs were not deleted.

## 2. Layout and schedule

- **SIMT — KEEP (base), t256.** Eight warps. Thread `t` holds
  `scores[t + i*256]`, `i = 0..7`. Copy-in; per k a scalar threshold and a
  divergent `if` over residents; store-back once. VF **648**.
- **SIMT — Unroll (kept), t256.** Same owners; k-loop unrolled; all float2
  LDS/STS; Iss/Ideal = 1.00 on focus ops. VF **620**. Opmatch is the same
  ISA at this shape (also VF 620) — Unroll is the ranked best case in
  `simt-uarch/cf1-theoretical-simt.md`.
- **SIMD — KEEP (base), lanes 64.** High-level `T.Parallel`/`T.Select` on a
  shared stash: remat VLD→VCMP→VSEL→VST per k. VF **624**; `RV_SMEM_BAR`
  n=10, busy ~325.
- **SIMD — RFRES (kept), lanes 64.** Pure TileLang SIMD
  (`T.simd.vld` / `S.vcmps` / `S.vsel` / `T.simd.vsts`): one load per
  vector, k as an SSA chain in VRF, one store; thr scalars hoisted.
  **No `SMEM_BAR`.** VF **411**.
- **Not kept (focus shape).** SIMT: fused / packed / LDS32 / thrpipe /
  selsat. SIMD: kill-direct (VF 580, still fenced); Serial/Opmatch
  (archived N = 256 no-ops of KEEP).

## 3. SIMD performance

**Kept schedule = RFRES** (K=8). Source `variants/cf1v_pred_thresh_rfres.py`.
K∈{1,16,32} cells are the KEEP sweep (RFRES expands K=8; not re-swept).

```python
with T.SimdVF(lanes=lanes):
    mask = S.pset(32)
    neg_b = S.vdup(T.float32(NEG), "float32", mask)
    t0, t1, t2, t3 = thr_ub[0], thr_ub[1], thr_ub[2], thr_ub[3]
    t4, t5, t6, t7 = thr_ub[4], thr_ub[5], thr_ub[6], thr_ub[7]
    for q in T.serial(NV):  # NV = E // lanes = 32
        v = T.simd.vld(s[q * VL], dist="NORM_B32")
        # k=0..7 expanded (SSA cannot rebind `v` across a TIR For):
        p = S.vcmps(v, t0, op="gt"); v = S.vsel(neg_b, v, p)
        p = S.vcmps(v, t1, op="gt"); v = S.vsel(neg_b, v, p)
        # ... t2..t6 ...
        p = S.vcmps(v, t7, op="gt"); v = S.vsel(neg_b, v, p)
        T.simd.vsts(out_ub[q * VL], v)
```

**Table 1. SIMD cells (N = 2048, lanes 64).**

| K | schedule | VF (cyc) | el/cyc | popped in VF | VLD | VST | VCMP | VSEL | VDUPS |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | KEEP | 190 | 10.78 | 273 | 96 | 96 | 32 | 32 | 2 |
| **8** | **RFRES** | **411** | **4.98** | **592** | **32** | **32** | **256** | **256** | **1** |
| 8 | KEEP (base) | 624 | 3.28 | 1232 | 320 | 320 | 256 | 256 | 9 |
| 16 | KEEP | 1096 | 1.87 | 2320 | 576 | 576 | 512 | 512 | 17 |
| 32 | KEEP | 2040 | 1.00 | 4496 | 1088 | 1088 | 1024 | 1024 | 33 |

### 3.1 Instruction breakdown — SIMD RFRES (kept)

Whole-kernel: VF **411** → **4.98 el/cyc**. Theoretical range **[262, 588]**;
411 = **1.57×** overlap min / **0.70×** serial max.

**Table 1b. Focus-op breakdown — SIMD RFRES, l64, N=2048, K=8.**

| Op | Issues | Ideal | Iss/Ideal | Busy | Work | Effective | Expected | Eff/Exp | act |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| RV_VLD | 32 | 32 | 1.00 | 249 | 8192 B | 32.9 B/cyc | 512 | 0.06 | 10 |
| RV_VST | 32 | 32 | 1.00 | 210 | 8192 B | 39.0 B/cyc | 256 | 0.15 | 10 |
| RV_VCMPS_GT | 256 | 256 | 1.00 | 278 | 16384 el | 58.9 el/cyc | 62.5 | 0.94 | 7 |
| RV_VSEL | 256 | 256 | 1.00 | 278 | 16384 el | 58.9 el/cyc | 62.5 | 0.94 | 7 |
| RV_VDUPS | 1 | 8 | 0.13 | 7 | 1 vec | — | not held | — | 7 |
| RV_SLDI | 8 | 0 | — | 88 | — | — | — | — | 11 |
| RV_SMEM_BAR | 0 | 0 | — | 0 | — | — | — | — | — |

**Table 1c. Full VF census — SIMD RFRES (every popped opcode).**

| Opcode | Issues | Role |
| --- | --- | --- |
| RV_VCMPS_GT | 256 | compare score vs thr (N×K / 64) |
| RV_VSEL | 256 | kill / keep lane |
| RV_VLD | 32 | one load per vector (ideal) |
| RV_VST | 32 | one store per vector (ideal) |
| RV_SLDI | 8 | hoist thr[0..7] scalars |
| RV_SEND | 5 | pipe/event bookkeeping |
| RV_VLOOP | 1 | q-loop control |
| RV_PSET | 1 | full mask once |
| RV_VDUPS | 1 | NEG broadcast once |

- **Issue geometry.** Ideal mem = N/64 = 32. Compare/select = (N×K)/64 =
  256. RFRES matches both; KEEP rematted mem to 320 (= 32 in + 256 remat +
  32 out) and paid `SMEM_BAR`.
- **Why VLD/VST Eff/Exp look low.** Mem busy unions sit *inside* the
  VCMP/VSEL band — traffic is hidden, which is what the 262 overlap min
  assumes. Compare pipe Eff/Exp **0.94** is the real wall.
- **Residual above 262.** Outer-`q` SSA chain + 8× SLDI (~88 busy) → VF 411.

- Focus K=8: RFRES hits ideal VLD/VST 32+32, drops `SMEM_BAR`, and sits
  inside **[262, 588]** — `simd-uarch/cf1-theoretical-simd.md`.
- KEEP’s K sweep still scales with remat (190→624→1096→2040).

## 4. SIMT performance

**Kept schedule = Unroll** (t256, N = 2048, K = 8). Source
`variants/cf1_pred_thresh_unroll.py`.

```python
with T.SimtVF(threads=threads):
    scores = T.alloc_fragment((E,), "float32")
    thr_f = T.alloc_fragment((K,), "float32")
    for i in T.Parallel(E):
        scores[i] = s[i]
    for k in T.Parallel(K):
        thr_f[k] = thr_ub[k]
    for k in T.unroll(K, explicit=True):
        thr = thr_f[k]
        for i in T.Parallel(E):
            if scores[i] > thr:
                scores[i] = NEG
    for i in T.Parallel(E):
        out_ub[i] = scores[i]
```

- Whole-kernel: VF **620 cyc** → **3.30 el/cyc**.
- Theoretical range **[597, 1003]** (dual-issue min … full serial max);
  Unroll is **1.04×** min / **0.62×** max.

### 4.1 Instruction breakdown — SIMT Unroll (kept)

**Table 2. Focus-op breakdown — SIMT Unroll, t256, N=2048, K=8.**

| Op | Issues | Ideal | Iss/Ideal | Busy | Work | Effective | Expected | Eff/Exp | act_med |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| SIMT_LDS | 64 | 64 | 1.00 | 329 | 16384 B | 49.8 B/cyc | 76.38 | 0.65 | 54 |
| SIMT_FSETP | 512 | 512 | 1.00 | 446 | 16384 el | 36.7 el/cyc | 40.9 | 0.90 | 8 |
| SIMT_SEL | 512 | 512 | 1.00 | 447 | 16384 el | 36.7 el/cyc | 40.4 | 0.91 | 8 |
| SIMT_STS | 32 | 32 | 1.00 | 207 | 8192 B | 39.6 B/cyc | 92.30 | 0.43 | 30 |

**Table 2b. Full VF census — SIMT Unroll (every popped opcode).**

| Opcode | Issues | Role |
| --- | --- | --- |
| SIMT_FSETP | 512 | compare (N×K / 32 lanes) |
| SIMT_SEL | 512 | kill / keep |
| SIMT_IADD_I | 96 | float2 address math `(i*512)+(tid*2)` |
| SIMT_LDS | 64 | score+thr float2 preload (ideal) |
| SIMT_STS | 32 | float2 store-back (ideal) |
| SIMT_S2R | 16 | special-reg reads |
| SIMT_SHFI / LEA / MOVI | 8 each | index / control helpers |
| SIMT_END | 8 | warp ends |

- Work = issued bytes for LDS/STS (float2 → 256 B/issue); compare/select
  Work = **N×K**. Same focus rates as Opmatch at this shape (tied ISA).
- **Coverage** — focus busy unions 329+446+447+207 = 1429 cyc over-cover
  the 620 window (8-warp overlap). Hole check: 1 zero-IPC bin of 31 (tail).
- **IADD_I (96)** is the address tax that keeps LDS/STS from free overlap
  with FSETP/SEL; Unrolling k did not remove it (VF stayed 620).

**Table 3. Roof — SIMT Unroll at t256** (lines matched to the launch:
LDS 76.38, FSETP **40.9**, SEL **40.4**, STS 92.30 — FSETP/SEL are study
ceilings from max case Effective; see theoretical §Expected).

| Op | Effective | Expected (t256 / study) |
| --- | --- | --- |
| SIMT_LDS | 49.8 B/cyc | 76.38 B/cyc |
| SIMT_FSETP | 36.7 el/cyc | 40.9 el/cyc |
| SIMT_SEL | 36.7 el/cyc | 40.4 el/cyc |
| SIMT_STS | 39.6 B/cyc | 92.30 B/cyc |

- Unique-traffic roof (scores+thr bytes, unique N compares) =
  max(8224÷76.38, 8192÷92.30, 2048÷40.4) = **107.7 cyc** (load-bound).
  Measured 620 → **5.8×**.
- Vs the staged model: 620 / 597 = **1.04×** dual-issue min.

**Table 3b. Roof — saturation-line variant** (best measured cell per pipe:
LDS.b32 97.72 @1024t, STS 99.60 @1024t, SEL 26.01 @256t — registry cells).

| Op | Work | Line (saturation cell) | Cycles |
| --- | --- | --- | --- |
| SIMT_LDS | 8224 B | 97.72 B/cyc | 84.2 |
| SIMT_STS | 8192 B | 99.60 B/cyc | 82.2 |
| SIMT_SEL | 2048 el | 26.01 el/cyc | 78.7 |

- Saturation roof = **84.2 cyc** (load-bound). Measured 620 → **7.4×**.
- At N = 2048 / t256 the two unique-traffic roofs are close (107.7 vs 84.2):
  occupancy is no longer the story; residual is k-loop cadence vs the
  dual-issue floor.

## 5. Running IPC

Kept schedules on N = 2048, K = 8. Issue rate = issues inside the VF
window ÷ VF.

- SIMT Unroll t256: 1265 issues ÷ 620 cyc = **2.04 issues/cyc**.
- SIMD RFRES l64: 592 issues ÷ 411 cyc = **1.44 issues/cyc**.

![Figure 1. SIMT Unroll t256, Instr IPC](plots/kept-simt-unroll-t256-instr)

![Figure 2. SIMT Unroll t256, Warp IPC](plots/kept-simt-unroll-t256-warp)

- SIMT: `--pipes RVEC`, bins of 20, `--warps 8`, from
  `runs/simt/unroll-e2048-k8-t256/logs/instr.bin`.

![Figure 3. SIMD RFRES l64 K=8, Instr IPC](plots/kept-simd-rfres-l64-instr)

- SIMD: `--kind simd`, bins of 20, from
  `runs/simd/rfres-e2048-k8-l64/logs/instr.bin`.
  Archived KEEP chart retained as `plots/kept-simd-keep-l64-instr`.

## 6. Hand-written

- Skipped at ask-first: no hand-written CCE body in this study.

## 7. Head-to-head

**Table 4. Head-to-head — kept schedules (N = 2048).**

SIMT = Unroll t256 at K=8 (K=1 is KEEP t256; K∈{16,32} are Opmatch —
Unroll not re-swept). SIMD = RFRES at K=8; KEEP elsewhere.

| Shape | SIMT VF (cyc) | SIMD VF (cyc) | Delta | Ratio |
| --- | --- | --- | --- | --- |
| K=1 | 619 | **190** (KEEP) | +429 (SIMD first) | 3.26 |
| K=8 | **620** (Unroll) | **411** (RFRES) | **+209 (SIMD first)** | **1.51** |
| K=16 | 2577 | **1096** (KEEP) | +1481 (SIMD first) | 2.35 |
| K=32 | 5235 | **2040** (KEEP) | +3195 (SIMD first) | 2.57 |

- Delta = SIMD VF − SIMT VF; Ratio = SIMT ÷ SIMD.
- Focus K=8: SIMD first after RFRES (was a near-tie on KEEP 624 vs Unroll
  620). Beyond K=8, SIMD KEEP still scales ~linearly; SIMT jumps.

### 7.1 Instruction census (focus shape)

**Table 5. Instruction census (N = 2048, K = 8, kept schedules).**

| Role | Unique work | SIMT Unroll | SIMD RFRES | Why the counts differ |
| --- | --- | --- | --- | --- |
| load | 8192 B | `SIMT_LDS` **64** | `RV_VLD` **32** | SIMT warp = 32 lanes → more issues for same bytes; both at ideal |
| broadcast | thr / NEG | scalar path | `RV_VDUPS` **1** | SIMD broadcasts NEG once; SIMT folds thr into scalar |
| compare | 16384 el | `SIMT_FSETP` **512** | `RV_VCMPS_GT` **256** | lane width 32 vs 64 → 2× SIMT issues |
| select | 16384 el | `SIMT_SEL` **512** | `RV_VSEL` **256** | same 2× lane effect |
| store | 8192 B | `SIMT_STS` **32** | `RV_VST` **32** | both ideal (SIMT float2 packs 256 B/issue) |
| fence / addr | — | `IADD_I` 96 | `SMEM_BAR` **0**, `SLDI` 8 | SIMT pays address math; SIMD KEEP paid fences (RFRES does not) |

### 7.2 Where SIMT and SIMD differ (how to read the gap)

Use this when comparing the two kept bodies at N=2048, K=8.

| Axis | SIMT Unroll (VF 620) | SIMD RFRES (VF 411) | What it means for CF1 |
| --- | --- | --- | --- |
| **Execution model** | 8 warps × 32 threads; divergent `if` on residents | 1 vector pipe, VL 64; mask select in VRF | Same math; different control + width |
| **Language surface** | `T.SimtVF` + fragment residents + `if` | `T.SimdVF` + `T.simd.*` / `S.*` chain | Both pure TileLang; SIMD needs intrinsics to stay RF-resident |
| **Lane width** | 32 el/issue | 64 el/issue | SIMT issues **2×** compares/selects for the same N×K |
| **Score residency** | Fragment / RF across k (after preload) | VRF across k (SSA `v` chain) | Both avoid remat on the kept spelling |
| **Mem issues** | LDS 64 + STS 32 (float2 ideal) | VLD 32 + VST 32 (ideal) | Same unique bytes; SIMT splits loads more finely |
| **Compare pipe** | FSETP busy 446, Eff/Exp 0.90 | VCMPS busy 278, Eff/Exp 0.94 | SIMD compare band is tighter (closer to its line) |
| **Theoretical floor** | Dual-issue min **597** (FSETP‖SEL) | Overlap min **262** (VCMP/VSEL term) | SIMD’s floor is lower → more headroom once remat/fences die |
| **Measured vs floor** | 620 = **1.04×** min | 411 = **1.57×** min | SIMT nearly saturates its model; SIMD still leaves ~150 cyc on the table |
| **Plumbing tax** | `IADD_I` ×96 (address) | `SLDI` ×8 (thr hoist); no `SMEM_BAR` | KEEP SIMD’s `SMEM_BAR` (~325 busy) was the old SIMD-specific tax |
| **Issue rate** | 2.04 iss/cyc | 1.44 iss/cyc | SIMT packs more narrow issues; SIMD fewer wider ones |
| **el/cyc** | 3.30 | 4.98 | SIMD wins the focus shape by **1.51×** after RFRES |

**Reading the focus-shape gap (620 → 411).** Roughly three stacked effects:

1. **Width.** 64-wide compare/select halves issue count (512→256) vs 32-wide SIMT.
2. **No shared-stash tax.** RFRES killed remat + `SMEM_BAR` that held KEEP SIMD at 624 (a near-tie with SIMT).
3. **Tighter compare cadence.** SIMD VCMP/VSEL Eff/Exp 0.94 vs SIMT ~0.90, on a lower absolute issue count, yields a shorter window even though SIMD is farther from *its own* 262 floor.

**What still belongs to each side.** SIMT’s remaining lever is the ~23 cyc above the dual-issue floor (mem/address stagger, `IADD_I`). SIMD’s remaining lever is the outer-`q` dependency + SLDI (~88 busy) toward 262 — not more mem traffic.

![Figure 4. SIMT / SIMD VF ratio across K (N = 2048)](plots/ratio-k.png)

- Figure 4 still plots the KEEP SIMD K sweep for K≠8; at K=8 the kept
  ratio is **1.51** (620 / 411), not the archived KEEP 0.99.

- Suggestions, one line each:
  - Table 3: SIMT FSETP/SEL Eff/Exp ≈ 0.90 — residual to 597 is mem/address
    stagger (~23 cyc), including `IADD_I` ×96.
  - Table 1b: SIMD RFRES already at 32+32; residual to 262 is outer-`q` +
    thr SLDI (~88 busy).
  - Figure 4: pick SIMD at every published K; K=8 is no longer a tie.

## Appendix

- **Figure paths (audit).** Every `![...](...)` under CF1 resolves on disk
  (28 links). Case-root kept charts: `plots/kept-simt-unroll-t256-{instr,warp}`,
  `plots/kept-simd-rfres-l64-instr`, `plots/ratio-k.png`. Uarch charts live
  under `simt-uarch/plots/` and `simd-uarch/plots/` (extensionless PNGs).
  Archived: `plots/kept-simd-keep-l64-instr`, `plots/kept-simt-opmatch-t256-*`.
- **N = 2048 is the published focus.** N = 256 runs stay on disk under
  "Archived N = 256"; they are not the baseline, roof, or head-to-head.
- **Toolchains.** SIMT: tilelang branch `pr-2` @ `31483438`,
  `/home/onasismelchiorjeyakumar/workspace/tilelang/.venv/bin/python`,
  Ascend dav-3510. SIMD: tilelang branch `pto-parallel` @ `ebed0aa4`,
  `/home/onasismelchiorjeyakumar/workspace/simd_exploration/tilelang/.venv/bin/python`,
  PTO; `ptoas` from that venv. CANN 9.2.0-beta.2; `npusim record`,
  Ascend950. Two checkouts, never mixed in one launch.
- **How to run.** `run_case.py compile|launch|record simt|simd N K T <run-dir>`;
  `CF1_VARIANT=keep|opmatch|unroll|rfres|killdirect|pipeline|lds32|thrpipe|selsat`.
  Parallel thread sweep: `sweep_e2048.py`. Record pins `cwd` to the run
  dir. `lds32` via `variants/cf1_pred_thresh_lds32.py` (not `run_case compile`).
- **Kept bodies.** SIMT Unroll: `variants/cf1_pred_thresh_unroll.py`.
  SIMD RFRES: `variants/cf1v_pred_thresh_rfres.py`.
- **Not-kept sources.** SIMT: `original/cf1_pred_thresh_keep.py`,
  `variants/cf1_pred_thresh_opmatch.py` (VF-tied with Unroll at K=8),
  `variants/cf1_pred_thresh_serial.py`,
  `variants/cf1_pred_thresh_pipeline.py`,
  `variants/cf1_pred_thresh_pipeline_fused.py`,
  `variants/cf1_pred_thresh_lds32.py`,
  `variants/cf1_pred_thresh_thrpipe.py`,
  `variants/cf1_pred_thresh_selsat.py`.
  SIMD: `original/cf1v_pred_thresh_keep.py`,
  `variants/cf1v_pred_thresh_killdirect.py`,
  `variants/cf1v_pred_thresh_serial.py`,
  `variants/cf1v_pred_thresh_opmatch.py`.
- **N = 2048 runs (three veccore0 files in each `logs/`).**
  - SIMT sweep K=8: `runs/simt/keep-e2048-k8-t{32,128,256,512,1024}/`
  - SIMT KEEP K=1 t256: `runs/simt/keep-e2048-k1-t256/`
  - SIMT Unroll K=8 t256 (kept): `runs/simt/unroll-e2048-k8-t256/`
  - SIMT Opmatch K=8/16/32 t256: `runs/simt/opmatch-e2048-k{8,16,32}-t256/`
  - SIMT exploration: `runs/simt/pipeline-e2048-k8-t256/`,
    `runs/simt/pipeline-packed-e2048-k8-t256/`,
    `runs/simt/lds32-e2048-k8-t256/`,
    `runs/simt/thrpipe-e2048-k8-t256/`,
    `runs/simt/selsat-e2048-k8-t256/`
  - SIMD RFRES K=8 l64 (kept): `runs/simd/rfres-e2048-k8-l64/`
  - SIMD KEEP K=1/8/16/32 l64: `runs/simd/keep-e2048-k{1,8,16,32}-l64/`
  - SIMD kill-direct K=8: `runs/simd/killdirect-e2048-k8-l64/`
- **Archived N = 256** (not deleted):
  `runs/simt/keep-e256-k8-t{32,128,256,512,1024}/`,
  `runs/simt/keep-e256-k1-t32/`,
  `runs/simt/serial-e256-k8-t32/`, `runs/simt/opmatch-e256-k8-t32/`,
  `runs/simd/keep-e256-k{8,1}-l64/`, `runs/simd/serial-e256-k8-l64/`,
  `runs/simd/opmatch-e256-k8-l64/`. Write-up: `exploration.md`.
- **Numbers.** Busy unions: `mb/tools/op-busy-cycles.py` on `logs/instr.bin`
  (pass twice). VF / issues: `mb/tools/instr-ipc/trace.py`. Charts:
  `mb/tools/instr-ipc-plot.py`. Ratio: `tools/ratio-chart.py` +
  `ratio-grid.json`. Kernel figures in `plots/`; uarch figures in the
  uarch `plots/` folders.
- **Uarch + theory.** `simt-uarch/simt-uarch.md`,
  `simt-uarch/cf1-theoretical-simt.md` (range **[597, 1003]**; **Unroll
  best VF 620**), `simd-uarch/simd-uarch.md`,
  `simd-uarch/cf1-theoretical-simd.md` (range **[262, 588]**; **RFRES
  kept VF 411**). Roof note: `roof-note.md`. Step log: `flow-note.md`.
