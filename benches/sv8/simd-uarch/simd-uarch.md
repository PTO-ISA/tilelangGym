# SV8 SIMD single-opcode rates

One vector pipe, lanes 64, `N=4096` float32 values. That is 64 issues, and one issue covers 64 elements, 256 bytes. There is no thread sweep. Instr IPC only. Warp IPC is not drawn.

Busy time is the union of `[issue, completion]` windows, both ticks included. Latency is that same inclusive length for one issue. An opcode that pops once per cycle has the term `issues + latency − 1`.

The bodies are `simd-uarch/pure.py`. Each figure uses pipes `RVEC` and an empty omit list.

## 1. Case config

**Table 1. SIMD single-opcode cells.**

| Op | What one issue does | Latency | How it pops |
| --- | --- | ---: | --- |
| `RV_VLD` | 64 float32 loads, 256 B | 10 | every cycle |
| `RV_VST` | 64 float32 stores, 256 B | 10 | every cycle |
| `RV_VABS_FP` | 64 absolute values | 6 | every cycle |
| `RV_VMUL` | 64 products | 9 | every cycle |
| `RV_VDIV` | 64 reciprocals | 18 | two issues every 4 cycles |
| `RV_VCMP_GT` | 64 compares | 7 | with `RV_VSEL`, not every cycle |
| `RV_VSEL` | 64 selects | 7 | with `RV_VCMP_GT` |
| `RV_VMAX` | 64 maxima inside a reduction | 7 | one issue every 8 cycles |

## 2. RV_VLD

A copy `y[i] = x[i]`. Starts are one cycle apart, 64 of them. Latency 10. The term is `64 + 10 − 1 = 73`, and the measured busy time is 73.

```text
issue: x[0:64], x[64:128], …     one RV_VLD per cycle
```

**Figure 1. RV_VLD, Instr IPC.**

![RV_VLD](plots/vld-instr.png)

Run: `simd-uarch/runs/vld/logs/`.

## 3. RV_VST

A store of the constant `1`. No load is issued. Starts are one cycle apart. Latency 10. The term is 73, and the measured busy time is 73.

```text
issue: y[0:64] = 1, y[64:128] = 1, …     one RV_VST per cycle
```

**Figure 2. RV_VST, Instr IPC.**

![RV_VST](plots/vst-instr.png)

Run: `simd-uarch/runs/vst/logs/`.

## 4. RV_VABS_FP

`y[i] = abs(x[i])`. The abs itself pops once per cycle. Latency 6. The term is `64 + 6 − 1 = 69`, and the measured busy time is 69.

```text
issue: abs of 64 floats, then the next 64, one per cycle
```

**Figure 3. RV_VABS_FP, Instr IPC.**

![RV_VABS_FP](plots/vabs-instr.png)

Run: `simd-uarch/runs/vabs/logs/`.

## 5. RV_VMUL

`y[i] = x[i] * x[i]`. Pops once per cycle. Latency 9. The term is `64 + 9 − 1 = 72`, and the measured busy time is 72.

```text
issue: 64 products, then the next 64, one per cycle
```

**Figure 4. RV_VMUL, Instr IPC.**

![RV_VMUL](plots/vmul-instr.png)

Run: `simd-uarch/runs/vmul/logs/`.

## 6. RV_VDIV

`y[i] = 1 / x[i]`. Successive issues are 1 cycle apart, then 3, then 1, then 3. Two issues land in each 4 cycles, so the pop rate is 0.5 per cycle. Latency 18. The term is `ceil(64 / 0.5) + 18 − 1 = 145`. The measured busy time is 143.

```text
issue ticks:  +1  +3  +1  +3  …
each issue:   64 reciprocals, latency 18
```

**Figure 5. RV_VDIV, Instr IPC.**

![RV_VDIV](plots/vdiv-instr.png)

Run: `simd-uarch/runs/vdiv/logs/`.

## 7. RV_VCMP_GT and RV_VSEL

`y[i] = max(x[i], 1e-6)` lowers to a compare and a select. It does not lower to `RV_VMAX`. Each opcode has 64 issues. Fifteen start ticks carry two issues of the same opcode, and the other ticks carry one. Latency of each is 7. The measured busy time of each is 71.

A max of two vectors lowers to the same pair. That launch is `runs/vmax/`.

```text
max(x, 1e-6)  →  RV_VCMP_GT  then  RV_VSEL
```

**Figure 6. The 1e-6 floor, Instr IPC.**

![floor](plots/vfloor-instr.png)

Run: `simd-uarch/runs/vfloor/logs/`.

## 8. RV_VMAX

`T.reduce_max` on a `(2, 4096)` buffer emits 64 `RV_VMAX` issues. Other scalar ops sit between them, so the starts are 8 cycles apart. Latency 7. At one issue every 8 cycles the pop rate is 0.125 per cycle. The term is `ceil(64 / 0.125) + 7 − 1 = 518`.

```text
two rows in, one max out
RV_VMAX, then 7 cycles of other ops, then the next RV_VMAX
```

**Figure 7. reduce-max, Instr IPC.**

![reduce max](plots/vred-instr.png)

Run: `simd-uarch/runs/vred/logs/`.

## 9. Conclusion

Pop rate and latency contributed to the SIMD theoretical note:

| Op | Popped per cycle | Latency | Term for 64 issues |
| --- | ---: | ---: | ---: |
| `RV_VLD` | 1 | 10 | 73 |
| `RV_VST` | 1 | 10 | 73 |
| `RV_VABS_FP` | 1 | 6 | 69 |
| `RV_VMUL` | 1 | 9 | 72 |
| `RV_VDIV` | 0.5 | 18 | 145 |
| `RV_VCMP_GT` | paired with select | 7 | busy 71 |
| `RV_VSEL` | paired with compare | 7 | busy 71 |
| `RV_VMAX` | 0.125 in the reduction | 7 | 518 |

## Appendix

Launch: `simd-uarch/run_pure.sh`, PTO checkout, `npusim record -s Ascend950 -n 0`. Charts: `tools/instr-ipc-plot.py --mode instr --kind simd --pipes RVEC`.
