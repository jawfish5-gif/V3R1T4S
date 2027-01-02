# Run it yourself

All commands run from the package folder. Needs POSIX sh, Python 3, a C++17 compiler, and OR-Tools for prover 3 (`python3 -m pip install -r how-we-built-it/requirements.txt`). Provers 1 and 2 and the verifier need only C++17 or the Python standard library.

## One command
```sh
sh verify-it-yourself/run_checks.sh
```
Expected last line: `PASS`. Rough laptop time: under one minute. If OR-Tools is installed in a different Python environment, set `CPSAT_PYTHON` to that environment's Python interpreter before running the command.
The script checks integrity, verifies the three stored s=10 witnesses, checks that three corrupted witnesses are rejected, and reruns all three provers at s=10, s=11 and s=12. Actual output is in `verify-it-yourself/RECEIPTS.md`.

## Individual commands
Use a temporary directory outside the package:
```sh
TMP=$(mktemp -d)
g++ -O3 -std=c++17 -o "$TMP/exact_ooa_gf4" how-we-built-it/exact_ooa_gf4.cpp

nice -n 10 "$TMP/exact_ooa_gf4" 10 "$TMP/w.txt"
nice -n 10 python3 how-we-built-it/independent_dual_prover_gf4.py 10 "$TMP/w.txt"
nice -n 10 python3 verify-it-yourself/skeptic_cpsat_prover_gf4.py 10 "$TMP/w.txt"
nice -n 10 "$TMP/exact_ooa_gf4" 11 "$TMP/w.txt"
nice -n 10 python3 how-we-built-it/independent_dual_prover_gf4.py 11 "$TMP/w.txt"
nice -n 10 python3 verify-it-yourself/skeptic_cpsat_prover_gf4.py 11 "$TMP/w.txt"
nice -n 10 "$TMP/exact_ooa_gf4" 12 "$TMP/w.txt"
nice -n 10 python3 how-we-built-it/independent_dual_prover_gf4.py 12 "$TMP/w.txt"
nice -n 10 python3 verify-it-yourself/skeptic_cpsat_prover_gf4.py 12 "$TMP/w.txt"

# Stored s=10 witnesses
for w in verify-it-yourself/witnesses/witness_s10.txt verify-it-yourself/witnesses/witness_s10_py.txt verify-it-yourself/witnesses/witness_s10_cpsat.txt; do
  python3 verify-it-yourself/verify_ooa.py "$w" --b 4 --T 2 --m 5 --s 10 --k 4
done
rm -rf "$TMP"
```
The two Python provers also accept only the argument s for an infeasibility check. Every prover exits with 0 when it finds an array and with 1 when it proves infeasibility. Prover 3 exits with 2 if the solver does not finish. An exit code of 1 counts as infeasibility only together with the printed `PROVEN INFEASIBLE` line, which the reproduction script requires.

Each witness verification is expected to print:
```text
b=4 T=2 m=5 s=10 k=4: selections checked=615, dependent=0
dual: nonzero vectors of RT weight <= 4 checked=69405, dual words among them=0
PASS
```

## SHA-256 hashes
The complete list is `SHA256SUMS`.

| file | SHA-256 |
|---|---|
| `object/result_b4_T2_m5_s11_p1.json` | `341f8fe45db964727a4923096b35104683534edc94f364e86ab56dd0ca47ab63` |
| `how-we-built-it/exact_ooa_gf4.cpp` | `2fdba2419781c10c4595933f9600bd885315d44d72e8ffdf7d01d19a1d853caa` |
| `how-we-built-it/independent_dual_prover_gf4.py` | `529898b933cfd61fa1fe1d10d0a863ca9c0b4ccf994d07cb48818c7376d63cc9` |
| `verify-it-yourself/skeptic_cpsat_prover_gf4.py` | `7340750904e5202a28c37fda8c0561e850a2d57ac24f48253f576343afdada8d` |
| `verify-it-yourself/verify_ooa.py` | `f2631f80572fde6a8b2053601684b11a2bc84c566373c0b079b7a6af4fc4373a` |
| `verify-it-yourself/witnesses/witness_s10.txt` | `ef4c8bc74b8cbfa2e5992e0acdb2c419e3f444c4369521943d81919c62a749ee` |
| `verify-it-yourself/witnesses/witness_s10_py.txt` | `ef4c8bc74b8cbfa2e5992e0acdb2c419e3f444c4369521943d81919c62a749ee` |
| `verify-it-yourself/witnesses/witness_s10_cpsat.txt` | `22b944b38765e1f6e2ab4ac5f5cc2dca6caced7f3e869a83cba3ba8e541ee125` |

## Rebuilding the certificate
`object/result_b4_T2_m5_s11_p1.json` records the parameters, the source and witness hashes, and the results. The evidence itself is rebuilt by rerunning the three exhaustive provers as above; no external data is needed.

