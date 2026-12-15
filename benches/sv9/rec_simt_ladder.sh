#!/bin/bash
# SIMT E ladder recordings at the best thread configs (t32 pinned, t128 ladder).
set -uo pipefail
CASE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ASC=/mnt/fluxdata/Ascend/cann_92b2/cann-9.2.0-beta.2
SIM="$ASC/tools/simulator/Ascend950PR_9599/lib"
PY_ASC=/home/onasismelchiorjeyakumar/workspace/tilelang/.venv/bin/python

for spec in "512 8 32" "1024 8 32" "2048 8 32" "512 8 128" "1024 8 128" "2048 8 128"; do
  [[ -f "$CASE/STOP" ]] && { echo "STOP before $spec"; exit 0; }
  set -- $spec
  E=$1; K=$2; T=$3
  RUN="$CASE/runs/rec-simt-e${E}-k${K}-t${T}-keep"
  mkdir -p "$RUN/npusim"
  echo "[rec-simt] E=$E K=$K T=$T start $(date +%H:%M:%S)"
  (
    cd "$RUN/npusim"
    export LD_LIBRARY_PATH="$SIM:$ASC/lib64:$ASC/devlib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
    export LD_PRELOAD="$SIM/libruntime_camodel.so"
    export TL_CAMODEL_LIB="$SIM"
    export ASCEND_HOME_PATH="$ASC" ASCEND_TOOLKIT_HOME="$ASC" ASCEND_OPP_PATH="$ASC/opp" ASCEND_AICPU_PATH="$ASC"
    export TOOLCHAIN_HOME="$ASC/toolkit"
    export TILELANG_PTODSL_PYTHON="$PY_ASC"
    export TILELANG_DISABLE_CACHE=1 TILELANG_DISABLE_DATA_RACE_CHECK=1 SV_CAMODEL_READY=1
    export PATH="$(dirname "$PY_ASC"):$ASC/bin:$ASC/tools/ccec_compiler/bin:$PATH"
    export PYTHONPATH="$ASC/python/site-packages${PYTHONPATH:+:$PYTHONPATH}"
    export CAMODEL_LOG_PATH="$RUN/npusim" CORE_LOG_PATH="$RUN/npusim"
    npusim record -s Ascend950 -n 0 -o "$RUN/npusim" \
      "$PY_ASC $CASE/verify_twins.py simt $E $K $T keep"
  ) >"$RUN/record.log" 2>&1
  grep -q "PASS " "$RUN/record.log" && echo "[rec-simt] E=$E K=$K T=$T PASS" || echo "[rec-simt] E=$E K=$K T=$T FAIL"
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
PY
done
echo "simt ladder done"
