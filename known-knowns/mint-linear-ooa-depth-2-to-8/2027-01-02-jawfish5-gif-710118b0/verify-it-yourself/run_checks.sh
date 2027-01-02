#!/bin/sh
# Run from the package folder: sh verify-it-yourself/run_checks.sh
# Needs POSIX sh, coreutils, python3 (standard library only) and g++ (or c++).
# Last output line: PASS (exit 0) or FAIL (exit 1).
# Reruns all three exhaustive provers at s = 7, 8 and 9. The Python prover (prover 2)
# takes about 3.5 minutes at s = 8 and about 3.5 minutes at s = 9, so the full run
# takes about 7 to 8 minutes. Runs use nice -n 10 and at most 3 threads.
# Compiled binaries and temporary copies go to a temporary directory outside the package.
export PYTHONDONTWRITEBYTECODE=1
THREADS=3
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
FAILED=0
bad() { echo "CHECK FAILED: $*"; FAILED=1; }
run() {
  secs=$1; shift
  if command -v timeout >/dev/null 2>&1; then timeout -k 5 "$secs" nice -n 10 "$@"; else nice -n 10 "$@"; fi
}

echo "== 1. Integrity: SHA256SUMS and pinned hashes"
if [ -f SHA256SUMS ] && sha256sum -c --quiet SHA256SUMS >"$WORK/sums.log" 2>&1; then
  echo "sha256sum -c SHA256SUMS: all $(wc -l < SHA256SUMS | tr -d ' ') listed files OK"
else
  cat "$WORK/sums.log" 2>/dev/null; bad "SHA256SUMS"
fi
python3 - <<'PY' >"$WORK/pins.log" 2>&1
import hashlib, json, os, sys
pins = {
 "object/result_b3_T2_m6_s8_p1.json": "710118b09dc38f7f6f38ee5bfc902f856f5596a880d6fd62d25d9086911c0c40",
 "how-we-built-it/prover1_primal_cpp_orbit_reduced.cpp": "759ee29cfdf090a8b6d0b76d9c511ae95eba2127e520624b56b4a2599195c7fa",
 "how-we-built-it/prover2_primal_python.py": "ea5fd7f5ddb8f9c230a2dbbd8c9ed0ffe2035d1849b03f72f009f483102d3351",
 "verify-it-yourself/prover3_dual_nrt_cpp.cpp": "e785006f70c5041dfd9e0774413fb986d123ff3eb83984bf6a646b69d51f92af",
 "verify-it-yourself/verify_ooa.py": "f2631f80572fde6a8b2053601684b11a2bc84c566373c0b079b7a6af4fc4373a",
 "verify-it-yourself/witnesses/witness_s7_prover1.txt": "042d3c921f80c0d815b5bca51b48a274f54afe8670a5382c7b817bd189ed19c4",
 "verify-it-yourself/witnesses/witness_s7_prover3.txt": "55088334a0e69deba24d1eb3bc864a68d9d4e1537991cc19b06731a6a80c07d9",
}
bad = 0
for p, want in pins.items():
    got = hashlib.sha256(open(p, "rb").read()).hexdigest() if os.path.isfile(p) else "missing"
    print("pinned %s %s" % (p, "OK" if got == want else "MISMATCH " + got))
    bad |= got != want
try:
    o = json.load(open("object/result_b3_T2_m6_s8_p1.json", encoding="utf-8"))
    checks = [
        o["target_id"] == "mint-linear-ooa-depth-2-to-8",
        o["partial_win"] == "p1",
        o["claim"] == "No linear OOA(3^6, 8, F_3, 2, 5) exists.",
        o["cell"] == {"b": 3, "T": 2, "m": 6, "s": 8},
        o["k_excluded"] == 5,
        o["mint_before"] == {"constructive_linear_t": 2, "linear_lower_bound_t": 1},
        o["mint_after"]["linear_lower_bound_t"] == 2 and o["mint_after"]["exact_t"] == 2,
        [(c["T"], c["linear_lower_bound_t_after"]) for c in o["depth_reduction_cells"]] == [(3, 2), (4, 2)],
        o["results"]["s8_target"] == {"prover1": "INFEASIBLE", "prover2": "INFEASIBLE", "prover3": "INFEASIBLE"},
        sorted(p["sha256"] for p in o["provers"]) == sorted([pins["how-we-built-it/prover1_primal_cpp_orbit_reduced.cpp"], pins["how-we-built-it/prover2_primal_python.py"], pins["verify-it-yourself/prover3_dual_nrt_cpp.cpp"]]),
    ]
    print("object content:", "OK" if all(checks) else "MISMATCH")
    bad |= not all(checks)
except Exception as e:
    print("object content: ERROR", e); bad = 1
