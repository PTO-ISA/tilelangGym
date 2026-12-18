# CF4 theoretical SIMD

- Focus shape E = 2048. Lanes 64. 32 vectors.
- Lines: `simd-uarch.md`.
- Term = `ceil(issues / pops per cycle) + latency − 1`.
- Overlap bound = longest term. Serial bound = terms added.
- el/cyc = 2048 / VF.
- Effective = Work / Busy. Eff/Exp = Effective / Expected. **Eff/Exp ≤ 1** required.

**Expected** (single-op lines). No case Effective exceeds Expected.

| Op | Expected | Source |
| --- | ---: | --- |
| VLD | 512 B/cyc | CF1 offset form capacity (2 pop × 256 B) |
| VST | 512 B/cyc | same 2-pop reading as VLD (not the 1-pop `RV_VSTI` 256 B/cyc row) |
| VMUL | 128 el/cyc | registry |
| VCMP_GT / VCMP_LT | 64 el/cyc | CF1 compare pipe (1 pop) |
| VSEL | 64 el/cyc | CF1 |

## 1. Kernel flow

- GM → UB → `T.SimdVF` → UB → GM.
- Every issue is VL 64. No tail.
- Per vector (Base / Opmatch): load `x`, load `scale`, **multiply**, compare `>`, compare `<`, select twice, store.
- Same eager-product order as SIMT Opmatch: `fat = x * scale` is formed before the selects, because both selects take `fat` as an operand.
- `lo` and `hi` are broadcast once (`RV_VDUPS`).

## 2. Theoretical estimation

**Table 1.** Pop-and-latency terms.

| Op | Issues | Term (cyc) |
| --- | ---: | ---: |
| VLD | 64 | 40 |
| VST | 32 | 24 |
| VMUL | 32 | 23 |
| VCMP_GT | 32 | 38 |
| VCMP_LT | 32 | 38 |
| VSEL | 64 | 70 |
| VDUPS | 2 | 8 |
| serial sum |  | **241** |
| overlap (longest) | VSEL | **70** |

- Base VF 150. 150 / 241 = 0.62 against the serial sum. 150 / 70 = 2.14 against the overlap bound.

## 3. Case implementation

### Base

- One serial loop over 32 vectors. Inside one vector, multiply / compares / selects overlap.
- No 0-IPC hole in the body. Figure uses `--origin first` (20 ticks dropped from the picture). Tables use the full 150-cycle VF.

**Table 2.** Base rates (VF 150).

| Op | Issues | Work | Busy | Effective | Expected | Eff/Exp |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| VLD | 64 | 16384 B | 75 | 218.5 B/cyc | 512 B/cyc | 0.43 |
| VST | 32 | 8192 B | 86 | 95.3 B/cyc | 512 B/cyc | 0.19 |
| VMUL | 32 | 2048 el | 85 | 24.1 el/cyc | 128 el/cyc | 0.19 |
| VCMP_GT | 32 | 2048 el | 86 | 23.8 el/cyc | 64 el/cyc | 0.37 |
| VCMP_LT | 32 | 2048 el | 83 | 24.7 el/cyc | 64 el/cyc | 0.39 |
| VSEL | 64 | 4096 el | 85 | 48.2 el/cyc | 64 el/cyc | 0.75 |

- VDUPS: 2 issues, busy 7. No capacity line.

**Figure 1. Base SIMD, Instr IPC, lanes 64.** Pipes `RVEC`. Origin shifted to the first kept issue.

![Base SIMD Instr IPC](plots/base-instr.png)

- Issue rate on the full VF: 263 / 150 = 1.75 iss/cyc.

### Serial — not kept

- Two passes. Pass 1 stores `x * scale`. Pass 2 reloads and selects. Inserts `RV_SMEM_BAR` (busy 39).
- VF **200**, longer than Base 150. Discarded.

**Table 3.** Serial rates (VF 200).

| Op | Issues | Work | Busy | Effective | Expected | Eff/Exp |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| VLD | 128 | 32768 B | 129 | 254.0 B/cyc | 512 B/cyc | 0.50 |
| VST | 64 | 16384 B | 126 | 130.0 B/cyc | 512 B/cyc | 0.25 |
| VMUL | 32 | 2048 el | 40 | 51.2 el/cyc | 128 el/cyc | 0.40 |
| VCMP_GT | 32 | 2048 el | 69 | 29.7 el/cyc | 64 el/cyc | 0.46 |
| VCMP_LT | 32 | 2048 el | 67 | 30.6 el/cyc | 64 el/cyc | 0.48 |
| VSEL | 64 | 4096 el | 70 | 58.5 el/cyc | 64 el/cyc | 0.91 |

- VLD / VST work is doubled (product round-trip through UB).

**Figure 2. Serial SIMD, Instr IPC.** Not kept. Origin shifted.

![Serial SIMD Instr IPC](plots/serial-instr.png)

### Opmatch — not kept

- Same loop as Base. Compare is `vcmps` (scalar) instead of `vcmp` (broadcast).
- Emitted `RV_VCMPS_LT` 32 and `RV_VCMPS_GT` 32. VDUPS still 2.
- VF **150**, same as Base. Discarded.
- Busy matches Base (VLD 75, VST 86, VMUL 85, VSEL 85, compares 83 / 86). Eff/Exp same as Table 2.

**Figure 3. Opmatch SIMD, Instr IPC.** Not kept. Origin shifted.

![Opmatch SIMD Instr IPC](plots/opmatch-instr.png)

### Conclusion

- vs bound = VF / 241.

**Table 4.** Methods vs serial-model sum.

| Schedule | VF | el/cyc | vs bound |
| --- | ---: | ---: | ---: |
| overlap | 70 | 29.26 | — |
| serial model | 241 | 8.50 | 1.00 |
| Base | **150** | 13.65 | 0.62 |
| Serial | 200 | 10.24 | 0.83 |
| Opmatch | 150 | 13.65 | 0.62 |

**Table 5.** Per-operator Effective by method.

| Op | Expected | Base | Serial |
| --- | ---: | ---: | ---: |
| VLD (B/cyc) | 512 | 218.5 | 254.0 |
| VST (B/cyc) | 512 | 95.3 | 130.0 |
| VMUL (el/cyc) | 128 | 24.1 | 51.2 |
| VCMP_GT (el/cyc) | 64 | 23.8 | 29.7 |
| VCMP_LT (el/cyc) | 64 | 24.7 | 30.6 |
| VSEL (el/cyc) | 64 | 48.2 | 58.5 |

- Kept schedule is Base. Opmatch ties it. Serial is longer because the product round-trips through UB.
- Every Eff/Exp ≤ 1. No Expected raise needed on the SIMD side.

## 4. Limitations

- VDUPS has no capacity row.
- VCMP_GT and VCMPS_* use the LT pop and latency. No separate row.
- VST Expected uses the 2-pop 512 B/cyc reading. Registry `RV_VSTI` is 1 pop / 256 B/cyc.

## 5. Exploration

- Serial: not kept. VF 200 vs Base 150. Source `variants/cf4_simd_serial.py`. Figure 2.
- Opmatch: not kept. VF 150. Source `variants/cf4_simd_opmatch.py`. Figure 3.
