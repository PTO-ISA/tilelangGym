# SV8 theoretical SIMT

- Shape: `R=64`, `C=128`, `G=16`. Tile = 8192 elements. One VF.
- Live baseline best thread: **512**. Working body (**Warp reduce**, software-pipelined arm `warp_reduce3`) best thread: **1024**.
- Expected rates: single-opcode cells at 512 threads (`simt-uarch/simt-uarch.md`).
- Per-schedule table: `Count` = warp issues. `Rate` = issued amount ÷ opcode busy. Issued amount = count × issue width (mixed spellings: sum of each width). `Expected` = single-op rate.
- Issue width is the full warp issue, including predicated issues: half 64 B, float 128 B, half2 128 B, float4 512 B, scalar arith 32 el, half2 convert 64 el.
- Conclusion `el/cyc` is the only payload figure: `8192 / VF`.
- Section order: ownership → rate table → charts (when `instr.bin` exists).
- Charts: `--pipes RVEC`; omit setup noise `S2R,MOVI,LOP3,ISETP_I,SHFI,MOV,LEA,IADD_X,IADD,END,IMAD_I,PLOP3`.

## 1. Kernel flow

- GM→UB copy of `X`.
- VF: absmax per group of 16 → `inv = 1/max(absmax, 1e-6)` → `Out = fp16(fp32(x) * inv)`.
- UB→GM copy of `Out`.

**Table 1. Base work (unique payload).**

| Instruction | Dtype | Per warp issue | Work |
| --- | --- | --- | ---: |
| `SIMT_LDS` | fp16 | 64 B | 32768 B (two reads of `X`) |
| `SIMT_F2F` | fp16↔fp32 | 32 el | 24576 |
| `SIMT_FMNMX` | fp32 | 32 el | 7680 |
| `SIMT_FMNMX_I` | fp32 | 32 el | 1024 |
| `SIMT_FDIV_I` | fp32 | 32 el | 512 |
| `SIMT_FMUL` | fp32 | 32 el | 8192 |
| `SIMT_STS` | fp16 | 64 B | 16384 B |

## 2. Theoretical estimation

- `term = work / Expected`. Theoretical value = sum of terms.
- LDS Expected = size-scaled pack (WPT=96). STS Expected = coalesced fp32. F2F = Schedule 4. Arith = Schedule 2.

**Table 2. Theoretical value.**

| Instruction | Work | Expected | Term |
| --- | ---: | ---: | ---: |
| `SIMT_LDS` | 32768 B | 96.99 B/cyc | 338 |
| `SIMT_F2F` | 24576 | 37.93 el/cyc | 648 |
| `SIMT_FMNMX` | 7680 | 19.07 el/cyc | 403 |
| `SIMT_FMNMX_I` | 1024 | 19.07 el/cyc | 54 |
| `SIMT_FDIV_I` | 512 | 27.63 el/cyc | 19 |
| `SIMT_FMUL` | 8192 | 41.37 el/cyc | 198 |
| `SIMT_STS` | 16384 B | 95.81 B/cyc | 171 |
| **Sum** | | | **1830** |

- Base VF 15417 → `8192/15417 = 0.531` el/cyc → `15417/1830 = 8.43×` the theoretical value.

## 3. Case implementation

Ladder: Base → Serial → Coalesced → Vec reduce → Pack X → **Warp reduce**. Discarded tries in §5.

### Base

- Arm `live`, thread 512. VF 15417.
- One thread per `(row, group)`: `T.Parallel(R, CG)` → 512 groups, group-contiguous ownership.
- Trace: `runs/simt-live-r64c128g16-t512/logs/`.

```text
Thread (i,g) owns X[i, g*16 : (g+1)*16]

1. serial load 16 → absmax → inv in sf_inv[i,g]
2. serial reload 16 → mul by sf_inv → store
```

**Table 3. Base rates.** Scalar half loads and stores (64 B), scalar arith (32 el).

