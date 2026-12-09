# SV8 theoretical SIMD

- Shape: `R=64`, `C=128`, `G=16`. Lanes **64**. Tile = 8192 elements. One VF. No thread sweep.
- Working body: **Base** (`live`). SIMD climb has not started.
- Expected rates: single-opcode cells at lanes 64 (`simd-uarch/simd-uarch.md`).
- Per-schedule table: `Count` = issues. `Rate` = issued amount ÷ opcode busy. Issued amount = count × issue width. `Expected` = single-op rate.
- Issue width: 64 elements (256 B for load/store). `RV_VDIV` Expected is 32 el/cyc (pop 0.5).
- Conclusion `el/cyc` is the only payload figure: `8192 / VF`.
- Section order: ownership (VL view) → rate table → charts.
- Charts: `--pipes RVEC`, `--kind simd`, `--origin first` (x-axis starts at first `RVEC*`). Omit scalar/setup `SZEROEXT,SSHLI,SSUB,SMAX,SADD,SMIN,PLT,VLOOP,SMEM_BAR,SEND,SNOP,SMOVI,VDUPS,SMOVK,PSET`. No Warp IPC (SIMD).

A term is `ceil(issues / popped per cycle) + latency − 1`. The theoretical value is a **min–max** range. **Max** is the sum of the terms. **Min** is the two stages with their tails: each stage is its `RV_VLD` pipe plus the dependent ops that finish after that pipe. Those ops do not retire inside the load. `RV_VMAX` uses one pop per cycle in the model; the reduction microbench issued it once every 8 cycles because scalar ops sat between maxima — that gap is not the pipe.

## 1. Kernel flow

- Pack `X` outside the VF into `xt[t, n]`, float32, one lane per group.
- VF: `reduce_absmax` over `t` → `inv = 1 / max(scale, 1e-6)` → `yt[t, n] = xt[t, n] * inv`.
- Unpack to `Out`.

**Table 1. Base operators and model inputs.**

| Instruction | Per issue | Count | Popped / cyc | Latency |
| --- | --- | ---: | ---: | ---: |
| `RV_VLD` | 64 el, 256 B | 264 | 1 | 10 |
| `RV_VABS_FP` | 64 el | 128 | 1 | 6 |
| `RV_VMAX` | 64 el | 128 | 1 | 7 |
| `RV_VCMP_GT` | 64 el | 8 | 1 | 7 |
| `RV_VSEL` | 64 el | 8 | 1 | 7 |
| `RV_VDIV` | 64 el | 8 | 0.5 | 18 |
| `RV_VMUL` | 64 el | 128 | 1 | 9 |
| `RV_VST` | 64 el, 256 B | 136 | 1 | 10 |

## 2. Theoretical estimation

- `term = ceil(Count / pop) + latency − 1`. Max = sum of terms. Min = stage 1 + stage 2, each a load pipe plus the tail after it.

**Table 2. Opcode terms.**

| Instruction | Term |
| --- | ---: |
| `RV_VLD` | 273 |
| `RV_VABS_FP` | 133 |
| `RV_VMAX` | 134 |
| `RV_VCMP_GT` | 14 |
| `RV_VSEL` | 14 |
| `RV_VDIV` | 33 |
| `RV_VMUL` | 136 |
| `RV_VST` | 145 |
| **Max (sum)** | **882** |

- Stage 1 is 128 VL of `reduce_absmax` (`RV_VLD` → `RV_VABS_FP` → `RV_VMAX`). Load term `128 + 10 − 1 = 137`. The abs and the max finish after that pipe: tail `6 + 7`. Stage = **150**.
- Stage 2 is 128 VL of the multiply (`RV_VLD` → `RV_VMUL` → `RV_VST`). Load term **137**. The product finishes after the reload, and the store finishes after the product: tail `9 + 10`. Stage = **156**.
- The 8 compares, selects, and divides issue in stage 2. Their terms sit inside 156, so they do not add a further tail.
- Min = `150 + 156` = **306**. Theoretical value: **306–882**. `el/cyc` is `8192/306 = 26.8` at the min through `8192/882 = 9.29` at the max.
- Base VF 917 → `8192/917 = 8.93` el/cyc → `917/306 = 3.00×` the min → `917/882 = 1.04×` the max.