sys.exit(bad)
PY
[ $? -eq 0 ] || bad "pinned hashes or object content"
if [ "$FAILED" -ne 0 ]; then echo "stopping before the reruns"; FINISHED=1; echo FAIL; exit 1; fi

echo "== 2. s = 7 validation witnesses, checked by verify_ooa.py"
for w in verify-it-yourself/witnesses/witness_s7_prover1.txt verify-it-yourself/witnesses/witness_s7_prover3.txt; do
  python3 verify-it-yourself/verify_ooa.py "$w" --b 3 --T 2 --m 6 --s 7 --k 5 >"$WORK/v.log" 2>&1
  rc=$?
  sed "s|^|$w: |" "$WORK/v.log"
  if [ "$rc" -ne 0 ] || [ "$(tail -n 1 "$WORK/v.log")" != "PASS" ]; then bad "$w did not pass verify_ooa.py"; fi
done
# Negative control: change one entry of the prover 1 witness; the checker must reject it.
NEG="$WORK/negw.txt" python3 - <<'PY'
import os
rows = [l.split() for l in open("verify-it-yourself/witnesses/witness_s7_prover1.txt") if l.strip()]
rows[0][0] = "0" if rows[0][0] != "0" else "1"
open(os.environ["NEG"], "w").write("\n".join(" ".join(r) for r in rows) + "\n")
PY
python3 verify-it-yourself/verify_ooa.py "$WORK/negw.txt" --b 3 --T 2 --m 6 --s 7 --k 5 >"$WORK/neg.log" 2>&1
rc=$?
if [ "$rc" -ne 0 ]; then echo "negative control (first entry of the s = 7 witness set to 0): REJECTED (as required)"
else bad "negative control witness was accepted"; fi

echo "== 3. Compile provers 1 and 3"
CXX=$(command -v g++ || command -v c++)
if [ -z "$CXX" ]; then bad "no C++ compiler"; else
  "$CXX" -O2 -std=c++17 -pthread how-we-built-it/prover1_primal_cpp_orbit_reduced.cpp -o "$WORK/p1" >"$WORK/cc1.log" 2>&1 || { cat "$WORK/cc1.log"; bad "compile prover 1"; }
  "$CXX" -O2 -std=c++17 -pthread verify-it-yourself/prover3_dual_nrt_cpp.cpp -o "$WORK/p3" >"$WORK/cc3.log" 2>&1 || { cat "$WORK/cc3.log"; bad "compile prover 3"; }
fi
if [ "$FAILED" -ne 0 ]; then FINISHED=1; echo FAIL; exit 1; fi
echo "compiled prover 1 and prover 3"

echo "== 4. Rerun all three provers at s = 7 (control: a linear OOA of strength 5 exists)"
run 120 "$WORK/p1" 7 "$THREADS" "$WORK/p1_s7.txt" >"$WORK/p1_s7.log" 2>&1; rc=$?
grep -E "FOUND|INFEASIBLE" "$WORK/p1_s7.log"
if [ "$rc" -eq 0 ] && grep -q "^FOUND" "$WORK/p1_s7.log"; then echo "prover 1 s=7: FOUND (exit 0) OK"; else bad "prover 1 s=7 (exit $rc)"; fi
run 300 python3 how-we-built-it/prover2_primal_python.py 7 >"$WORK/p2_s7.log" 2>&1; rc=$?
grep -E "FOUND|INFEASIBLE" "$WORK/p2_s7.log"
if [ "$rc" -eq 0 ] && grep -q "FOUND" "$WORK/p2_s7.log"; then echo "prover 2 s=7: FOUND (exit 0) OK"; else bad "prover 2 s=7 (exit $rc)"; fi
run 120 "$WORK/p3" 7 "$THREADS" "$WORK/p3_s7.txt" >"$WORK/p3_s7.log" 2>&1; rc=$?
grep -E "FOUND|INFEASIBLE" "$WORK/p3_s7.log"
if [ "$rc" -eq 0 ] && grep -q "FOUND" "$WORK/p3_s7.log"; then echo "prover 3 s=7: FOUND (exit 0) OK"; else bad "prover 3 s=7 (exit $rc)"; fi
for f in "$WORK/p1_s7.txt" "$WORK/p3_s7.txt"; do
  python3 verify-it-yourself/verify_ooa.py "$f" --b 3 --T 2 --m 6 --s 7 --k 5 >"$WORK/v.log" 2>&1; rc=$?
  if [ "$rc" -eq 0 ] && [ "$(tail -n 1 "$WORK/v.log")" = "PASS" ]; then echo "fresh s = 7 witness $(basename "$f"): verify_ooa.py PASS"; else sed "s|^|  |" "$WORK/v.log"; bad "fresh s = 7 witness $(basename "$f")"; fi
done

