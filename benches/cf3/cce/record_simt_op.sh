#!/bin/bash
# record_simt_op.sh <name> <asc> <threads> <wpt> <launcher.py>
# Compile one CCE body, record it, keep the three veccore0 files.
set -euo pipefail
ASC=/mnt/fluxdata/Ascend/cann_92b2/cann-9.2.0-beta.2
SIM="$ASC/tools/simulator/Ascend950PR_9599/lib"
CASE="$(cd "$(dirname "$0")/.." && pwd)"
TL=/home/onasismelchiorjeyakumar/workspace/tilelang
PY=/home/onasismelchiorjeyakumar/workspace/tilelang/.venv/bin/python
NAME=$1; ASCF=$2; THREADS=$3; WPT=$4; LAUNCH=$5
RUN="$CASE/runs/$NAME"
mkdir -p "$RUN"

export ASCEND_HOME_PATH="$ASC" ASCEND_TOOLKIT_HOME="$ASC"
export ASCEND_OPP_PATH="$ASC/opp" ASCEND_AICPU_PATH="$ASC" TOOLCHAIN_HOME="$ASC/toolkit"
export TL_CAMODEL_LIB="$SIM" TILELANG_DISABLE_CACHE=1
LD=$(printf '%s\n' "${LD_LIBRARY_PATH:-}" | tr ':' '\n' | grep -v -E '/runtime/lib64$|/Ascend/driver/' | paste -sd: - || true)
export LD_LIBRARY_PATH="$SIM:$ASC/lib64:$ASC/devlib${LD:+:$LD}"
export PATH="$(dirname "$PY"):$ASC/bin:$ASC/tools/ccec_compiler/bin:$PATH"
export PYTHONPATH="$ASC/python/site-packages${PYTHONPATH:+:$PYTHONPATH}"

bisheng -O2 -fPIC -std=c++20 -shared --npu-arch=dav-3510 \
  -DSIMT_THREADS="$THREADS" -DSIMT_WPT="$WPT" \
  -I "$TL/src" -I "$ASC/aarch64-linux/include" -I "$ASC/aarch64-linux/asc/include" \
  -Wl,--no-mmap-output-file \
  "$CASE/cce/$ASCF" -o "$RUN/body.so"

rm -rf "$RUN/npusim" "$RUN/log_ca"
mkdir -p "$RUN/npusim" "$RUN/log_ca" "$RUN/logs"
rm -f "$RUN/instr.bin"
export CAMODEL_LOG_PATH="$RUN/log_ca" CORE_LOG_PATH="$RUN/log_ca"
set +e
npusim record -s Ascend950 -o "$RUN/npusim" -g -n 0 \
  "cd '$RUN' && '$PY' '$CASE/cce/$LAUNCH' '$RUN/body.so' $THREADS $WPT" \
  >"$RUN/record.log" 2>&1
set -e
grep -q "PASS " "$RUN/record.log" || { echo "FAIL $NAME" >&2; tail -n 30 "$RUN/record.log" >&2; exit 1; }

"$PY" - "$RUN" "$ASC" <<'PY'
import sys
from pathlib import Path
run, cann = Path(sys.argv[1]), sys.argv[2]
sys.path.insert(0, cann + "/python/site-packages")
from cannsim.core.public.instr_decoder import decode_instr_logs_from_file
bins = [p for p in run.rglob("instr.bin") if p.parent != run / "logs"]
src = max(bins, key=lambda p: p.stat().st_mtime)
(run / "logs" / "instr.bin").write_bytes(src.read_bytes())
sub = [e for e in decode_instr_logs_from_file(run / "logs" / "instr.bin") if e.core == 0 and e.sub == 1]
sub.sort(key=lambda e: (e.is_popped, e.time))
for flag, name in ((1, "core0.veccore0.instr_popped_log.dump"), (0, "core0.veccore0.instr_log.dump")):
    (run / "logs" / name).write_text("".join(str(e) + "\n" for e in sub if e.is_popped == flag))
print("OK", run.name)
PY
