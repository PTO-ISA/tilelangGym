# CF4 theoretical SIMT

- Focus shape E = 2048. Best thread **512**.
- Lines: `simt-uarch.md`.
- el/cyc = 2048 / VF.
- vs bound = measured VF / serial-model sum.
- Effective = Work / Busy. Eff/Exp = Effective / Expected. **Eff/Exp ≤ 1** required.

**Expected** (single-op lines). Consistency: every case Effective ≤ Expected.

| Op | Expected | Source |
| --- | ---: | --- |
| LDS | 95.95 B/cyc | registry size-scaled LDS.b32 @512 |
| STS | 95.34 B/cyc | registry coalesced STS @512 (128 B cell) |
| FSETP | 32.83 el/cyc | registry drained Schedule 2 @512 |
| FMUL | 41.37 el/cyc | registry drained Schedule 2 @512 |
| SEL | **40.4 el/cyc** | CF1 study ceiling (max case Effective 40.35). Registry 12.98 @512 is the fragmented over-fill cell — stale for this study. CF3 used 26.7 for one-select; CF1 is the better line |

## 1. Kernel flow

- GM → UB → `T.SimtVF` → UB → GM.
- One thread at 512 owns 4 elements.
- Math: `y = (x > hi) ? hi : ((x < lo) ? lo : x * scale)`.
- Base / Serial emit a nested `if` → `FSETP` + divergence (`BRANCH` / `START_DVG` / `END_DVG`) + `FMUL` on the fat path.
- Opmatch emits `T.Select`. The compiler lowers that as **multiply first, then compare/select**:

```text
prod = x * scale          # FMUL
y = Select(x > hi, hi, Select(x < lo, lo, prod))   # FSETP + SEL
```

- So on Opmatch, `FMUL` before `FSETP`/`SEL` is the emitted spelling, not a chart bug. `Select` needs `prod` as an operand, so the product is formed before the selects.

## 2. Theoretical estimation

- Unique work at E = 2048: LDS 16384 B (x and scale), STS 8192 B, FSETP 4096 compares, FMUL 2048 products.
- Serial-model sum uses the four Base opcodes (no SEL, no DVG).

**Table 1.** Serial-model terms at thread 512.

| Op | Work | Expected | Term (cyc) |
| --- | ---: | ---: | ---: |
| LDS | 16384 B | 95.95 B/cyc | 170.8 |
| STS | 8192 B | 95.34 B/cyc | 85.9 |
| FSETP | 4096 el | 32.83 el/cyc | 124.8 |
| FMUL | 2048 el | 41.37 el/cyc | 49.5 |
| sum |  |  | **430.9** |

- Base VF 740. 740 / 430.9 = 1.72.
- Weakest Base case/line is FMUL (0.13).

## 3. Case implementation

### Base

- One thread owns 4 elements.
- Stages: load `x` and `scale` → per-element compare / diverge / multiply → store as `float2`.
- No all-warp 0-IPC hole.

**Table 2.** Base rates (VF 740).

| Op | Issues | Work | Busy | Effective | Expected | Eff/Exp |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| LDS | 128 | 16384 B | 605 | 27.08 B/cyc | 95.95 B/cyc | 0.28 |
| STS | 32 | 8192 B | 246 | 33.30 B/cyc | 95.34 B/cyc | 0.35 |
| FSETP | 176 | 5632 el | 472 | 11.93 el/cyc | 32.83 el/cyc | 0.36 |
| FMUL | 64 | 2048 el | 373 | 5.49 el/cyc | 41.37 el/cyc | 0.13 |

- FSETP work is 176 × 32, above the 4096 unique compares. Extra issues are divergent re-compares.
- STS Expected is the 128 B registry cell. This body issues 256 B `float2` stores.

**Figure 1. Base SIMT, Instr IPC, thread 512.** Pipes `RVEC`. Nothing omitted.

![Base SIMT Instr IPC](plots/base-instr.png)

**Figure 2. Base SIMT, Warp IPC, thread 512.**

![Base SIMT Warp IPC](plots/base-warp.png)

- Issue rate: 1072 / 740 = 1.45 iss/cyc.

### Serial — not kept

- Bands: load → multiply every element → nested `if` overwrites out-of-range → store.
- VF **878**, longer than Base 740. Discarded.

**Table 3.** Serial rates (VF 878).

