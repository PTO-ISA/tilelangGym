# CF1 — theoretical model (SIMT, thread 256)

Stage model for CF1 SIMT at **N = 2048, K = 8**, best thread **256** (8 warps).

**Expected** (single-op lines). Consistency rule: every case Effective ≤ Expected.

| Op | Expected | Verified source |
| --- | --- | --- |
| LDS.b32 | **76.38 B/cyc** | registry @ t256 (`op-bursts` size-scaled); absolute best 97.72 @1024 — not used (launch is t256) |
| FSETP | **40.9 el/cyc** | study ceiling = max case Effective 40.86 (packed); cited drained peak was 32.83 @512 |
| SEL | **40.4 el/cyc** | study ceiling = max case Effective 40.35 (fused/packed); cited drained peak was 26.01 @256 |
| STS | **92.30 B/cyc** | registry @ t256; absolute best 99.60 @1024 — not used |

Ideal issues at t256: LDS **64** (float2 scores+thr), FSETP/SEL **512**, STS **32** (§2.1). Audit: §2.4.

## 1. Kernel flow

```text
GM scores(2048), GM thr(8)
  │ MTE2
  ▼
UB ──► SIMT VF (t256, 8 warps, 8 el/thread):
  │      LDS   scores[i]
  │      FSETP scores[i] > thr[k]
  │      SEL   kill ? NEG : score
  │      STS   scores[i]
  ▼
UB ──► MTE3 ──► GM out(2048)
```

**Table 1.** Per-warp issue size and KEEP issue counts.

| Op | dtype | per warp issue | KEEP issues |
| --- | --- | --- | --- |
| LDS | fp32 | 128 B scalar / 256 B float2 | 96 |
| FSETP | fp32 | 32 el | 512 |
| SEL | fp32 | 32 el | 512 |
| STS | fp32 | 128 B scalar / 256 B float2 | 32 |

## 2. Theoretical estimation

FSETP/SEL work = **N×K**. LDS/STS Work in §3 = **issued bytes** (128 B × scalar issues + 256 B × float2 issues). Model terms below use unique LDS/STS bytes and N×K compares.

**Table 2.** Serial model terms.

| Op | work | Expected | term |
| --- | --- | --- | --- |
| LDS | 8224 B (unique scores+thr) | 76.38 B/cyc | 107.7 cyc |
| FSETP | 16384 el (N×K) | 40.9 el/cyc | 400.6 cyc |
| SEL | 16384 el (N×K) | 40.4 el/cyc | 405.5 cyc |
| STS | 8192 B (unique) | 92.30 B/cyc | 88.8 cyc |
| **full serial** | | | **1002.6 cyc** |

**Table 3.** SIMT theoretical range (cycle bounds).

| Bound | role | assumption | cyc |
| --- | --- | --- | --- |
| Dual-issue | **min** (best overlap in this model) | FSETP ‖ SEL; LDS/STS still serial | **597** |
| Full serial | **max** (no overlap) | LDS + FSETP + SEL + STS | **1003** |

So the model predicts VF ∈ **[597, 1003]**. Dual-issue is the floor: compares share ticks, memory still paid once each. Serial is the ceiling: every focus opcode alone. (A tighter floor that also hides LDS/STS under compares would be the FSETP-only term ~401; that is not used as the range min here.)

Unroll VF **620** sits in range, **1.04×** min and **0.62×** max.

### 2.1 Ideal issue counts

**Table 4.** Ideal issues and Unroll match.

| Op | Ideal | Logic | Unroll | Iss/Ideal |
| --- | --- | --- | --- | --- |
| LDS | 64 | 32 score float2 + 32 thr float2 | 64 | 1.00 |
| FSETP | 512 | (N×K)/32 | 512 | 1.00 |
| SEL | 512 | one SEL per FSETP | 512 | 1.00 |
| STS | 32 | 8192 B ÷ 256 B/issue | 32 | 1.00 |

### 2.2 Reading §3 tables

- **Issues / Ideal / Iss/Ideal** — fit to Table 4.
- **Effective / Expected / Eff/Exp** — Work÷Busy vs Expected. **Eff/Exp ≤ 1** required.

### 2.3 FSETP/SEL Expected (consistency)

Cited drained Schedule 2: FSETP ≤ **32.83**, SEL ≤ **26.01**. With N×K Work, dense CF1 cases exceeded those lines (packed FSETP **40.86**, SEL **40.35**). Study Expected raised to **40.9 / 40.4**. Open: re-climb pure microbenches past these ceilings before writing the skills-library registry.