| Instruction | Count | Rate | Expected |
| --- | ---: | ---: | ---: |
| `SIMT_LDS` | 512 | 2.20 B/cyc | 96.99 B/cyc |
| `SIMT_F2F` | 768 | 6.40 el/cyc | 37.93 el/cyc |
| `SIMT_FMNMX` | 240 | 10.85 el/cyc | 19.07 el/cyc |
| `SIMT_FMNMX_I` | 32 | 4.25 el/cyc | 19.07 el/cyc |
| `SIMT_FDIV_I` | 16 | 1.83 el/cyc | 27.63 el/cyc |
| `SIMT_FMUL` | 256 | 3.55 el/cyc | 41.37 el/cyc |
| `SIMT_STS` | 256 | 1.22 B/cyc | 95.81 B/cyc |

- Weak spots: STS, LDS. FDIV is 16 issues under a long LDS/STS window.

**Figure 1. Base, Instr IPC, thread 512.**

![SIMT Base](../plots/simt-base-instr.png)

**Figure 2. Base, Warp IPC, thread 512.**

![SIMT Base warps](../plots/simt-base-warp.png)

### Serial

- Same ownership as Base. Values stay in registers → one `X` load, no second walk.
- Thread 512. VF 12793. Trace: `runs/simt-serial-r64c128g16-t512/logs/` (no `instr.bin`).

```text
Thread (i,g) owns X[i, g*16 : (g+1)*16]

1. load v0..v15
2. absmax → inv
3. store fp16(v*inv)
```

**Table 4. Serial rates.** Same widths as Base. F2F is 752 × 32 el.

| Instruction | Count | Rate | Expected |
| --- | ---: | ---: | ---: |
| `SIMT_LDS` | 256 | 2.52 B/cyc | 96.99 B/cyc |
| `SIMT_F2F` | 752 | 9.62 el/cyc | 37.93 el/cyc |
| `SIMT_FMNMX` | 240 | 11.41 el/cyc | 19.07 el/cyc |
| `SIMT_FMNMX_I` | 32 | 4.08 el/cyc | 19.07 el/cyc |
| `SIMT_FDIV_I` | 16 | 1.92 el/cyc | 27.63 el/cyc |
| `SIMT_FMUL` | 256 | 5.39 el/cyc | 41.37 el/cyc |
| `SIMT_STS` | 256 | 1.34 B/cyc | 95.81 B/cyc |

- STS still owns most of the window.

### Coalesced

- Flat `p = tid + k*512`. Fill/mul/store coalesced. Reduce: leaders only (`tid % 16 == 0`) walk 16 abs.
- Thread 512. VF 9058 (`instr.bin`; text 8675). Trace: `runs/simt-coalesced-r64c128g16-t512/logs/`.

```text
Fill / mul / store — every thread:
  p_k = tid + k*512, k=0..15
  k=0 strip: tid0→p0 … tid31→p31   ← coalesced

Reduce — leaders (tid % 16 == 0):
  for each owned p_k: max abs_ub[p_k : p_k+16] → scale_ub[p_k//16]
  other lanes predicated off

1. load X → vals, store abs     BARRIER
2. leaders: walk G abs → scale  BARRIER
3. inv from scale_ub; store Out
   (lowered mul rematerializes X)
```

**Table 5. Coalesced rates.** LDS = 768 half × 64 B + 4096 float × 128 B (leader abs walk). STS = 256 half × 64 B + 512 float × 128 B.

| Instruction | Count | Rate | Expected |
| --- | ---: | ---: | ---: |
| `SIMT_LDS` | 4864 | 72.17 B/cyc | 96.99 B/cyc |
| `SIMT_F2F` | 768 | 11.96 el/cyc | 37.93 el/cyc |
| `SIMT_FMNMX` | 3840 | 29.41 el/cyc | 19.07 el/cyc |
| `SIMT_FMNMX_I` | 512 | 9.20 el/cyc | 19.07 el/cyc |
| `SIMT_FDIV_I` | 256 | 6.70 el/cyc | 27.63 el/cyc |
| `SIMT_FMUL` | 256 | 10.14 el/cyc | 41.37 el/cyc |
| `SIMT_STS` | 768 | 18.26 B/cyc | 95.81 B/cyc |

**Figure 3. Coalesced, Instr IPC, thread 512.**

![SIMT Coalesced](../plots/simt-coalesced-instr.png)

**Figure 4. Coalesced, Warp IPC, thread 512.**

![SIMT Coalesced warps](../plots/simt-coalesced-warp.png)

### Vec reduce

