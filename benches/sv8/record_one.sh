#!/bin/bash
# One recorded SV8 launch.
# Usage: record_one.sh simt|simd|ptodsl R C G threads [arm]
# SIMT uses the Ascend TileLang venv. SIMD and PTO-DSL use the PTO venv.
set -euo pipefail

MODE=${1:?mode}
R=${2:?R}
C=${3:?C}
G=${4:?G}
T=${5:?threads}
ARM=${6:-live}

CASE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ASC=/mnt/fluxdata/Ascend/cann_92b2/cann-9.2.0-beta.2
SIM="$ASC/tools/simulator/Ascend950PR_9599/lib"
if [[ "$MODE" == "simt" ]]; then
  PY=/home/onasismelchiorjeyakumar/workspace/tilelang/.venv/bin/python
else
  PY=/home/onasismelchiorjeyakumar/workspace/simd_exploration/tilelang/.venv/bin/python
fi

TAG="${MODE}-${ARM}-r${R}c${C}g${G}-t${T}"
RUN="$CASE/runs/$TAG"
mkdir -p "$RUN/npusim" "$RUN/logs"

LD=$(printf '%s\n' "${LD_LIBRARY_PATH:-}" | tr ':' '\n' | grep -v -E '/runtime/lib64$|/Ascend/driver/' | paste -sd: - || true)
export LD_LIBRARY_PATH="$SIM:$ASC/lib64:$ASC/devlib${LD:+:$LD}"
export TL_CAMODEL_LIB="$SIM"
export ASCEND_HOME_PATH="$ASC"
export ASCEND_TOOLKIT_HOME="$ASC"
export ASCEND_OPP_PATH="$ASC/opp"
export ASCEND_AICPU_PATH="$ASC"
export TOOLCHAIN_HOME="$ASC/toolkit"
export TILELANG_PTODSL_PYTHON="$PY"
export TILELANG_DISABLE_CACHE=1
export TILELANG_DISABLE_DATA_RACE_CHECK=1
export SV_CAMODEL_READY=1
export PATH="$(dirname "$PY"):$ASC/bin:$ASC/tools/ccec_compiler/bin:$PATH"
export PYTHONPATH="$ASC/python/site-packages${PYTHONPATH:+:$PYTHONPATH}"
export CAMODEL_LOG_PATH="$RUN/npusim"
export CORE_LOG_PATH="$RUN/npusim"

# The 9599 camodel writes the veccore0 text dumps into the working directory.
set +e
(
  cd "$RUN/npusim"
  "$PY" "$CASE/run_one.py" "$MODE" "$R" "$C" "$G" "$T" "$ARM" "$RUN"
) >"$RUN/record.log" 2>&1
rec_rc=$?
set -e
if ! grep -q "PASS " "$RUN/record.log"; then
  echo "record failed rc=$rec_rc" >&2
  tail -n 40 "$RUN/record.log" >&2
  exit 1
fi

"$PY" - "$RUN" <<'PY'
import sys
from pathlib import Path

sys.path.insert(0, str(Path(sys.argv[1]).resolve().parents[1]))
import harness

run = Path(sys.argv[1])
copied = harness.copy_kept_logs(run / "npusim", run / "logs")
missing = [
    name
    for name in (
        "core0.veccore0.instr_popped_log.dump",
        "core0.veccore0.instr_log.dump",
    )
    if name not in copied
]
print("logs", " ".join(copied) if copied else "(none)")
if missing:
    print("missing", " ".join(missing))
    raise SystemExit(1)
PY
