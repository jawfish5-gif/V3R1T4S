#!/bin/sh
export PYTHONDONTWRITEBYTECODE=1
SELF_DIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd) || { echo FAIL; exit 1; }
cd "$SELF_DIR/.." || { echo FAIL; exit 1; }
WORK=$(mktemp -d) || { echo FAIL; exit 1; }
FINISHED=0
cleanup() {
 rm -rf "$WORK"
 if [ "$FINISHED" -ne 1 ]; then echo FAIL; exit 1; fi
}
trap cleanup EXIT
trap 'exit 1' INT TERM HUP

if ! sha256sum -c --quiet SHA256SUMS; then echo "integrity check failed"; exit 1; fi
echo "SHA256SUMS: OK"
python3 verify-it-yourself/audit.py || exit 1
timeout 120 nice -n 10 python3 verify-it-yourself/exact_cover.py || exit 1

CXX=$(command -v g++ || command -v c++) || exit 1
timeout 120 nice -n 10 "$CXX" -O2 -std=c++20 -pthread how-we-built-it/benzel_row_dp.cpp -o "$WORK/A" || exit 1
timeout 120 nice -n 10 "$CXX" -O2 -std=c++20 -pthread how-we-built-it/benzel_k_dp.cpp -o "$WORK/B" || exit 1
N="$NMAX"
if [ -z "$N" ]; then N=10; fi
timeout 600 nice -n 10 env BUILD="$WORK" NMAX="$N" python3 verify-it-yourself/rerun_small.py || exit 1
FINISHED=1
echo PASS
