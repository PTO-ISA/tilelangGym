# CF4 SIMD single-op lines

- One vector pipe. VL 64. fp32. No thread sweep. Instr IPC only.
- Term: `ceil(issues / pops per cycle) + latency − 1`.
- `RV_VMUL` is the registry row. The other opcodes are the CF1 fp32 VL-64 cells (same dtype, same vector length). Not re-run.

## Case config

| op | B or el / issue | pops/cyc | latency | source |
| --- | ---: | ---: | ---: | --- |
| `RV_VLD` | 256 B | 2 | 9 | CF1 offset form; registry capacity is `RV_VLDI` at 512 B/cyc |
| `RV_VST` | 256 B | 2 | 9 | CF1; registry `RV_VSTI` is 1 pop, 256 B/cyc |
| `RV_VMUL` | 64 el | 2 | 8 | registry, 128 el/cyc |
| `RV_VCMP_LT` | 64 el | 1 | 7 | CF1, spacing 2 |
| `RV_VCMP_GT` | 64 el | 1 | 7 | same compare pipe as LT; no separate row |
| `RV_VSEL` | 64 el | 1 | 7 | CF1 |
| `RV_VDUPS` | broadcast | — | 7 | CF1 in-kernel only; no capacity row |

## RV_VMUL

- Cited. `cce/examples/simd/pure-burst.asc` (`-DOP=3`).
- Pops 2/cyc, latency 8. Capacity **128 el/cyc** (fp32).
- One issue: 64 products.

## RV_VLD

- Cited from CF1, not the `RV_VLDI` immediate row.
- Pop 2, latency 9. Capacity shape **512 B/cyc**.
- Term for N issues: `ceil(N/2) + 8`.

## RV_VST

- Cited from CF1. Pop 2, latency 9.
- Registry `RV_VSTI` capacity is 256 B/cyc at 1 pop. CF1's offset form paired at about 2/cyc.
- This note uses pop 2, latency 9, and does not treat 256 B/cyc as the issue-rate cap of the offset form.

## RV_VCMP_LT and RV_VCMP_GT

- Cited from CF1 `RV_VCMP_LT`: 1 pop/cyc, active 7.
- Term for N issues: `N + 6`.
- `RV_VCMP_GT` uses that same term. No GT row exists.

## RV_VSEL

- Cited from CF1: 1 pop/cyc, active 7.
- Term for N issues: `N + 6`.
- Capacity at 1 pop and 64 el/issue: 64 el/cyc.

## RV_VDUPS

- No pure band in CF1. Active 7, flat.
- Two issues in this kernel (one `lo`, one `hi`). Not given a capacity line.

## Conclusion

| op | pops/cyc | latency | capacity |
| --- | ---: | ---: | --- |
| `RV_VLD` | 2 | 9 | 512 B/cyc |
| `RV_VST` | 2 | 9 | offset form, not the 1-pop VSTI row |
| `RV_VMUL` | 2 | 8 | 128 el/cyc |
| `RV_VCMP_LT` / `RV_VCMP_GT` | 1 | 7 | 64 el/cyc |
| `RV_VSEL` | 1 | 7 | 64 el/cyc |
| `RV_VDUPS` | — | 7 | not held |
