# SV8 SIMT single-opcode rates

One opcode per launch, hand-written CCE. Busy time is the union of the per-warp `[issue, completion]` windows, both ticks included. The chart thread is **512**, the best thread from `Analysis.baseline.md`. Every Instr IPC and Warp IPC figure uses that thread, pipes `RVEC`, and no omit list. Rate tables sweep 128 / 256 / 512 / 1024.

## 1. Case config

Focus shape of the kernel is `R=64`, `C=128`, `G=16`, float16 in and out, float32 scale. These launches are not that kernel. Each one repeats one opcode. Work per thread is 32 elements except `SIMT_LDS`, whose playbook body holds `N=8192` fixed.

Opcode cells used in this note:

| Op | Dtype | Per warp issue | Active cycles |
| --- | --- | --- | --- |
| `SIMT_LDS` | packed fp16 | 128 B | 28–48 |
| `SIMT_F2F` | fp16 to fp32 | 64 elements | 9 |
| `SIMT_FMNMX` | fp32 abs | 32 elements | 9 |
| `SIMT_FDIV_I` | fp32 reciprocal | 32 elements | 19 |
| `SIMT_FMUL` | fp32 multiply | 32 elements | 10–11 |
| `SIMT_STS` | fp32 store | 128 B | 21 |

## 2. SIMT_LDS

### 2.1 Schedule 2 — packed uint32

Body: `cce/examples/lds/schedule-2.asc`. Fixed `N=8192` fp16 elements. One warp issue moves 32 words.

```text
UB uint32:  [w0 w1 … w31][w32 …]
warp issue: lane0→w0 … lane31→w31     ← 32 × 4 B = 128 B
index: tid + i * threads
```

**Table 1. LDS Schedule 2, bytes / busy cycles.**

| threads | busy | B/cyc | run |
| --- | ---: | ---: | --- |
| 128 | 341 | 48.05 | `simt-uarch/runs/lds-s2-t128/logs/` |
| 256 | 203 | 80.71 | `simt-uarch/runs/lds-s2-t256/logs/` |
| **512** | **273** | **60.01** | `simt-uarch/runs/lds-s2-t512/logs/` |
| 1024 | 455 | 36.01 | `simt-uarch/runs/lds-s2-t1024/logs/` |

The fall after 256 is the fixed `N`. Work per thread shrinks as the thread count grows.

### 2.2 Schedule 2 size-scaled — WPT scales with threads

Body: `simt-uarch/cce/lds-size.asc`. Same uint32 pack and strided index, but pairs per thread are pinned at 96 (`-DSIMT_WPT=96`), the playbook's size-scaled cell. One thread count needed the UB cap: at 1024 the buffer would be 393 KB against the 248 KB limit, so 1024 runs 28 pairs per thread.

**Table 1b. LDS size-scaled, bytes / busy cycles.**

| threads | pairs/thread | issues | busy | B/cyc | run |
| --- | ---: | ---: | ---: | ---: | --- |
| 128 | 96 | 384 | 1034 | 47.54 | `simt-uarch/runs/lds-size-t128/logs/` |
| 256 | 96 | 768 | 1311 | 74.98 | `simt-uarch/runs/lds-size-t256/logs/` |
| **512** | **96** | **1536** | **2027** | **96.99** | `simt-uarch/runs/lds-size-t512/logs/` |
| 1024 | 28 | 896 | 1255 | 91.38 | `simt-uarch/runs/lds-size-t1024/logs/` |

The 512 cell beats the fixed-`N` body by 60 percent: 96.99 against 60.01. The playbook peak at 512 was 95.95; this run lands on it. 128 stays low — eight warps cannot hide the load latency at this width.

**Figure 1b. LDS size-scaled, Instr IPC, thread 512.**

![LDS size-scaled](plots/lds-size-instr.png)

**Figure 1. LDS Schedule 2, Instr IPC, thread 512.**

![LDS Schedule 2](plots/lds-s2-instr.png)

**Figure 2. LDS Schedule 2, Warp IPC, thread 512.**

![LDS Schedule 2 warps](plots/lds-s2-warp.png)

## 3. SIMT_F2F

### 3.1 Schedule 4 — half2, barrier around the convert band

Body: `cce/examples/f2f/schedule-4.asc`. 32 elements per thread. One warp issue converts 64 values.

