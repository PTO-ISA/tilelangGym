#!/bin/bash
# CF2 single-opcode climbs: record one CCE body at one config.
# Usage: run_one_op.sh simt NAME ASC THREADS SRC_BYTES DST_BYTES
#        run_one_op.sh simd NAME ASC NVEC SRC_BYTES DST_BYTES
# Stop: touch STOP in the case dir -> exits before the next cell.
set -uo pipefail
CASE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
MODE=${1:?mode}
NAME=${2:?name}
ASC=${3:?asc}
CFG=${4:?threads-or-nvec}
SRC=${5:?src_bytes}
DST=${6:?dst_bytes}

[[ -f "$CASE/STOP" ]] && { echo "STOP seen before $NAME-$CFG"; exit 0; }

CANN=/mnt/fluxdata/Ascend/cann_92b2/cann-9.2.0-beta.2
SIM="$CANN/tools/simulator/Ascend950PR_9599/lib"
PY=/home/onasismelchiorjeyakumar/workspace/tilelang/.venv/bin/python
BISHENG="$CANN/tools/ccec_compiler/bin/bisheng"
ROOT=/home/onasismelchiorjeyakumar/workspace/tilelang

if [[ "$MODE" == "simt" ]]; then
  RUN="$CASE/simt-uarch/runs/${NAME}-t${CFG}"
  DEFINE="-DSIMT_THREADS=$CFG"
  LAUNCH="$CASE/cce_launch.py"
else
  RUN="$CASE/simd-uarch/runs/${NAME}-n${CFG}"
  DEFINE="-DNVEC=$CFG"
  LAUNCH="$CASE/simd_launch.py"
fi
mkdir -p "$RUN"

export ASCEND_HOME_PATH="$CANN" ASCEND_TOOLKIT_HOME="$CANN" ASCEND_OPP_PATH="$CANN/opp" ASCEND_AICPU_PATH="$CANN"
export TOOLCHAIN_HOME="$CANN/toolkit"
export TL_CAMODEL_LIB="$SIM"
export TILELANG_DISABLE_CACHE=1 SV_CAMODEL_READY=1
LD=$(printf '%s\n' "${LD_LIBRARY_PATH:-}" | tr ':' '\n' | grep -v -E '/runtime/lib64$|/Ascend/driver/' | paste -sd: - || true)
export LD_LIBRARY_PATH="$SIM:$CANN/lib64:$CANN/devlib${LD:+:$LD}"
export PATH="$(dirname "$PY"):$CANN/bin:$CANN/tools/ccec_compiler/bin:$PATH"
export PYTHONPATH="$CANN/python/site-packages${PYTHONPATH:+:$PYTHONPATH}"
export CAMODEL_LOG_PATH="$RUN/npusim" CORE_LOG_PATH="$RUN/npusim"
unset CPLUS_INCLUDE_PATH
mkdir -p "$RUN/npusim" "$RUN/logs"

"$BISHENG" -O2 -fPIC -std=c++20 -shared --npu-arch=dav-3510 $DEFINE \
  -I "$ROOT/src" -Wl,--no-mmap-output-file "$ASC" -o "$RUN/body.so" || { echo "COMPILE_FAIL $NAME-$CFG"; exit 1; }

set +e
(
  cd "$RUN/npusim"
  npusim record -s Ascend950 -n 0 -o "$RUN/npusim" \
    "$PY $LAUNCH $RUN/body.so $SRC $DST"
) >"$RUN/record.log" 2>&1
set -e
if ! grep -q "PASS " "$RUN/record.log"; then
  echo "RECORD_FAIL $NAME-$CFG"
  tail -n 15 "$RUN/record.log" >&2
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

# The text dumps are a rendering of instr.bin; the model only writes them for
# the log-enabled core set. Regenerate the veccore0 pair from the binary with
# cannsim's decoder (CF1 run_case.py recipe).
bin_path = logs / "instr.bin"
if bin_path.exists():
    import sys as _sys
    _sys.path.insert(0, "/mnt/fluxdata/Ascend/cann_92b2/cann-9.2.0-beta.2/python/site-packages")
    from cannsim.core.public.instr_decoder import decode_instr_logs_from_file

    sub = [e for e in decode_instr_logs_from_file(bin_path) if e.core == 0 and e.sub == 1]
    sub.sort(key=lambda e: (e.is_popped, e.time))
    for is_popped, name in ((1, "core0.veccore0.instr_popped_log.dump"), (0, "core0.veccore0.instr_log.dump")):
        (logs / name).write_text("".join(str(e) + "\n" for e in sub if e.is_popped == is_popped))
    print("regenerated veccore0 text dumps")
PY
echo "OK $NAME-$CFG"
