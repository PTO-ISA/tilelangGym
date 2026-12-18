# CF3 SIMT uarch

One vector core, veccore0 (`core == 0`, `sub == 1`). Busy time is the union of
`[issue, completion]` windows, both ticks included. Chart thread is **512**,
the best thread from `Analysis.baseline.md`. Rate tables sweep
128 / 256 / 512 / 1024. A registry cell that matches is cited and not re-run.

**CF1 help (read-only).** Same CANN. CF1 cited LDS/STS/SEL from the registry.
CF3 does the same at t512. CF1 has no `IADD_I` or `ISETP` (it uses `FSETP`).
Those two were climbed here.

## 1. Case config

Focus shape E=2048, K=8, fp32 scores, int32 index. Chart thread **512**.

| Op | Dtype | Per warp issue | Active cycles | Source |
| --- | --- | --- | --- | --- |
| `SIMT_LDS` | fp32 b32 | 128 B (32 × 4 B) | 27–29 | cited, `op-bursts.md` |
| `SIMT_STS` | fp32 | 128 B (32 × 4 B) | 20 | cited, `op-bursts.md` |
| `SIMT_SEL` | fp32, one select in kernel | 32 el | 8 (registry band is two selects) | cited registry; CF1 same note |
| `SIMT_IADD_I` | int32 add-imm | 32 adds | ~9 | climbed |
| `SIMT_ISETP` | int32 compare | 32 compares | 8 | climbed |

## 2. SIMT_LDS

Cited. fp32 `LDS.b32`, size-scaled. Chart-thread cell **95.95 B/cyc @512**.

```text
one thread owns one fp32 per issue, stride = threads
warp issue: lane0→e[tid] … lane31→e[tid+31]     ← 32 × 4 B = 128 B
```

| threads | B/cyc |
| --- | --- |
| 256 | 76.38 |
| **512** | **95.95** |
| 1024 | 97.72 |

## 3. SIMT_STS

Cited. Chart-thread cell **95.34 B/cyc @512**.

| threads | B/cyc |
| --- | --- |
| 256 | 92.30 |
| **512** | **95.34** |
| 1024 | 99.60 |

## 4. SIMT_SEL

Cited from the registry (same as CF1). Two-select drained band. CF3's kernel
issues **one** SEL per element; map through `issues = el/32`.

| threads | rate (el/cyc) |
| --- | --- |
| 128 | 23.68 |
| 256 | 26.01 |
| **512** | **12.98** |
| 1024 | 11.35 |

## 5. SIMT_IADD_I

No registry row. Schedule 1 (`cce/iadd_s1.asc`, `a[i]+1`, 16 el/thread).
Rate from the post-`LDS` late-PC band (15 PCs of the add-imm).

```text
one thread owns one int32 per issue
warp issue: lane0→a[tid]+1 … lane31→a[tid+31]+1
```

| threads | band issues | busy (cyc) | el/cyc |
| --- | --- | --- | --- |
| 128 | 60 | 54 | 37.93 |
| 256 | 120 | 90 | 45.51 |
| **512** | **240** | **174** | **47.08** |
| 1024 | 480 | 338 | 48.47 |

Runs: `runs/uarch-iaddi-t{128,256,512,1024}/logs/`. Rising with warps.

![IADD_I @512 Instr IPC](plots/iaddi512-instr.png)

![IADD_I @512 Warp IPC](plots/iaddi512-warp.png)

## 6. SIMT_ISETP

No registry row. CF1's `FSETP` is fp. Schedule 1 (`cce/isetp_s1.asc`):
drained integer compare feeding a select.

```text
one thread owns one int32 compare per issue
warp issue: lane0→(a[tid]==w[tid]) …
```

| threads | issues | busy (cyc) | el/cyc |
| --- | --- | --- | --- |
| 128 | 64 | 89 | 23.01 |
| 256 | 128 | 121 | 33.85 |
| **512** | **256** | **231** | **35.46** |
| 1024 | 500 | 1413 | 11.60 (over-fill) |

Runs: `runs/uarch-isetp-t{128,256,512,1024}/logs/`. Peaks at 512; collapses at
1024 like the registry FSETP row.

![ISETP @512 Instr IPC](plots/isetp512-instr.png)

![ISETP @512 Warp IPC](plots/isetp512-warp.png)

## Conclusion

| Op | line at t512 | kind |
| --- | --- | --- |
| LDS.b32 | 95.95 B/cyc | cited |
| STS | 95.34 B/cyc | cited |
| SEL | 12.98 el/cyc (registry two-select) | cited |
| IADD_I | **47.08** el/cyc | climbed |
| ISETP | **35.46** el/cyc, act 8 | climbed |
