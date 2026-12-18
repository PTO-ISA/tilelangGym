# CF4 — ST analysis

- Math: `y[i] = (x[i] > hi) ? hi : ((x[i] < lo) ? lo : x[i] * scale[i])`.
- No formula matched. Focus shape **E = 2048**. Best SIMT thread **512**.
- Kept: SIMT **Opmatch** (VF 623), SIMD **Base** (VF 150). Hand-written skipped.
- Single-op lines and the staged model are named once in the appendix.

## 1. Test-case design

- One element is one fp32 `y[i]`. VF is the `VF_SIMT` / `VF` window (completion − issue + 1). el/cyc = 2048 ÷ VF.
- Inputs: `x[0..2047]`, `scale[0..2047]`, scalar `lo`, scalar `hi`. Output: `y[0..2047]`.
- Case set is this one shape. SIMT charts below are t512. SIMD is lanes 64, one vector pipe, no thread sweep.
- `pfat = 5` is host data only. It is not a kernel axis.

## 2. Layout and schedule

- **SIMT — Opmatch (kept), t512.** Sixteen warps. Each thread owns 4 elements. Copy-in; load `x` and `scale`; form `prod = x * scale`; two `T.Select`s; store. No `BRANCH` / `START_DVG` / `END_DVG`. VF **623**. Source `variants/cf4_opmatch.py`.
- **SIMD — Base (kept), lanes 64.** Thirty-two vectors. `lo` and `hi` broadcast once. Each vector: load `x` and `scale`, multiply, compare `<` and `>`, select twice, store. VF **150**. Source `src/cf4_simd.py`.
- **Not kept** (numbers live in the theoretical files, not in the tables below). SIMT Serial VF 878, SIMT Base VF 740. SIMD Serial VF 200, SIMD Opmatch VF 150 (tie with Base).

**Table 1. What each step of the kernel issues.**

| Step | What it does | SIMT Opmatch | SIMD Base |
| --- | --- | --- | --- |
| Load `x`, `scale` | Bring the two vectors into registers | `SIMT_LDS` | `RV_VLD` |
| Take `lo`, `hi` | One scalar each, used by every element | `SIMT_LDS` | `RV_SLDI` then `RV_VDUPS` |
| Multiply | `prod = x * scale` on every element | `SIMT_FMUL` | `RV_VMUL` |
| Compare high | `x > hi` | `SIMT_FSETP` | `RV_VCMP_GT` |
| Compare low | `x < lo` | `SIMT_FSETP` | `RV_VCMP_LT` |
| Pick the result | `hi`, else `lo`, else `prod` | `SIMT_SEL` ×2 | `RV_VSEL` ×2 |
| Store `y` | Write the result back to UB | `SIMT_STS` | `RV_VST` |

- **Order.** Multiply is issued before the compares on both kept bodies. `prod` is an input of the select, so the product has to exist first. Out-of-range lanes still pay the multiply; the select throws it away.
- GM↔UB copies sit outside the VF window. They are not rows in Table 1.

## 3. SIMD performance

**Kept schedule = Base** (E = 2048, lanes 64). Source `src/cf4_simd.py`.

```python
with T.SimdVF(lanes=lanes):
    mask = S.pset(32)
    lo_b = S.vdup(lo_ub[0], "float32", mask)
    hi_b = S.vdup(hi_ub[0], "float32", mask)
    for q in T.serial(nvec):
        x = T.simd.vld(a_ub[q * lanes], dist="NORM_B32")
        sc = T.simd.vld(sc_ub[q * lanes], dist="NORM_B32")
        fat = S.vmul(x, sc, mask)
        mid = S.vsel(lo_b, fat, S.vcmp(x, lo_b, mask, "lt"))
        y = S.vsel(hi_b, mid, S.vcmp(x, hi_b, mask, "gt"))
        T.simd.vsts(y_ub[q * lanes], y)
```

**Table 2. SIMD cells (E = 2048, lanes 64).**

| Schedule | VF (cyc) | el/cyc | popped in VF | VLD | VST | VMUL | VCMP* | VSEL |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| **Base** | **150** | **13.65** | **263** | **64** | **32** | **32** | **64** | **64** |

### 3.1 Instruction breakdown — SIMD Base (kept)

Whole-kernel: VF **150** → **13.65 el/cyc**. Theoretical range **[70, 241]** (overlap min … serial max); 150 = **2.14×** overlap min / **0.62×** serial max.

**Table 2b. Focus-op breakdown — SIMD Base, l64, E=2048.**