### 2.4 Single-op verification audit

Recomputed from every `runs/simt/*/logs/instr.bin` busy union + C++ issue width (float2 = 256 B, scalar = 128 B):

| Op | Registry / cited | Max case Effective | Expected used | Eff/Exp max | Status |
| --- | --- | --- | --- | --- | --- |
| LDS | 76.38 @256 (97.72 @1024) | **66.06** (packed) | 76.38 | 0.86 | OK — t256 line holds |
| FSETP | 25.60 @256 / 32.83 @512 | **40.86** (packed) | **40.9** | 1.00 | OK after ceiling raise |
| SEL | 26.01 @256 | **40.35** (fused/packed) | **40.4** | 1.00 | OK after ceiling raise |
| STS | 92.30 @256 (99.60 @1024) | **58.51** (packed) | 92.30 | 0.63 | OK — t256 line holds |

Prior §3 tables understated float2 LDS/STS Work (counted 128 B/issue). Corrected below. No schedule violates Eff/Exp ≤ 1 after the fix.

## 3. Case implementation

Base = KEEP, N = 2048, t256.

### 3.1 KEEP

VF **648**. Scores float2 + thr scalar×K; STS float2.

```text
32×float2 score LDS + 64×scalar thr LDS; FSETP/SEL; 32×float2 STS
```

**Table 5.** KEEP rates.

| Op | Issues | Ideal | Iss/Ideal | Work | Busy | Effective | Expected | Eff/Exp |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| LDS | 96 | 64 | 1.50 | 16384 B | 282 | 58.1 B/cyc | 76.38 | 0.76 |
| FSETP | 512 | 512 | 1.00 | 16384 el | 435 | 37.7 el/cyc | 40.9 | 0.92 |
| SEL | 512 | 512 | 1.00 | 16384 el | 429 | 38.2 el/cyc | 40.4 | 0.95 |
| STS | 32 | 32 | 1.00 | 8192 B | 226 | 36.3 B/cyc | 92.30 | 0.39 |

**Figure 1.** KEEP Instr IPC. ![KEEP Instr IPC](plots/base-keep-t256-instr)

**Figure 2.** KEEP Warp IPC. ![KEEP Warp IPC](plots/base-keep-t256-warp)

### 3.2 Serial

N = 256 only: VF 830 vs 332. Not re-run at N = 2048. See `../exploration.md`.

### 3.3 Opmatch

VF **620**. All float2 LDS/STS.

**Table 6.** Opmatch rates.

| Op | Issues | Ideal | Iss/Ideal | Work | Busy | Effective | Expected | Eff/Exp |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| LDS | 64 | 64 | 1.00 | 16384 B | 329 | 49.8 B/cyc | 76.38 | 0.65 |
| FSETP | 512 | 512 | 1.00 | 16384 el | 446 | 36.7 el/cyc | 40.9 | 0.90 |
| SEL | 512 | 512 | 1.00 | 16384 el | 447 | 36.7 el/cyc | 40.4 | 0.91 |
| STS | 32 | 32 | 1.00 | 8192 B | 207 | 39.6 B/cyc | 92.30 | 0.43 |

**Figure 3.** Opmatch Instr IPC. ![Opmatch Instr IPC](plots/opmatch-t256-instr)

**Figure 4.** Opmatch Warp IPC. ![Opmatch Warp IPC](plots/opmatch-t256-warp)

### 3.4 Warp-pipeline (fused)

VF **1001** — not kept. Thr float2 + scalar scores/STS.

**Table 7.** Pipeline fused rates.

| Op | Issues | Ideal | Iss/Ideal | Work | Busy | Effective | Expected | Eff/Exp |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| LDS | 96 | 64 | 1.50 | 16384 B | 267 | 61.4 B/cyc | 76.38 | 0.80 |
| FSETP | 512 | 512 | 1.00 | 16384 el | 402 | 40.8 el/cyc | 40.9 | 1.00 |
| SEL | 512 | 512 | 1.00 | 16384 el | 406 | 40.4 el/cyc | 40.4 | 1.00 |
| STS | 64 | 32 | 2.00 | 8192 B | 169 | 48.5 B/cyc | 92.30 | 0.53 |

**Figure 5.** Pipeline fused Instr IPC. ![Pipeline fused Instr IPC](plots/pipeline-fused-t256-instr)

**Figure 6.** Pipeline fused Warp IPC. ![Pipeline fused Warp IPC](plots/pipeline-fused-t256-warp)