```text
preload uint32          BARRIER        half2 convert band
w0  ▓▓▓▓▓▓▓▓▓▓            |||            ████████████
…                         |||            ████████████
```

**Table 2. F2F Schedule 4, elements / busy cycles.**

| threads | busy | el/cyc | run |
| --- | ---: | ---: | --- |
| 128 | 39 | 105.03 | `simt-uarch/runs/f2f-s4-t128/logs/` |
| 256 | 78 | 105.03 | `simt-uarch/runs/f2f-s4-t256/logs/` |
| **512** | **432** | **37.93** | `simt-uarch/runs/f2f-s4-t512/logs/` |
| 1024 | 1103 | 29.71 | `simt-uarch/runs/f2f-s4-t1024/logs/` |

The rate holds through 256 and then falls. The convert band over-fills once the warp count passes 256.

**Figure 3. F2F Schedule 4, Instr IPC, thread 512.**

![F2F Schedule 4](plots/f2f-s4-instr.png)

**Figure 4. F2F Schedule 4, Warp IPC, thread 512.**

![F2F Schedule 4 warps](plots/f2f-s4-warp.png)

### 3.2 Probe — the same body without the barriers

Body: `simt-uarch/cce/f2f-nobar.asc`. Schedule 3 spelling (uint32 preload, reinterpret, `__half22float2`) with both `asc_syncthreads` removed. This isolates what the barrier pair buys.

**Table 2b. F2F no-barrier, elements / busy cycles.**

| threads | busy | el/cyc | S4 busy | S4 el/cyc |
| --- | ---: | ---: | ---: | ---: |
| 128 | 78 | 52.51 | 39 | 105.03 |
| 256 | 213 | 38.46 | 78 | 105.03 |
| **512** | **960** | **17.07** | **432** | **37.93** |
| 1024 | 1198 | 27.35 | 1103 | 29.71 |

Removing the barriers made every cell worse. The busy window more than doubles at 128 and 512. The reason is warp stagger: without the barrier each warp enters the convert band right after its own preload, so the 16 warps spread the band out instead of stacking it. The barrier compresses the arrivals into one issue window — the playbook figure's four warps per tick. Keep Schedule 4; the `SIMT_BAR_THREAD_BLOCK` issues are the price of that alignment, and the conversions stay inside one tight window.

**Figure 4b. F2F no-barrier, Instr IPC, thread 512.**

![F2F no-barrier](plots/f2f-nobar-instr.png)

## 4. SIMT_FMNMX

### 4.1 Schedule 1 — independent abs

Body: `simt-uarch/cce/fmnmx.asc`. Preload, then `fmaxf(v, -v)` on each element, then a store of the results is not used: the sink is a checksum after a barrier. 32 elements per thread.

```text
warp issue: lane0→abs(e0) … lane31→abs(e31)     ← 32 elements
index: tid + i * threads
```

**Table 3. FMNMX Schedule 1, elements / busy cycles.**

| threads | busy | el/cyc | run |
| --- | ---: | ---: | --- |
| 128 | 381 | 10.75 | `simt-uarch/runs/fmnmx-s1-t128/logs/` |
| 256 | 674 | 12.15 | `simt-uarch/runs/fmnmx-s1-t256/logs/` |
| **512** | **1375** | **11.92** | `simt-uarch/runs/fmnmx-s1-t512/logs/` |
| 1024 | 2627 | 12.47 | `simt-uarch/runs/fmnmx-s1-t1024/logs/` |

The rate stays near 12 el/cyc. Thread 512 is a little under 256.

**Figure 5. FMNMX Schedule 1, Instr IPC, thread 512.**

![FMNMX Schedule 1](plots/fmnmx-s1-instr.png)

**Figure 6. FMNMX Schedule 1, Warp IPC, thread 512.**

![FMNMX Schedule 1 warps](plots/fmnmx-s1-warp.png)

### 4.2 Schedule 2 — preload drained before the band

Body: `simt-uarch/cce/fmnmx-v2.asc`. Schedule 1's band is polluted: the trace shows `SIMT_LDS` and `SIMT_IADD_I` issues interleaved into the first half of the abs band, and one 168-cycle all-warp gap near the checksum. Schedule 2 changes three things. The sink moves to a separate UB region so nothing keeps `src` values alive across the store. Thread 0 publishes one preload value through UB around a barrier, which makes the barrier load-bearing and stops bisheng from hoisting band issues above it. The checksum is an integer XOR, so no convert pollutes the tail.