| Op | Issues | Ideal | Iss/Ideal | Busy | Work | Effective | Expected | Eff/Exp | act |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| RV_VLD | 64 | 64 | 1.00 | 75 | 16384 B | 218.5 B/cyc | 512 | 0.43 | 10 |
| RV_VST | 32 | 32 | 1.00 | 86 | 8192 B | 95.3 B/cyc | 512 | 0.19 | 13 |
| RV_VMUL | 32 | 32 | 1.00 | 85 | 2048 el | 24.1 el/cyc | 128 | 0.19 | 9 |
| RV_VCMP_LT | 32 | 32 | 1.00 | 83 | 2048 el | 24.7 el/cyc | 64 | 0.39 | 7 |
| RV_VCMP_GT | 32 | 32 | 1.00 | 86 | 2048 el | 23.8 el/cyc | 64 | 0.37 | 7 |
| RV_VSEL | 64 | 64 | 1.00 | 85 | 4096 el | 48.2 el/cyc | 64 | 0.75 | 7 |
| RV_VDUPS | 2 | 2 | 1.00 | 7 | — | — | not held | — | 7 |
| RV_SLDI | 2 | 2 | 1.00 | 21 | — | — | — | — | 11 |

**Table 2c. Full VF census — SIMD Base (every popped opcode).**

| Opcode | Issues | Role |
| --- | ---: | --- |
| RV_VLD | 64 | load `x` and `scale` (2 × E/64) |
| RV_VSEL | 64 | two selects per vector: `lo` vs `prod`, then `hi` vs mid |
| RV_VCMP_GT | 32 | `x > hi` |
| RV_VCMP_LT | 32 | `x < lo` |
| RV_VMUL | 32 | `prod = x * scale` (before the compares) |
| RV_VST | 32 | store `y` |
| RV_SLDI | 2 | scalar load of `lo` and `hi` |
| RV_VDUPS | 2 | broadcast `lo` and `hi` |
| RV_VLOOP / PSET / SEND | 1 each | loop and pipe handoff |

- **Issue geometry.** Ideal mem = 2×(E/64) = 64 loads and 32 stores. Compare = 2×(E/64) = 64. Select = 64. Multiply = 32. Base matches all of them. No second pass.
- **Why VLD/VST Eff/Exp look low.** Mem busy sits inside the VMUL/VCMP/VSEL band — traffic is hidden (the overlap min assumes this).
- **Residual above 70.** The outer `q` loop around the 32-vector chain → VF 150.

## 4. SIMT performance

Source `variants/cf4_opmatch.py`. Thread **512**.

```python
with T.SimtVF(threads=threads):
    x = T.alloc_fragment((E,), "float32")
    sc = T.alloc_fragment((E,), "float32")
    y = T.alloc_fragment((E,), "float32")
    for i in T.Parallel(E):
        x[i] = a_ub[i]
        sc[i] = sc_ub[i]
    hi = hi_ub[0]
    lo = lo_ub[0]
    for i in T.Parallel(E):
        prod = x[i] * sc[i]
        y[i] = T.Select(x[i] > hi, hi, T.Select(x[i] < lo, lo, prod))
    for i in T.Parallel(E):
        y_ub[i] = y[i]
```

- Kept SIMT schedule: **Opmatch**, best thread **512**, focus E=2048.
- Whole-kernel: VF **623 cyc** → **3.29 el/cyc**.
- Unique-traffic roof **170.8** (LDS). Serial sum of the five focus terms **532**. Measured 623 = **3.65×** the roof / **1.17×** the serial sum.

### 4.1 Instruction breakdown — SIMT Opmatch (kept)

**Table 3. Focus-op breakdown — SIMT Opmatch, t512, E=2048.**

| Op | Issues | Ideal | Iss/Ideal | Busy | Work | Effective | Expected | Eff/Exp | act_med |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| SIMT_LDS | 96 | 96 | 1.00 | 452 | 16384 B | 36.25 B/cyc | 95.95 | 0.38 | 64 |
| SIMT_STS | 32 | 32 | 1.00 | 375 | 8192 B | 21.85 B/cyc | 95.34 | 0.23 | 54 |
| SIMT_FSETP | 128 | 128 | 1.00 | 305 | 4096 el | 13.43 el/cyc | 32.83 | 0.41 | 8.5 |
| SIMT_FMUL | 64 | 64 | 1.00 | 320 | 2048 el | 6.40 el/cyc | 41.37 | 0.15 | 11 |
| SIMT_SEL | 128 | 128 | 1.00 | 281 | 4096 el | 14.58 el/cyc | 40.4 | 0.36 | 8 |