- Fill stays coalesced. Reduce remaps: thread `tid` owns group `tid`, loads `float32x4` → `*(__ubuf__ float4*)`.
- Thread 512. VF 6986. Trace: `runs/simt-vec_reduce-r64c128g16-t512/logs/`.

```text
Fill: p_k = tid + k*512 → abs_ub[p_k]

Reduce: thread tid owns group tid
  abs_ub[tid*16 : tid*16+16] as float4×4
  lane stride 64 B between tids   ← later LDS wall

Mul: back to p_k; inv from scale_ub[p_k//16]
```

**Table 6. Vec reduce rates.** LDS = 608 half × 64 B + 64 float4 × 512 B + 256 float × 128 B. STS = 256 half × 64 B + 272 float × 128 B.

| Instruction | Count | Rate | Expected |
| --- | ---: | ---: | ---: |
| `SIMT_LDS` | 928 | 16.31 B/cyc | 96.99 B/cyc |
| `SIMT_F2F` | 768 | 12.35 el/cyc | 37.93 el/cyc |
| `SIMT_FMNMX` | 240 | 13.71 el/cyc | 19.07 el/cyc |
| `SIMT_FMNMX_I` | 272 | 7.81 el/cyc | 19.07 el/cyc |
| `SIMT_FDIV_I` | 256 | 7.07 el/cyc | 27.63 el/cyc |
| `SIMT_FMUL` | 256 | 7.67 el/cyc | 41.37 el/cyc |
| `SIMT_STS` | 528 | 15.13 B/cyc | 95.81 B/cyc |

- No IPC charts kept for this rung (superseded by Pack X).

### Pack X

- Same maps as Vec reduce. Fill loads `float16x2` (`uint1` + `__half22float2`). Vals kept through mul.
- Thread 512. VF 6929. Trace: `runs/simt-pack_x-r64c128g16-t512/logs/`.

```text
Fill: word w_i = tid + i*512, i=0..7
  half2 at (2*w_i, 2*w_i+1) → 128 B/warp
  abs_ub[2*w_i], abs_ub[2*w_i+1]

Reduce: unchanged float4×4 group-strided abs reload

Mul: inv from scale_ub; store from vals
```

**Table 7. Pack X rates.** LDS = 128 half2 × 128 B + 64 float4 × 512 B + 224 float × 128 B. F2F = 128 half2-converts × 64 el + 256 scalar casts × 32 el. STS = 256 half × 64 B + 272 float × 128 B.

| Instruction | Count | Rate | Expected |
| --- | ---: | ---: | ---: |
| `SIMT_LDS` | 416 | 12.39 B/cyc | 96.99 B/cyc |
| `SIMT_F2F` | 384 | 16.27 el/cyc | 37.93 el/cyc |
| `SIMT_FMNMX` | 240 | 14.60 el/cyc | 19.07 el/cyc |
| `SIMT_FMNMX_I` | 144 | 10.47 el/cyc | 19.07 el/cyc |
| `SIMT_FDIV_I` | 128 | 6.85 el/cyc | 27.63 el/cyc |
| `SIMT_FMUL` | 256 | 21.33 el/cyc | 41.37 el/cyc |
| `SIMT_STS` | 528 | 14.74 B/cyc | 95.81 B/cyc |

- LDS still ~91% of VF. Slow part is the float4 abs reload (act 363–891), not packed `X`.

**Figure 5. Pack X, Instr IPC, thread 512.**

![SIMT Pack X](../plots/simt-pack_x-instr.png)

**Figure 6. Pack X, Warp IPC, thread 512.**

![SIMT Pack X warps](../plots/simt-pack_x-warp.png)

### Warp reduce

- `G=16`, warp 32. Lanes 0..15 own one element of the group (coalesced half). Lanes 16..31 feed 0.
- `T.warp_reduce_max` → `asc_reduce_max` / `SIMT_REDUX`. No `abs_ub` / `scale_ub` / barriers.
- Groups round-robin across warps. Best thread **1024** (32 warps × 16 groups).
- Kept spelling is the **software-pipelined** arm `warp_reduce3` (WR3): group 0 is preloaded, then each iteration issues group k+1's UB load before group k's REDUX/FDIV/FMUL/STS, hiding the ~40-tick UB load latency under compute. VF **2577** (non-pipelined spelling: 2810).
- Trace: `runs/simt-warp_reduce3-r64c128g16-t1024/logs/`.