## 3. Case implementation

Ladder: **Base** only so far. Climb not started.

### Base

- Arm `live`, lanes 64. VF 917.
- Pack / unpack outside the VF. Trace: `runs/simd-live-r64c128g16-t64/logs/`.

```text
VL = 64. N = R*CG = 512 groups. One lane ↔ one group.

xt[t, n]:  t = 0..15 (element in group),  n = 0..511 (group = i*CG + g)

One VL strip (64 consecutive groups):
  lane 0 → group n0
  lane 1 → group n0+1
  …
  lane 63 → group n0+63
  8 strips cover n = 0 .. 511

Along t (serial G=16), each VL issue is one strip:
  xt[t, n0 : n0+64]     ← 64 el / 256 B

VF:
  reduce_absmax over t → scale[n]     # VLD + VABS + VMAX fold
  for each of 8 strips:
    inv = 1 / max(scale, 1e-6)        # VCMP + VSEL + VDIV
    for t in 0..15:
      yt[t, n] = xt[t, n] * inv       # VLD + VMUL + VST
```

**Table 3. Base rates.** Issued amount = Count × issue width.

| Instruction | Count | Rate | Expected |
| --- | ---: | ---: | ---: |
| `RV_VLD` | 264 | 155 B/cyc | 256 B/cyc |
| `RV_VABS_FP` | 128 | 37.6 el/cyc | 64 el/cyc |
| `RV_VMAX` | 128 | 35.6 el/cyc | 64 el/cyc |
| `RV_VCMP_GT` | 8 | 9.14 el/cyc | 64 el/cyc |
| `RV_VSEL` | 8 | 9.14 el/cyc | 64 el/cyc |
| `RV_VDIV` | 8 | 3.71 el/cyc | 32 el/cyc |
| `RV_VMUL` | 128 | 66.1 el/cyc | 64 el/cyc |
| `RV_VST` | 136 | 123 B/cyc | 256 B/cyc |

- Weak spots: the 8 compares, 8 selects, and 8 divides — latency bands, not a full pipe.
- `RV_VMUL` sits on (slightly above) the one-per-cycle Expected. Load / abs / max / store are near half.

**Figure 1. Base, Instr IPC, lanes 64.**

![SIMD Base](../plots/simd-base-instr.png)

- Figure 1 uses `--origin first`: tick 0 is the first `RVEC*` issue (VF-rel ~507). The ~485-tick front stall after `VF` is outside the chart.
- That stall is still real: scalar prologue then `JUMP` → `WAIT_FLAG`; zero issues until first RVEC. Not a data wait inside the body. RVEC I-stream is small (36 PCs, 140 B). Same silence appears before VF (~606 ticks after pack). Best fit: I-stream / fetch stall entering the VF body after pack.

### Conclusion

- `el/cyc = 8192 / VF`.

**Table 4. Schedules.**

| Schedule | VF | el/cyc |
| --- | ---: | ---: |
| Theoretical | 306 - 882 | 26.8 - 9.29 |
| **Base** | **917** | **8.93** |

- Working body: **Base** @ lanes 64.
- Open for climb: the eight divides and the floor pair, then repeated group loads.

## 4. Limitations

- The `RV_VMAX` microbench issued one max every 8 cycles (scalar ops between). Expected here is one pop per cycle, latency 7. The 8-cycle gap is not the pipe.
- `RV_VMUL` in Base is 66.1 el/cyc against Expected 64: busy 124 for 128 issues, so a few issues share a start tick.
- `T.max` (including the `1e-6` floor) emits `RV_VCMP_GT` + `RV_VSEL`, not `RV_VMAX`. Base maxima come from `T.reduce_max` inside `reduce_absmax`.
- Eight divides and eight floor pairs pay latency; they do not reach the streaming Expected rates.

## 5. Exploration notes

Path: **Base 917** only. No Serial / Op-matched / other climb arms yet.

- Opening levers: short `RV_VDIV` and floor (`VCMP`/`VSEL`), then loads that repeat a group.
- SIMT working body is Warp reduce WR3 @1024, VF 2577 (`simt-uarch/SV8-theoretical-simt.md`).