**Table 3b. Full VF census — SIMT Opmatch (every popped opcode).**

| Opcode | Issues | Role |
| --- | ---: | --- |
| SIMT_IADD_I | 128 | float2 address math |
| SIMT_FSETP | 128 | `x > hi` and `x < lo` |
| SIMT_SEL | 128 | `hi` else (`lo` else `prod`) |
| SIMT_LDS | 96 | `x` and `scale` float2, plus `lo` / `hi` once per warp |
| SIMT_FMUL | 64 | `prod = x * scale` (before the compares) |
| SIMT_S2R | 32 | thread index |
| SIMT_STS | 32 | float2 store of `y` |
| SIMT_SHFI | 16 | shift in the address |
| SIMT_LEA | 16 | address helper |
| SIMT_END | 16 | warp end |

- LDS Work = 64×256 B (`x` and `scale` float2). The other 32 LDS issues are the per-warp `lo` / `hi` scalars, not extra tile bytes. FSETP/SEL Work = 2×E. FMUL Work = E. STS Work = 32×256 B.
- **Coverage.** Focus busy unions overlap inside the 623 window (16 warps). No mid-body 0-IPC hole. No `BRANCH` / `START_DVG` / `END_DVG` (those were the Base nested `if`; Base `FSETP` was 176).
- **IADD_I (128)** is address setup. It is not a focus op and has no line in this note.

**Table 4. Roof — SIMT Opmatch at t512.**

| Op | Effective | Expected (t512 / study) |
| --- | ---: | ---: |
| SIMT_LDS | 36.25 B/cyc | 95.95 B/cyc |
| SIMT_STS | 21.85 B/cyc | 95.34 B/cyc |
| SIMT_FSETP | 13.43 el/cyc | 32.83 el/cyc |
| SIMT_FMUL | 6.40 el/cyc | 41.37 el/cyc |
| SIMT_SEL | 14.58 el/cyc | 40.4 el/cyc |

- Unique-traffic roof = max(16384÷95.95, 8192÷95.34, 4096÷32.83, 2048÷41.37, 4096÷40.4) = **170.8 cyc** (load-bound). Measured 623 → **3.65×**.
- SEL Expected is the CF1 study ceiling (40.4). The registry cell 12.98 at t512 is the fragmented one and is not the line. FMUL Eff/Exp 0.15 is the furthest under; it is not the binding pipe.

## 5. Running IPC

- Issue rate is the table number (issues inside VF ÷ VF). The figures draw that same count in bins of 20. Bar length is active time, not extra issues.
- Pipes: `RVEC`. Nothing omitted.
- SIMT Opmatch t512: **1.05 iss/cyc** (656 / 623). Logs: `runs/opmatch-simt-e2048-t512/logs/`.
- SIMD Base lanes 64: **1.75 iss/cyc** (263 / 150). Logs: `runs/base-simd-e2048-t64/logs/`.

![Figure 1. SIMT Opmatch, Instr IPC, thread 512](plots/kept-simt-opmatch-t512-instr.png)

![Figure 2. SIMT Opmatch, Warp IPC, thread 512](plots/kept-simt-opmatch-t512-warp.png)

- Figure 1 is warp 0. `FMUL` bars sit before `FSETP` and `SEL` because `prod` is formed first (Table 1).

![Figure 3. SIMD Base, Instr IPC, lanes 64](plots/kept-simd-base-l64-instr.png)

## 6. Hand-written

- Skipped at ask-first. No hand-written CCE body.

## 7. Head-to-head

**Table 5. Kept schedules, E = 2048.**

| Shape | SIMT VF (cyc) | SIMD VF (cyc) | Delta (cyc) | Ratio |
| --- | ---: | ---: | ---: | ---: |
| E = 2048 | 623 (Opmatch, t512) | **150** (Base, lanes 64) | 473 | 4.15 |

- Delta = SIMT VF − SIMD VF. Ratio = SIMT VF ÷ SIMD VF. Logs: `runs/opmatch-simt-e2048-t512/logs/`, `runs/base-simd-e2048-t64/logs/`.
- One shape, so there is no ratio-vs-size figure.

### 7.1 Instruction census

**Table 6. Same work, both kept schedules.**