| Op | Issues | Work | Busy | Effective | Expected | Eff/Exp |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| LDS | 96 | 16384 B | 315 | 52.01 B/cyc | 95.95 B/cyc | 0.54 |
| STS | 32 | 8192 B | 243 | 33.71 B/cyc | 95.34 B/cyc | 0.35 |
| FSETP | 176 | 5632 el | 589 | 9.56 el/cyc | 32.83 el/cyc | 0.29 |
| FMUL | 96 | 3072 el | 398 | 7.72 el/cyc | 41.37 el/cyc | 0.19 |

- FMUL issues 64 → 96. BRANCH issues 144.

**Figure 3. Serial SIMT, Instr IPC, thread 512.** Not kept.

![Serial SIMT Instr IPC](plots/serial-instr.png)

**Figure 4. Serial SIMT, Warp IPC, thread 512.** Not kept.

![Serial SIMT Warp IPC](plots/serial-warp.png)

### Opmatch — kept

- `lo` / `hi` read once. Body is `T.Select`.
- Emitted order per `float2` chunk: **FMUL → FSETP → SEL → STS**. No `BRANCH` / `START_DVG` / `END_DVG`.
- Issues: FSETP 128, SEL 128, FMUL 64.
- VF **623**. Shorter than Base 740 by 117 cycles. Kept.

**Table 4.** Opmatch rates (VF 623).

| Op | Issues | Work | Busy | Effective | Expected | Eff/Exp |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| LDS | 96 | 16384 B | 452 | 36.25 B/cyc | 95.95 B/cyc | 0.38 |
| STS | 32 | 8192 B | 375 | 21.85 B/cyc | 95.34 B/cyc | 0.23 |
| FSETP | 128 | 4096 el | 305 | 13.43 el/cyc | 32.83 el/cyc | 0.41 |
| FMUL | 64 | 2048 el | 320 | 6.40 el/cyc | 41.37 el/cyc | 0.15 |
| SEL | 128 | 4096 el | 281 | 14.58 el/cyc | 40.4 el/cyc | 0.36 |

- SEL work = 128 × 32 = 4096 el (two selects per element). Eff/Exp 0.36 under the CF1 ceiling.
- No all-warp 0-IPC hole. Warp 0 finishes early; later warps still issue.

**Figure 5. Opmatch SIMT, Instr IPC, thread 512.** Warp 0 only. FMUL bars sit before FSETP/SEL because the Select spelling forms `prod` first (see §1).

![Opmatch SIMT Instr IPC](plots/opmatch-instr.png)

**Figure 6. Opmatch SIMT, Warp IPC, thread 512.**

![Opmatch SIMT Warp IPC](plots/opmatch-warp.png)

- Issue rate: 656 / 623 = 1.05 iss/cyc.

### Conclusion

- vs bound = measured VF / 430.9.

**Table 5.** Methods vs serial-model sum.

| Schedule | VF | el/cyc | vs bound |
| --- | ---: | ---: | ---: |
| serial model | 430.9 | 4.75 | 1.00 |
| Base | 740 | 2.77 | 1.72 |
| Serial | 878 | 2.33 | 2.04 |
| Opmatch | **623** | 3.29 | 1.45 |

**Table 6.** Per-operator Effective by method (Expected in header units).

| Op | Expected | Base | Serial | Opmatch |
| --- | ---: | ---: | ---: | ---: |
| LDS (B/cyc) | 95.95 | 27.08 | 52.01 | 36.25 |
| STS (B/cyc) | 95.34 | 33.30 | 33.71 | 21.85 |
| FSETP (el/cyc) | 32.83 | 11.93 | 9.56 | 13.43 |
| FMUL (el/cyc) | 41.37 | 5.49 | 7.72 | 6.40 |
| SEL (el/cyc) | 40.4 | — | — | 14.58 |

- Kept schedule is Opmatch. FMUL is still ~0.15 of its line. Divergence ops are gone.

## 4. Limitations

- `BRANCH` / `START_DVG` / `END_DVG` have no pure-burst line. Present on Base, absent on Opmatch.
- STS Expected is a 128 B cell; the kernel store is 256 B.
- SEL Expected is the CF1 study ceiling (40.4), not the registry 12.98 @512. Registry ladder re-climb past that ceiling is still open (same note as CF1).
- Opmatch cannot put FMUL after the compares without changing the Select spelling: `prod` is an input to `SEL`.

## 5. Exploration

- Serial: not kept. VF 878 vs Base 740. Source `variants/cf4_serial.py`. Figures 3–4.
- Opmatch: kept. VF 623. Source `variants/cf4_opmatch.py`. Figures 5–6.