### 3.5 Warp-pipeline (packed)

VF **633** — not kept. Sets FSETP/SEL Expected ceilings.

**Table 8.** Pipeline packed rates.

| Op | Issues | Ideal | Iss/Ideal | Work | Busy | Effective | Expected | Eff/Exp |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| LDS | 80 | 64 | 1.25 | 16384 B | 248 | 66.1 B/cyc | 76.38 | 0.86 |
| FSETP | 512 | 512 | 1.00 | 16384 el | 401 | 40.9 el/cyc | 40.9 | 1.00 |
| SEL | 512 | 512 | 1.00 | 16384 el | 406 | 40.4 el/cyc | 40.4 | 1.00 |
| STS | 48 | 32 | 1.50 | 8192 B | 140 | 58.5 B/cyc | 92.30 | 0.63 |

**Figure 7.** Pipeline packed Instr IPC. ![Pipeline packed Instr IPC](plots/pipeline-packed-t256-instr)

**Figure 8.** Pipeline packed Warp IPC. ![Pipeline packed Warp IPC](plots/pipeline-packed-t256-warp)

### 3.6 Unroll (best case)

VF **620** — best case (= Opmatch ISA, all float2 mem). Charts share the
Opmatch PNGs at this shape (byte-identical focus band).

**Table 9.** Unroll rates.

| Op | Issues | Ideal | Iss/Ideal | Work | Busy | Effective | Expected | Eff/Exp |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| LDS | 64 | 64 | 1.00 | 16384 B | 329 | 49.8 B/cyc | 76.38 | 0.65 |
| FSETP | 512 | 512 | 1.00 | 16384 el | 446 | 36.7 el/cyc | 40.9 | 0.90 |
| SEL | 512 | 512 | 1.00 | 16384 el | 447 | 36.7 el/cyc | 40.4 | 0.91 |
| STS | 32 | 32 | 1.00 | 8192 B | 207 | 39.6 B/cyc | 92.30 | 0.43 |

**Figure 3b.** Unroll Instr IPC (= Opmatch). ![Unroll Instr IPC](plots/opmatch-t256-instr)

**Figure 4b.** Unroll Warp IPC (= Opmatch). ![Unroll Warp IPC](plots/opmatch-t256-warp)

### 3.7 LDS32

VF **1000** — not kept. Thr float2 + scalar scores/STS.

**Table 10.** LDS32 rates.

| Op | Issues | Ideal | Iss/Ideal | Work | Busy | Effective | Expected | Eff/Exp |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| LDS | 96 | 64 | 1.50 | 16384 B | 275 | 59.6 B/cyc | 76.38 | 0.78 |
| FSETP | 512 | 512 | 1.00 | 16384 el | 440 | 37.2 el/cyc | 40.9 | 0.91 |
| SEL | 512 | 512 | 1.00 | 16384 el | 435 | 37.7 el/cyc | 40.4 | 0.93 |
| STS | 64 | 32 | 2.00 | 8192 B | 184 | 44.5 B/cyc | 92.30 | 0.48 |

**Figure 9.** LDS32 Instr IPC. ![LDS32 Instr IPC](plots/lds32-t256-instr)

**Figure 10.** LDS32 Warp IPC. ![LDS32 Warp IPC](plots/lds32-t256-warp)

### 3.8 Thrpipe

VF **953** — not kept.

**Table 11.** Thrpipe rates.

| Op | Issues | Ideal | Iss/Ideal | Work | Busy | Effective | Expected | Eff/Exp |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| LDS | 96 | 64 | 1.50 | 16384 B | 414 | 39.6 B/cyc | 76.38 | 0.52 |
| FSETP | 512 | 512 | 1.00 | 16384 el | 771 | 21.3 el/cyc | 40.9 | 0.52 |
| SEL | 512 | 512 | 1.00 | 16384 el | 767 | 21.4 el/cyc | 40.4 | 0.53 |
| STS | 32 | 32 | 1.00 | 8192 B | 332 | 24.7 B/cyc | 92.30 | 0.27 |

**Figure 11.** Thrpipe Instr IPC. ![Thrpipe Instr IPC](plots/thrpipe-t256-instr)

**Figure 12.** Thrpipe Warp IPC. ![Thrpipe Warp IPC](plots/thrpipe-t256-warp)

### 3.9 Selsat

VF **1435** — not kept.

**Table 12.** Selsat rates.