| Role | Unique work | SIMT Opmatch | SIMD Base |
| --- | --- | --- | --- |
| Load `x` + `scale` | 16384 B | `SIMT_LDS` 64 of the 96 | `RV_VLD` 64 |
| `lo` / `hi` | 2 scalars | `SIMT_LDS` 32 (16 warps × 2) | `RV_SLDI` 2 + `RV_VDUPS` 2 |
| Multiply | 2048 el | `SIMT_FMUL` 64 | `RV_VMUL` 32 |
| Compare | 4096 el | `SIMT_FSETP` 128 | `RV_VCMP_LT` 32 + `RV_VCMP_GT` 32 |
| Select | 4096 el | `SIMT_SEL` 128 | `RV_VSEL` 64 |
| Store `y` | 8192 B | `SIMT_STS` 32 | `RV_VST` 32 |

- A SIMT issue covers 32 lanes. A SIMD issue covers 64 lanes. Compare, select, and multiply issue counts are therefore **2×** on SIMT (128/64, 128/64, 64/32). Stores match because the SIMT store is a `float2` (64 elements per warp issue).

**Reason the SIMD window is 4.15× shorter.**

- **Width, about 2×.** The 2× issue cut above is the lane-width cut. It does not by itself make a 4.15× VF cut.
- **Overlap, the rest.** SIMD runs one pipe and finishes in 150 cyc, **2.14×** its 70-cyc VSEL floor (Table 2b). SIMT runs 16 warps at **1.05 iss/cyc** and finishes in 623 cyc, **3.65×** its 170.8-cyc LDS roof (Table 4). The warps do not stack tightly enough to close that roof.
- **Same arithmetic.** Both bodies multiply every element, then compare, then select. SIMD is shorter because each issue is wider and the vector chain overlaps. It is not shorter because it skips the out-of-range product. SIMT Opmatch already removed the divergent `if` (Base was 740 cyc). Divergence is not the remaining gap.

- Suggestions:
  - Table 4: SIMT residual above 171 cyc is warp stagger plus `IADD_I` ×128; FMUL at 0.15 of its line is not the binding pipe.
  - Table 2b: SIMD residual above 70 cyc is the outer `q` loop around an already-dense 32-vector chain.
  - Table 5: at E = 2048 the shorter window is SIMD Base, 150 vs 623.

## Appendix

- **Checkouts.** SIMT: `/home/onasismelchiorjeyakumar/workspace/tilelang`, `target="ascend"`, `build/lib/libtilelang.so` dated 2026-12-15, not rebuilt. SIMD: `/home/onasismelchiorjeyakumar/workspace/simd_exploration/tilelang`, `target="pto"`, library dated 2026-12-03, not rebuilt. PTOAS not used.
- **CANN.** `/mnt/fluxdata/Ascend/cann_92b2/cann-9.2.0-beta.2`. Record uses the npusim Ascend950 camodel (`Ascend950PR_9589`). Text dumps are regenerated from `instr.bin`.
- **How to run.** From `work/ST-Analysis/CF4/`:

```text
python run_case.py build  <simt|simd> 2048 <threads> <run-dir>
python run_case.py launch <simt|simd> 2048 <threads> <run-dir>
python run_case.py record <simt|simd> 2048 <threads> <run-dir>
```

- `threads` is the SIMT thread count, or 64 for SIMD lanes. `CF4_VARIANT=base|serial|opmatch` picks the body (`base` is the default). The run directory name does not.
- **Kept bodies.** SIMT Opmatch: `variants/cf4_opmatch.py`. SIMD Base: `src/cf4_simd.py`.
- **Not-kept sources.** `variants/cf4_serial.py`, `variants/cf4_simd_serial.py`, `variants/cf4_simd_opmatch.py`, `src/cf4_nested_if.py`.
- **Kept logs** (three veccore0 files each):
  - Table 3, Table 3b, Table 4, Figure 1, Figure 2: `runs/opmatch-simt-e2048-t512/logs/`
  - Table 2, Table 2b, Table 2c, Figure 3: `runs/base-simd-e2048-t64/logs/`
- **Figures.** `plots/kept-simt-opmatch-t512-instr.png`, `plots/kept-simt-opmatch-t512-warp.png`, `plots/kept-simd-base-l64-instr.png`.
- **Uarch and theory (not pasted here).** `simt-uarch/simt-uarch.md`, `simt-uarch/cf4-theoretical-simt.md`, `simd-uarch/simd-uarch.md`, `simd-uarch/cf4-theoretical-simd.md`. Climb log: `flow-note.md`. First bodies and the thread sweep: `Analysis.baseline.md`.