```text
WARP=32. n_groups=512. n_warps=T/32. groups_per_warp=512/n_warps.

v = fp32(X[p0])                   # preload group 0 (lane < 16)
for k in 0 .. groups_per_warp-1:
  g = warp_id + k * n_warps
  if k+1 < groups_per_warp and lane < 16:
    v_nxt = fp32(X[p_next])       # load k+1 issued before group k's tail
  m = warp_reduce_max(abs(v))     # idle lanes contribute 0
  if lane < 16:
    Out[p] = fp16(v / max(m, 1e-6))
  v = v_nxt
```

- Thread sweep (text / `instr.bin`): 128 → 11341; 256 → 6288; 512 → 3850 / 3819 (non-pipelined); **1024 (WR3) → 2577 / 2577** (non-pipelined at 1024: 2857 / 2810).
- The pipelining also removes the one all-warp silence the non-pipelined body showed: chart ticks **2248–2299** (51 ticks), where every warp stopped after `FMNMX_I` at `0xd968` and resumed at the next PC `0xd978` (`IADD_I` → `FDIV_I@0xd988` → `FMUL@0xd998`) — a sequential fetch refill of the one cold chunk of the fully unrolled body (240 RVEC PCs), mid-loop, no branch or barrier at either edge. Coalesced / Pack X holes were ~200–250 ticks. Contrast: the same math at thread 512 (465 PCs, longer loop) shows no ≥40-tick hole — layout matters as much as size, as in SV3's S2-vs-S3 (`../I-cache_miss.md` under `work/ST-Analysis/SV3/simt-uarch/`). A 2-piece row split of the non-pipelined body (`warp_reduce2`) also removes the refill but costs a second VF launch: 2 × 1420 = 2840 > 2810 — discarded.
- WR3 full-window scan: the 2554-tick body has **zero all-warp holes**; the only silent stretch is the 17-tick VF-entry dispatch at tick 0. The gaps visible in the RVECEX IPC figure are single-warp idles: the known REDUX/FDIV dependency latencies (14–42 ticks) plus one 446-tick stretch at 1774 where warp 0's last two groups wait out aggregate UB contention (LDS + STS busy unions run ~86% of VF; the queue drains and warp 0 retires its remainder by 2471, first of the warps to finish).

**Table 8. Warp reduce WR3 rates (thread 1024).** Half LDS/STS are 64 B/issue (full warp, 16 lanes predicated). Arith and `REDUX` are 32 el/issue.

| Instruction | Count | Rate | Expected |
| --- | ---: | ---: | ---: |
| `SIMT_LDS` | 512 | 15.19 B/cyc | 96.99 B/cyc |
| `SIMT_F2F` | 1024 | 14.65 el/cyc | 37.93 el/cyc |
| `SIMT_FMNMX_I` | 512 | 8.95 el/cyc | 19.07 el/cyc |
| `SIMT_FDIV_I` | 512 | 7.33 el/cyc | 27.63 el/cyc |
| `SIMT_FMUL` | 512 | 8.27 el/cyc | 41.37 el/cyc |
| `SIMT_STS` | 512 | 14.71 B/cyc | 95.81 B/cyc |
| `SIMT_REDUX` | 512 | 7.43 el/cyc | — |

- Float4 abs reload gone. Half-warp idle lanes are still inside the 32-wide issue.
- WR3's F2F count is 1024 (not 1536): the pipelined preload converts each value once and reuses it for abs, product, and store.
- More threads help by shortening each warp's group loop and overlapping more warps on LDS/REDUX latency; WR3's pipelining shortens what remains inside one warp.

**Figure 7. Warp reduce WR3, RVECEX IPC, thread 1024.**

![SIMT Warp reduce WR3](../plots/simt-warp_reduce3-t1024-instr.png)

**Figure 8. Warp reduce WR3, Warp IPC, thread 1024.**

![SIMT Warp reduce WR3 warps](../plots/simt-warp_reduce3-t1024-warp.png)

### Conclusion

- `el/cyc = 8192 / VF`. `vs theoretical = VF / 1830`.

**Table 9. Schedules vs theoretical value.**