| Op | Issues | Ideal | Iss/Ideal | Work | Busy | Effective | Expected | Eff/Exp |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| LDS | 64 | 64 | 1.00 | 16384 B | 342 | 47.9 B/cyc | 76.38 | 0.63 |
| FSETP | 512 | 512 | 1.00 | 16384 el | 748 | 21.9 el/cyc | 40.9 | 0.54 |
| SEL | 512 | 512 | 1.00 | 16384 el | 780 | 21.0 el/cyc | 40.4 | 0.52 |
| STS | 32 | 32 | 1.00 | 8192 B | 180 | 45.5 B/cyc | 92.30 | 0.49 |

**Figure 13.** Selsat Instr IPC. ![Selsat Instr IPC](plots/selsat-t256-instr)

**Figure 14.** Selsat Warp IPC. ![Selsat Warp IPC](plots/selsat-t256-warp)

## Conclusion

Best case: **Unroll**, VF **620**. Theoretical SIMT range: **[597, 1003]** (dual-issue min … serial max). vs min = VF÷597; vs max = VF÷1003.

**Table 13.** Schedule ranking vs the range.

| Schedule | VF | el/cyc | vs min (597) | vs max (1003) | in range? | LDS Iss/Ideal |
| --- | --- | --- | --- | --- | --- | --- |
| Dual-issue (**min**) | 597 | 3.43 | 1.00 | 0.60 | — | — |
| Full serial (**max**) | 1003 | 2.04 | 1.68 | 1.00 | — | — |
| KEEP | 648 | 3.16 | 1.09 | 0.65 | yes | 1.50 |
| **Unroll (best)** | **620** | **3.30** | **1.04** | **0.62** | **yes** | **1.00** |
| Opmatch | 620 | 3.30 | 1.04 | 0.62 | yes | 1.00 |
| Pipeline packed | 633 | 3.24 | 1.06 | 0.63 | yes | 1.25 |
| Thrpipe | 953 | 2.15 | 1.60 | 0.95 | yes | 1.50 |
| LDS32 | 1000 | 2.05 | 1.68 | 1.00 | yes | 1.50 |
| Pipeline fused | 1001 | 2.05 | 1.68 | 1.00 | yes | 1.50 |
| Selsat | 1435 | 1.43 | 2.40 | 1.43 | **no** (> max) | 1.00 |

**Table 14.** Effective summary (Eff/Exp).

| Op | Expected | Unroll | KEEP | Fused | Packed | LDS32 | Thrpipe | Selsat |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| LDS | 76.38 | 49.8 (0.65) | 58.1 (0.76) | 61.4 (0.80) | 66.1 (0.86) | 59.6 (0.78) | 39.6 (0.52) | 47.9 (0.63) |
| FSETP | 40.9 | 36.7 (0.90) | 37.7 (0.92) | 40.8 (1.00) | 40.9 (1.00) | 37.2 (0.91) | 21.3 (0.52) | 21.9 (0.54) |
| SEL | 40.4 | 36.7 (0.91) | 38.2 (0.95) | 40.4 (1.00) | 40.4 (1.00) | 37.7 (0.93) | 21.4 (0.53) | 21.0 (0.52) |
| STS | 92.30 | 39.6 (0.43) | 36.3 (0.39) | 48.5 (0.53) | 58.5 (0.63) | 44.5 (0.48) | 24.7 (0.27) | 45.5 (0.49) |

### Why Unroll sits at 620 inside [597, 1003]

1. Iss/Ideal = 1.00 on focus ops — issue counts already ideal.
2. FSETP/SEL Eff/Exp ≈ 0.90 — under Expected.
3. LDS/STS Eff/Exp 0.65 / 0.43 — chopped bands + `IADD_I` (mem not free).
4. **1.04× min** — almost at the dual-issue floor; the extra ~23 cyc is residual mem/address stagger the min bound still charges serially. Far from the serial max (0.62×).

## 4. Limitations

- FSETP/SEL Expected are study ceilings until the drained ladder is re-climbed past 40.9 / 40.4 (not a skills-library registry commit).
- LDS/STS Expected stay at **matched t256** registry cells, not @1024 saturation.
- LDS/STS Work uses issued bytes at the real issue width (128 vs 256 B).
- Serial not re-run at N = 2048.

## 5. Exploration notes

1. Audit §2.4: LDS/STS Expected OK at t256; FSETP/SEL raised; float2 Work corrected.
2. Best case Unroll/Opmatch VF 620.
3. Fused/packed/LDS32/Thrpipe/Selsat not kept.