## Expected output of each individual command
Timings vary between runs. CP-SAT branch and conflict counts can also vary; the status must not. The output file path appears where the prover prints `w.txt`.
### Prover 1, s=10: exit code 0
```text
[Case U2] s=10: rem_w4=96, u_nodes=4, u_sols=1, found=1, elapsed=0.0001s
FOUND (Case U2) linear OOA(4^5, 10, F_4, 2, 4) saved to w.txt
```

### Prover 2, s=10: exit code 0
```text
[Dual Py Branch 1 (wt=4)] s=10: nodes=4, codes=1, found=True, elapsed=0.003s
FOUND (Dual Py Branch 1) linear OOA(4^5, 10, F_4, 2, 4)
```

### Prover 3, s=10: exit code 0
```text
[CP-SAT Branch B (wt=4 only)] s=10: status=OPTIMAL, branches=204, conflicts=0, elapsed=0.265s
FOUND (CP-SAT Branch B (wt=4 only)) linear OOA(4^5, 10, F_4, 2, 4) in 0.686s
```

### Prover 1, s=11: exit code 1
```text
[Case U2] s=11: rem_w4=96, u_nodes=9714, u_sols=0, found=0, elapsed=0.0324s
[Case U1] s=11: cands6=120, orbits=3
  orbit 0 (size=30, rem=76): u_sols=72
  orbit 1 (size=60, rem=40): u_sols=16
  orbit 2 (size=30, rem=8): u_sols=0
PROVEN INFEASIBLE (C++ primal): no linear OOA(4^5, 11, F_4, 2, 4) exists!
  total_u_nodes=11685, total_u_sols=88, u_sols_with_all_v_nonempty=0, max_v_per_block=0, elapsed=0.0405s
```

### Prover 2, s=11: exit code 1
```text
[Dual Py Branch 1 (wt=4)] s=11: nodes=9714, codes=0, found=False, elapsed=0.393s
[Dual Py Branch 2 (wt=5, NO S_5, NO Frob)] s=11: nodes=44051, codes=1728, found=False, elapsed=5.314s
PROVEN INFEASIBLE (Dual Py, zero S_5/Frob): no linear OOA(4^5, 11, F_4, 2, 4) exists!
  total_nodes=53765, total_[s,s-5,>=5]_4_codes=1728, max_v_per_block=0, elapsed=5.314s
```

### Prover 3, s=11: exit code 1
```text
[CP-SAT Branch B (wt=4 only)] s=11: status=INFEASIBLE, branches=0, conflicts=0, elapsed=0.163s
[CP-SAT Branch A (wt=5 exists)] s=11: status=INFEASIBLE, branches=35151, conflicts=5578, elapsed=1.882s
PROVEN INFEASIBLE (CP-SAT geometric, zero S_5/Frob): no linear OOA(4^5, 11, F_4, 2, 4) exists! total=2.397s
```

### Prover 1, s=12: exit code 1
```text
[Case U2] s=12: rem_w4=96, u_nodes=7153, u_sols=0, found=0, elapsed=0.0239s
[Case U1] s=12: cands6=120, orbits=3
  orbit 0 (size=30, rem=76): u_sols=0
  orbit 1 (size=60, rem=40): u_sols=0
  orbit 2 (size=30, rem=8): u_sols=0
PROVEN INFEASIBLE (C++ primal): no linear OOA(4^5, 12, F_4, 2, 4) exists!
  total_u_nodes=8486, total_u_sols=0, u_sols_with_all_v_nonempty=0, max_v_per_block=0, elapsed=0.0283s
```

### Prover 2, s=12: exit code 1
```text
[Dual Py Branch 1 (wt=4)] s=12: nodes=7153, codes=0, found=False, elapsed=0.240s
[Dual Py Branch 2 (wt=5, NO S_5, NO Frob)] s=12: nodes=30002, codes=0, found=False, elapsed=1.360s
PROVEN INFEASIBLE (Dual Py, zero S_5/Frob): no linear OOA(4^5, 12, F_4, 2, 4) exists!
  total_nodes=37155, total_[s,s-5,>=5]_4_codes=0, max_v_per_block=0, elapsed=1.360s
```

### Prover 3, s=12: exit code 1
```text
[CP-SAT Branch B (wt=4 only)] s=12: status=INFEASIBLE, branches=0, conflicts=0, elapsed=0.174s
[CP-SAT Branch A (wt=5 exists)] s=12: status=INFEASIBLE, branches=16016, conflicts=2436, elapsed=0.981s
PROVEN INFEASIBLE (CP-SAT geometric, zero S_5/Frob): no linear OOA(4^5, 12, F_4, 2, 4) exists! total=1.634s
```