**Table 3b. FMNMX Schedule 2, elements / busy cycles.**

| threads | busy | el/cyc | run |
| --- | ---: | ---: | --- |
| **512** | **860** | **19.05** | `simt-uarch/runs/fmnmx-v2-t512/logs/` |

Busy fell from 1375 to 860. The band now starts at tick 790, after every preload issue finished, and there are no all-warp gaps. The rate moves from 11.92 to 19.05 el/cyc (16384/860).

**Figure 6b. FMNMX Schedule 2, Instr IPC, thread 512.**

![FMNMX Schedule 2](plots/fmnmx-v2-instr.png)

## 5. SIMT_FDIV_I

### 5.1 Schedule 1 — reciprocal of a register

Body: `simt-uarch/cce/fdiv.asc`. Preload, then `1 / v` on each element, then a checksum. 32 elements per thread.

```text
warp issue: lane0→1/e0 … lane31→1/e31     ← 32 elements
index: tid + i * threads
```

**Table 4. FDIV Schedule 1, elements / busy cycles.**

| threads | busy | el/cyc | run |
| --- | ---: | ---: | --- |
| 128 | 265 | 15.46 | `simt-uarch/runs/fdiv-s1-t128/logs/` |
| 256 | 500 | 16.38 | `simt-uarch/runs/fdiv-s1-t256/logs/` |
| **512** | **943** | **17.37** | `simt-uarch/runs/fdiv-s1-t512/logs/` |
| 1024 | 1804 | 18.16 | `simt-uarch/runs/fdiv-s1-t1024/logs/` |

The rate rises with the thread count.

**Figure 7. FDIV Schedule 1, Instr IPC, thread 512.**

![FDIV Schedule 1](plots/fdiv-s1-instr.png)

**Figure 8. FDIV Schedule 1, Warp IPC, thread 512.**

![FDIV Schedule 1 warps](plots/fdiv-s1-warp.png)

### 5.2 Schedule 2 — preload drained before the band

Body: `simt-uarch/cce/fdiv-v2.asc`. Same three changes as FMNMX Schedule 2: separate sink region, barrier made load-bearing, integer XOR checksum.

**Table 4b. FDIV Schedule 2, elements / busy cycles.**

| threads | busy | el/cyc | run |
| --- | ---: | ---: | --- |
| **512** | **593** | **27.63** | `simt-uarch/runs/fdiv-v2-t512/logs/` |

Busy fell from 943 to 593. Schedule 1's trace had `SIMT_LDS` and `SIMT_IADD_I` interleaved through the first half of the reciprocal band. Schedule 2's band starts at tick 761 with the preload finished and no all-warp gaps. The rate moves from 17.37 to 27.63 el/cyc.

**Figure 8b. FDIV Schedule 2, Instr IPC, thread 512.**

![FDIV Schedule 2](plots/fdiv-v2-instr.png)

## 6. SIMT_FMUL

### 6.1 Schedule 1 — multiply by one register scale

Body: `simt-uarch/cce/fmul.asc`. A square of the same register compiled to `SIMT_FFMA`, so the published band is `v * s` with `s` held in one register, then a store of the products. 32 elements per thread.

```text
warp issue: lane0→e0*s … lane31→e31*s     ← 32 products
index: tid + i * threads
```

**Table 5. FMUL Schedule 1, elements / busy cycles.**

| threads | busy | el/cyc | run |
| --- | ---: | ---: | --- |
| 128 | 164 | 24.98 | `simt-uarch/runs/fmul-s1-t128/logs/` |
| 256 | 346 | 23.68 | `simt-uarch/runs/fmul-s1-t256/logs/` |
| **512** | **755** | **21.70** | `simt-uarch/runs/fmul-s1-t512/logs/` |
| 1024 | 3956 | 8.28 | `simt-uarch/runs/fmul-s1-t1024/logs/` |

The rate falls as threads grow. At 1024 the busy union is broken into many short pieces inside a much longer span.

**Figure 9. FMUL Schedule 1, Instr IPC, thread 512.**

![FMUL Schedule 1](plots/fmul-s1-instr.png)

**Figure 10. FMUL Schedule 1, Warp IPC, thread 512.**

![FMUL Schedule 1 warps](plots/fmul-s1-warp.png)

### 6.2 Schedule 2 — preload drained before the band

Body: `simt-uarch/cce/fmul-v2.asc`. Same three changes as FMNMX Schedule 2.

