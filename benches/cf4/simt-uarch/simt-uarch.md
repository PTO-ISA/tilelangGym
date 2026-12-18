# CF4 SIMT single-op lines

- Chart thread: **512**, the baseline winner.
- Dtype fp32. One warp issue is 32 lanes.
- `SIMT_BRANCH`, `SIMT_START_DVG`, `SIMT_END_DVG` are the nested-`if` control. No pure-burst row. They are not sections here.
- Cited cells were not re-run.

## Case config

- `SIMT_LDS` — 128 B/issue (32 × 4 B). Active latency in the registry: 27–29 cyc.
- `SIMT_STS` — registry cell is 128 B/issue. This kernel's store is a `float2` (256 B/issue, 32 issues cover 8192 B).
- `SIMT_FSETP` — 32 compares/issue. Active 8 cyc.
- `SIMT_FMUL` — 32 products/issue. Active 10–11 cyc. Registry band is `v * scalar`. The kernel is elementwise `x * scale` and still emits `SIMT_FMUL`.

## LDS

- Cited. Schedule 2, size-scaled fp32, `cce/examples/lds/schedule-fp32-size.asc`.
- One warp issue: lane `t` reads 4 B, 128 B total.

| threads | rate (B/cyc) |
| --- | ---: |
| 256 | 76.38 |
| **512** | **95.95** |
| 1024 | 97.72 |

- No 128t cell in that row.

## STS

- Cited. Schedule 1, coalesced fp32, `cce/examples/sts/schedule-1.asc`.
- The row's issue is 128 B. The kernel issues 256 B `float2` stores. Nearest pure store line, not the same width.

| threads | rate (B/cyc) |
| --- | ---: |
| 256 | 92.30 |
| **512** | **95.34** |
| 1024 | 99.60 |

## FSETP

- Cited. Schedule 2, drained preload, `cce/examples/fsetp/schedule-2.asc`.
- One warp issue: 32 resident compares.

| threads | rate (el/cyc) |
| --- | ---: |
| 128 | 22.76 |
| 256 | 25.60 |
| **512** | **32.83** |
| 1024 | 12.75 |

## FMUL

- Cited. Schedule 2, drained preload, `v * scalar`, `cce/examples/fmul/schedule-2.asc`.
- One warp issue: 32 products.

| threads | rate (el/cyc) |
| --- | ---: |
| 128 | 33.85 |
| 256 | 40.35 |
| **512** | **41.37** |
| 1024 | 22.41 |

## SEL

- Registry drained Schedule 2 peaks **26.01 @256** and collapses to **12.98 @512** (over-fill).
- CF1 raised the study Expected to **40.4 el/cyc** (case ceiling; packed/fused SEL Effective). CF3 used 26.7 for one-select.
- CF4 Opmatch Effective is 14.58 el/cyc at t512 — above the stale 12.98 cell, under CF1's 40.4. **Expected used: 40.4** (cite CF1; no new climb).
- Registry ladder re-climb past 40.4 is still open (same as CF1).

| threads | registry rate (el/cyc) | note |
| --- | ---: | --- |
| 128 | 23.68 | cited |
| 256 | 26.01 | cited peak |
| 512 | 12.98 | cited; fragmented — do not use as Expected |
| 1024 | 11.35 | cited |
| CF1 ceiling | **40.4** | study Expected for CF4 |

## Conclusion

- Lines used by the SIMT theoretical note, at 512 threads:

| op | line |
| --- | --- |
| `SIMT_LDS` | 95.95 B/cyc |
| `SIMT_STS` | 95.34 B/cyc (128 B cell; kernel issues 256 B) |
| `SIMT_FSETP` | 32.83 el/cyc |
| `SIMT_FMUL` | 41.37 el/cyc |
| `SIMT_SEL` | **40.4 el/cyc** (CF1 study ceiling; not registry 12.98) |
