# SIMD single-op Schedules

Hand-written CCE bodies for measuring one SIMD vector opcode. The registry is `cce/techniques/simd-op-bursts.md`; the SIMT counterpart is `cce/examples/{lds,f2f,ffma,sts,...}/` with the playbook `cce/techniques/op-bursts.md`. A SIMT row and a SIMD row are different rows for the same mathematical operation (`LDS` and `RV_VLDI` are never compared). Ladder: `cce/techniques/single-opcode-burst.md`. Compile/launch: `cce/run/ascend.md`.

## Purity

- The measured band holds only the target opcode, on distinct inputs so the compiler cannot fold the burst.
- A preload (GM → UB, outside the VF) and a store sink (after the band) are the forced helpers.
- No spills. No second opcode inside the band (`VADD` needs a second operand vector — load it in the preload, not in the band).

## Params

- `-DOP=0..5` — `RV_VLDI`, `RV_VSTI`, `RV_VADD`, `RV_VMUL`, `RV_VCVT_F2F`, `RV_VMULA`
- `-DDTYPE=0|1` — fp32 (VL 64) | fp16 (VL 128). `OP=4` requires fp16.
- `-DNVEC=N` — vector issues in the measured band

## Files

| File | Role | What |
| --- | --- | --- |
| `pure-burst.asc` | **write** | one source, one opcode per build; distinct-input bursts, preload + sink |

A SIMD register is 256 B: fp32 VL 64, fp16 VL 128. No thread sweep — the launch is one vector program.

## Measured lines (seed)

Dedicated-microbench ceilings on `dav-3510` (see `simd-op-bursts.md` for the full registry and environment). The capacity line is the long-burst ceiling; the B/cyc of a short burst sits under it because of the fixed latency tail.

| Op | Opcode | Pops/cycle | Latency | Capacity |
| --- | --- | ---: | ---: | --- |
| VLD | `RV_VLDI` | 2 | 9 | **512 B/cyc** |
| VSTI | `RV_VSTI` | 1 | 9 | **256 B/cyc** |
| VCVT | `RV_VCVT_F2F` | 2 | 7 | **128 el/cyc** |
| VADD | `RV_VADD` | 2 | 7 | 128 el/cyc fp32 / 256 fp16 |
| VMUL | `RV_VMUL` | 2 | 8 | 128 el/cyc fp32 / 256 fp16 |
| VMULA | `RV_VMULA` | 1 (pairs) | 9 | 64 el/cyc fp32 / 128 fp16 |

The cycle term of a burst: `ceil(issues / popped per cycle) + latency − 1`. `VMULA` issues as a pair then skips a cycle, so 8 issues finish in `6 + 9 = 15` cycles.

Charts: Instr IPC only (`--kind simd`). No warp figure — SIMD has no warps. One figure per opcode per dtype at the burst that was run.