echo "== 5. Rerun all three provers at s = 8 (the claim: no linear OOA(3^6, 8, F_3, 2, 5))"
run 120 "$WORK/p1" 8 "$THREADS" "$WORK/p1_s8.txt" >"$WORK/p1_s8.log" 2>&1; rc=$?
grep -E "FOUND|INFEASIBLE|Case B\]" "$WORK/p1_s8.log"
if [ "$rc" -eq 1 ] && grep -q "PROVEN INFEASIBLE: no linear OOA(3\^6, 8, F_3, 2, 5) exists" "$WORK/p1_s8.log" && grep -q "nodes=52954" "$WORK/p1_s8.log"; then echo "prover 1 s=8: PROVEN INFEASIBLE (exit 1, nodes=52954) OK"; else bad "prover 1 s=8 (exit $rc)"; fi
run 1200 python3 how-we-built-it/prover2_primal_python.py 8 >"$WORK/p2_s8.log" 2>&1; rc=$?
grep -E "FOUND|INFEASIBLE|cands=|orbits" "$WORK/p2_s8.log"
if [ "$rc" -eq 1 ] && grep -q "PROVEN INFEASIBLE (Python independent): no linear OOA(3\^6, 8, F_3, 2, 5) exists" "$WORK/p2_s8.log" && grep -q "nodes=597647" "$WORK/p2_s8.log"; then echo "prover 2 s=8: PROVEN INFEASIBLE (exit 1, nodes=597647) OK"; else bad "prover 2 s=8 (exit $rc)"; fi
run 300 "$WORK/p3" 8 "$THREADS" "$WORK/p3_s8.txt" >"$WORK/p3_s8.log" 2>&1; rc=$?
grep -E "FOUND|INFEASIBLE|cands=" "$WORK/p3_s8.log"
if [ "$rc" -eq 1 ] && grep -q "PROVEN INFEASIBLE (Dual Prover #3): no \[(8, 2), 10, >=6\]_3 code exists" "$WORK/p3_s8.log" && grep -q "nodes=597647" "$WORK/p3_s8.log"; then echo "prover 3 s=8: PROVEN INFEASIBLE (exit 1, nodes=597647) OK"; else bad "prover 3 s=8 (exit $rc)"; fi

echo "== 6. Rerun all three provers at s = 9 (control: infeasible, consistent with MinT t = 2)"
run 120 "$WORK/p1" 9 "$THREADS" "$WORK/p1_s9.txt" >"$WORK/p1_s9.log" 2>&1; rc=$?
grep -E "FOUND|INFEASIBLE" "$WORK/p1_s9.log"
if [ "$rc" -eq 1 ] && grep -q "PROVEN INFEASIBLE: no linear OOA(3\^6, 9, F_3, 2, 5) exists" "$WORK/p1_s9.log" && grep -q "nodes=50278" "$WORK/p1_s9.log"; then echo "prover 1 s=9: PROVEN INFEASIBLE (exit 1, nodes=50278) OK"; else bad "prover 1 s=9 (exit $rc)"; fi
run 1200 python3 how-we-built-it/prover2_primal_python.py 9 >"$WORK/p2_s9.log" 2>&1; rc=$?
grep -E "FOUND|INFEASIBLE" "$WORK/p2_s9.log"
if [ "$rc" -eq 1 ] && grep -q "PROVEN INFEASIBLE" "$WORK/p2_s9.log" && grep -q "nodes=576184" "$WORK/p2_s9.log"; then echo "prover 2 s=9: PROVEN INFEASIBLE (exit 1, nodes=576184) OK"; else bad "prover 2 s=9 (exit $rc)"; fi
run 300 "$WORK/p3" 9 "$THREADS" "$WORK/p3_s9.txt" >"$WORK/p3_s9.log" 2>&1; rc=$?
grep -E "FOUND|INFEASIBLE" "$WORK/p3_s9.log"
if [ "$rc" -eq 1 ] && grep -q "PROVEN INFEASIBLE (Dual Prover #3): no \[(9, 2), 12, >=6\]_3 code exists" "$WORK/p3_s9.log" && grep -q "nodes=576184" "$WORK/p3_s9.log"; then echo "prover 3 s=9: PROVEN INFEASIBLE (exit 1, nodes=576184) OK"; else bad "prover 3 s=9 (exit $rc)"; fi

echo "== 7. Depth reduction"
echo "If a linear OOA(3^6, 8, F_3, T, 5) existed for T = 3 or T = 4, keeping the first 2 columns of each block would give a linear OOA(3^6, 8, F_3, 2, 5) (how-we-built-it/PROOF.md, section 8)."
echo "Section 5 found none, so none exists for T = 3 or T = 4 either."

echo "== 8. Result"
FINISHED=1
if [ "$FAILED" -eq 0 ]; then echo PASS; exit 0; else echo FAIL; exit 1; fi