| Schedule | VF | el/cyc | vs theoretical |
| --- | ---: | ---: | ---: |
| Theoretical value | 1830 | 4.48 | 1 |
| Base | 15417 | 0.531 | 8.43 |
| Serial | 12793 | 0.640 | 6.99 |
| Coalesced | 9058 | 0.904 | 4.95 |
| Vec reduce | 6986 | 1.17 | 3.82 |
| Pack X | 6929 | 1.18 | 3.79 |
| Warp reduce @512 | 3819 | 2.14 | 2.09 |
| Warp reduce @1024 (non-pipelined) | 2810 | 2.92 | 1.54 |
| **Warp reduce WR3 @1024 (kept)** | **2577** | **3.18** | **1.41** |

- Working body: **Warp reduce WR3** @1024.

### Keep in mind

`C` stays a multiple of `G`. The warp is 32 lanes. One `fp16x2` per lane covers **64** elements, so that is the width where the whole warp is live and the group is one issue.

```text
G = 64, one warp, one group:
  lane L loads half2 at columns 2*L, 2*L+1     ← 32 × fp16x2 = 64
  a = max(|v0|, |v1|)
  m = warp_reduce_max(a)
  both lanes store with 1/max(m, 1e-6)

G > 64 (still a multiple of 64):
  each lane owns G/32 elements, as (G/64) half2s
  lane maxes those values first
  then the same warp_reduce_max across the 32 lanes
```

- The in-thread max is the right step once a lane holds more than one pair. The warp reduce still sees one value per lane.
- A probe of this map (`G=64`, thread 1024, `C=128`) passed. It is not a rung in the tables above.

## 4. Limitations

- Single-op F2F at 512 is 37.93 el/cyc; same body peaks at 256 (105). Stock thread follows the full kernel, not the convert microbench.
- Expected LDS is packed 128 B/issue. Base issues scalar 64 B — spelling gap, not a second measurement of the same width.
- Expected STS is coalesced fp32 128 B/issue. Base stores fp16 64 B/issue.
- Short FDIV bands under a long LDS union: Rate / Expected understates a drained reciprocal band.
- `SIMT_REDUX` has no single-op Expected cell in this study.

## 5. Exploration notes

Path: Base 15417 → Serial 12793 → Coalesced 9058 → Vec reduce 6986 → Pack X 6929 → Warp reduce 2810 @1024 → **WR3 (pipelined) 2577 @1024**.

- **Serial — keep.** Drop second `X` load. STS still dominates.
- **Coalesced — keep (rung).** Coalesced fill/store. Leader abs walk (predicated) blows LDS issue count.
- **Tree — discard.** VF 9730. Neighbor fold added STS of the running max.
- **I-cache split — discard.** 8× piece windows beat coalesced on paper only; whole body longer. Extra BARs on 2-VF split.
- **Vec reduce — keep (rung).** Float4 remap cuts leader walk; leaves group-strided LDS wall.
- **Pack X — keep (rung).** Packed `X` fill; float4 abs reload still act 363–891.
- **pack_x2 / pack_inv / pack_own / pack_abs — discard.** Flat or worse (pack_own 16912 on group-strided X).
- **Warp reduce — keep (rung).** Half-warp + `warp_reduce_max`. LDS act 28–39. Best at 1024. One 51-tick I-cache refill in the fully unrolled body (ticks 2248–2299).
- **warp_reduce2 (2-piece row split) — discard.** Removes the refill (both pieces hole-free) but the second VF launch tax wins: pieces 1600 + 1420, whole body 2840 > 2810 unsplit.
- **warp_reduce3 / WR3 (software-pipelined) — keep (working body).** Next group's load issued before the current group's REDUX/FDIV/FMUL/STS; LDS→next-issue gap median 39 → 11 ticks; VF 2810 → 2577 (−8.3%); F2F count 1536 → 1024.
- **Group-count rebalance — discard on paper.** Moving a group costs the receiver its ~121-t cadence but saves the sender only its drain share; the earliest finisher's marginal group lands past the last finisher's new end. Net VF longer.
- **REDUX-ahead modulo schedule — discard.** Hoisting the next group's `warp_reduce_max` ahead of the current FDIV/FMUL/STS regressed: VF 2899 (vs 2577). `T.warp_reduce_max` is a warp-collective; the reorder adds live values without creating overlap.
