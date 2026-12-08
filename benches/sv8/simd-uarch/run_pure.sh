#!/bin/bash
# Record one pure SIMD opcode. Usage: run_pure.sh op
set -euo pipefail
OP=${1:?op}
CASE="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
CANN=/mnt/fluxdata/Ascend/cann_92b2/cann-9.2.0-beta.2
SIM="$CANN/tools/simulator/Ascend950PR_9599/lib"
PY=/home/onasismelchiorjeyakumar/workspace/simd_exploration/tilelang/.venv/bin/python
RUN="$CASE/simd-uarch/runs/${OP}"
mkdir -p "$RUN/npusim" "$RUN/logs"

export ASCEND_HOME_PATH="$CANN"
export ASCEND_TOOLKIT_HOME="$CANN"
export ASCEND_OPP_PATH="$CANN/opp"
export ASCEND_AICPU_PATH="$CANN"
export TOOLCHAIN_HOME="$CANN/toolkit"
export TL_CAMODEL_LIB="$SIM"
export TILELANG_DISABLE_CACHE=1
export TILELANG_DISABLE_DATA_RACE_CHECK=1
export TILELANG_PTODSL_PYTHON="$PY"
export SV_CAMODEL_READY=1
LD=$(printf '%s\n' "${LD_LIBRARY_PATH:-}" | tr ':' '\n' | grep -v -E '/runtime/lib64$|/Ascend/driver/' | paste -sd: - || true)
export LD_LIBRARY_PATH="$SIM:$CANN/lib64:$CANN/devlib${LD:+:$LD}"
export PATH="$(dirname "$PY"):$CANN/bin:$CANN/tools/ccec_compiler/bin:$PATH"
export PYTHONPATH="$CANN/python/site-packages${PYTHONPATH:+:$PYTHONPATH}"
export CAMODEL_LOG_PATH="$RUN/npusim"
export CORE_LOG_PATH="$RUN/npusim"

set +e
(
  cd "$RUN/npusim"
  npusim record -s Ascend950 -n 0 -o "$RUN/npusim" \
    "$PY $CASE/simd-uarch/pure.py $OP $RUN"
) >"$RUN/record.log" 2>&1
set -e
if ! grep -q "PASS " "$RUN/record.log"; then
  echo "FAIL $OP" >&2
  tail -n 25 "$RUN/record.log" >&2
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
    dest = {"instr.bin": "instr.bin", "chip0_instr.bin": "instr.bin"}.get(path.name)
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
echo "OK $OP"