**Table 5b. FMUL Schedule 2, elements / busy cycles.**

| threads | busy | el/cyc | run |
| --- | ---: | ---: | --- |
| **512** | **396** | **41.37** | `simt-uarch/runs/fmul-v2-t512/logs/` |

Busy fell from 755 to 396. Schedule 1's trace showed the multiply band starting at tick 114 while loads were still issuing through tick 920 — the band was spread under the preload. Schedule 2's band starts at tick 732, clean, no gaps. The rate moves from 21.70 to 41.37 el/cyc, close to the FMUL 1-per-2-cycles issue limit (32 elements per issue, 11-cycle active latency).

**Figure 10b. FMUL Schedule 2, Instr IPC, thread 512.**

![FMUL Schedule 2](plots/fmul-v2-instr.png)

## 7. SIMT_STS

### 7.1 Schedule 1 — coalesced fp32 store

Body: `cce/examples/sts/schedule-1.asc`. 32 floats per thread. One warp issue stores 128 bytes. The kernel's own store is float16; this cell is the fp32 coalesced store.

```text
warp issue: lane0→out[tid] … lane31→out[tid+31]     ← 32 × 4 B = 128 B
index: tid + i * threads
```

**Table 6. STS Schedule 1, bytes / busy cycles.**

| threads | busy | B/cyc | run |
| --- | ---: | ---: | --- |
| 128 | 214 | 76.56 | `simt-uarch/runs/sts-s1-t128/logs/` |
| 256 | 357 | 91.79 | `simt-uarch/runs/sts-s1-t256/logs/` |
| **512** | **684** | **95.81** | `simt-uarch/runs/sts-s1-t512/logs/` |
| 1024 | 1318 | 99.45 | `simt-uarch/runs/sts-s1-t1024/logs/` |

The rate rises with the thread count.

**Figure 11. STS Schedule 1, Instr IPC, thread 512.**

![STS Schedule 1](plots/sts-s1-instr.png)

**Figure 12. STS Schedule 1, Warp IPC, thread 512.**

![STS Schedule 1 warps](plots/sts-s1-warp.png)

## 8. Conclusion

Theoretical rates at the chart thread, 512:

- `SIMT_LDS` size-scaled (WPT=96): **96.99 B/cyc**. The fixed-`N` Schedule 2 cell is 60.01; the 256-thread fixed cell is 80.71.
- `SIMT_F2F` Schedule 4: **37.93 el/cyc**. The barrier probe shows the barriers are load-bearing — removing them drops 512 to 17.07.
- `SIMT_FMNMX` Schedule 2: **19.05 el/cyc** (Schedule 1 was 11.92).
- `SIMT_FDIV_I` Schedule 2: **27.63 el/cyc** (Schedule 1 was 17.37).
- `SIMT_FMUL` Schedule 2: **41.37 el/cyc** (Schedule 1 was 21.70).
- `SIMT_STS` Schedule 1: **95.81 B/cyc**.

The Schedule 2 fix for the three arithmetic ops is the same idea: drain the preload, then issue the band alone. Schedule 1's bands sat under load and address traffic, which stretched the busy union; the published numbers were the polluted window, not the op.

These are the theoretical rates the SIMT theoretical note uses.

## Appendix

Compile: `bisheng -O2 --npu-arch=dav-3510`, headers from the Ascend TileLang checkout `src/`. Record: `npusim record -s Ascend950 -n 0`. Busy cycles: `tools/op-busy-cycles.py` on `logs/instr.bin` passed as both halves. Charts: `tools/instr-ipc-plot.py --pipes RVEC` at thread 512. The launcher is `simt-uarch/run_cce.sh`.

Body sources. The flat `.asc` files under `simt-uarch/cce/` are this study's variants (`lds-size`, `f2f-nobar`, the `-v2` schedule-2 spellings of `fmnmx`/`fdiv`/`fmul`). The cited playbook bodies live in `simt-uarch/cce/examples/` (copied from `skills-library/cce/examples/`): `lds/schedule-2.asc`, `f2f/schedule-4.asc`, `sts/schedule-1.asc`, plus the schedule-1 spellings (`fmnmx`, `fdiv`, `fmul`, `f2f`, `lds`) and `ffma`/`simd` cells this note does not use. A `cce/examples` copy is required to recompile those three cited cells; everything else in this note recompiles from the flat files.
