#!/bin/bash
# Compile one .asc and record it at one thread count.
# Usage: run_cce.sh name asc threads src_bytes dst_bytes
set -euo pipefail
NAME=${1:?name}
ASC_FILE=${2:?asc}
THREADS=${3:?threads}
SRC_BYTES=${4:?src}
DST_BYTES=${5:?dst}

CASE="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
ROOT=/home/onasismelchiorjeyakumar/workspace/tilelang
CANN=/mnt/fluxdata/Ascend/cann_92b2/cann-9.2.0-beta.2
SIM="$CANN/tools/simulator/Ascend950PR_9599/lib"
PY=/home/onasismelchiorjeyakumar/workspace/tilelang/.venv/bin/python
BISHENG="$CANN/tools/ccec_compiler/bin/bisheng"

RUN="$CASE/simt-uarch/runs/${NAME}-t${THREADS}"
mkdir -p "$RUN"
export ASCEND_HOME_PATH="$CANN"
unset CPLUS_INCLUDE_PATH
"$BISHENG" -O2 -fPIC -std=c++20 -shared --npu-arch=dav-3510 \
  -DSIMT_THREADS="$THREADS" -DSIMT_WPT="${SIMT_WPT:-32}" \
  -I "$ROOT/src" \
  -Wl,--no-mmap-output-file \
  "$ASC_FILE" -o "$RUN/body.so"

export ASCEND_HOME_PATH="$CANN"
export ASCEND_TOOLKIT_HOME="$CANN"
export ASCEND_OPP_PATH="$CANN/opp"
export ASCEND_AICPU_PATH="$CANN"
export TOOLCHAIN_HOME="$CANN/toolkit"
export TL_CAMODEL_LIB="$SIM"
export TILELANG_DISABLE_CACHE=1
export SV_CAMODEL_READY=1
LD=$(printf '%s\n' "${LD_LIBRARY_PATH:-}" | tr ':' '\n' | grep -v -E '/runtime/lib64$|/Ascend/driver/' | paste -sd: - || true)
export LD_LIBRARY_PATH="$SIM:$CANN/lib64:$CANN/devlib${LD:+:$LD}"
export PATH="$(dirname "$PY"):$CANN/bin:$CANN/tools/ccec_compiler/bin:$PATH"
export PYTHONPATH="$CANN/python/site-packages${PYTHONPATH:+:$PYTHONPATH}"
export CAMODEL_LOG_PATH="$RUN/npusim"
export CORE_LOG_PATH="$RUN/npusim"
mkdir -p "$RUN/npusim" "$RUN/logs"

set +e
(
  cd "$RUN/npusim"
  npusim record -s Ascend950 -n 0 -o "$RUN/npusim" \
    "$PY $CASE/simt-uarch/cce_launch.py $RUN/body.so $SRC_BYTES $DST_BYTES"
) >"$RUN/record.log" 2>&1
set -e
if ! grep -q "PASS " "$RUN/record.log"; then
  echo "FAIL $NAME t=$THREADS" >&2
  tail -n 30 "$RUN/record.log" >&2
  exit 1
fi
python3 - "$RUN" <<'PY'
import shutil, sys
from pathlib import Path
run = Path(sys.argv[1])
logs = run / "logs"
logs.mkdir(exist_ok=True)
found = {}
for path in (run / "npusim").rglob("*"):
    if not path.is_file():
        continue
    dest = {
        "core0.veccore0.instr_popped_log.dump": "core0.veccore0.instr_popped_log.dump",
        "core0.veccore0.instr_log.dump": "core0.veccore0.instr_log.dump",
        "instr.bin": "instr.bin",
        "chip0_instr.bin": "instr.bin",
    }.get(path.name)
    if dest is None:
        continue
    prev = found.get(dest)
    if prev is None or path.stat().st_mtime >= prev.stat().st_mtime:
        found[dest] = path
for dest, path in found.items():
    shutil.copy2(path, logs / dest)
print("logs", " ".join(sorted(found)) if found else "(none)")
if "instr.bin" not in found:
    raise SystemExit("missing instr.bin")
PY
echo "OK $NAME t=$THREADS"
