#!/bin/sh
# Run from the package folder: sh verify-it-yourself/run_checks.sh
export PYTHONDONTWRITEBYTECODE=1
SELF_DIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd) || { echo FAIL; exit 1; }
cd "$SELF_DIR/.." || { echo FAIL; exit 1; }
python3 verify-it-yourself/reproduce.py
rc=$?
if [ "$rc" -eq 127 ]; then echo FAIL; fi
exit "$rc"
