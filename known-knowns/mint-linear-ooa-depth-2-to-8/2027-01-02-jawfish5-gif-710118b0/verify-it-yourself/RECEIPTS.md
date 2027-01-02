# Verification receipts

Command, from the package folder, on a clean copy:

```sh
sh verify-it-yourself/run_checks.sh
```

Output (exit 0). Paths of the temporary directory used for compiled programs and fresh witnesses are replaced by `TEMPDIR`.

```text
== 1. Integrity: SHA256SUMS and pinned hashes
sha256sum -c SHA256SUMS: all 27 listed files OK
== 2. s = 7 validation witnesses, checked by verify_ooa.py
verify-it-yourself/witnesses/witness_s7_prover1.txt: b=3 T=2 m=6 s=7 k=5: selections checked=266, dependent=0
verify-it-yourself/witnesses/witness_s7_prover1.txt: dual: nonzero vectors of RT weight <= 5 checked=19712, dual words among them=0
verify-it-yourself/witnesses/witness_s7_prover1.txt: PASS
verify-it-yourself/witnesses/witness_s7_prover3.txt: b=3 T=2 m=6 s=7 k=5: selections checked=266, dependent=0
verify-it-yourself/witnesses/witness_s7_prover3.txt: dual: nonzero vectors of RT weight <= 5 checked=19712, dual words among them=0
verify-it-yourself/witnesses/witness_s7_prover3.txt: PASS
negative control (first entry of the s = 7 witness set to 0): REJECTED (as required)
== 3. Compile provers 1 and 3
compiled prover 1 and prover 3
== 4. Rerun all three provers at s = 7 (control: a linear OOA of strength 5 exists)
FOUND (Case A) s=7 in 0.05s, nodes=2180, saved to TEMPDIR/p1_s7.txt
prover 1 s=7: FOUND (exit 0) OK
FOUND Case A s=7 at orbit 0 in 1.83s nodes=4849
prover 2 s=7: FOUND (exit 0) OK
FOUND DUAL [(7, 2), 8, >=6]_3 code in 0.09s, nodes=6065, G saved to TEMPDIR/p3_s7.txt
prover 3 s=7: FOUND (exit 0) OK
fresh s = 7 witness p1_s7.txt: verify_ooa.py PASS
fresh s = 7 witness p3_s7.txt: verify_ooa.py PASS
== 5. Rerun all three provers at s = 8 (the claim: no linear OOA(3^6, 8, F_3, 2, 5))
[Case B] s=8: 251 rank-<=5 candidates after B0,B1,B2B
[Case B] done in 0.013s, nodes=2167, found=0
PROVEN INFEASIBLE: no linear OOA(3^6, 8, F_3, 2, 5) exists! elapsed=0.15s, nodes=52954
prover 1 s=8: PROVEN INFEASIBLE (exit 1, nodes=52954) OK
[Py Case B] s=8: cands=251, exhausted in 0.58s, nodes=2167
[Py Case A] VA=14364, 11 orbits (NO orb>=r filter, NO H_r reduction!)
PROVEN INFEASIBLE (Python independent): no linear OOA(3^6, 8, F_3, 2, 5) exists! elapsed=243.22s, nodes=597647
prover 2 s=8: PROVEN INFEASIBLE (exit 1, nodes=597647) OK
[Dual Case B] s=8: cands=251, done in 0.030s, nodes=2167, found=0
PROVEN INFEASIBLE (Dual Prover #3): no [(8, 2), 10, >=6]_3 code exists! elapsed=5.17s, nodes=597647
prover 3 s=8: PROVEN INFEASIBLE (exit 1, nodes=597647) OK
== 6. Rerun all three provers at s = 9 (control: infeasible, consistent with MinT t = 2)
PROVEN INFEASIBLE: no linear OOA(3^6, 9, F_3, 2, 5) exists! elapsed=0.14s, nodes=50278
prover 1 s=9: PROVEN INFEASIBLE (exit 1, nodes=50278) OK
PROVEN INFEASIBLE (Python independent): no linear OOA(3^6, 9, F_3, 2, 5) exists! elapsed=236.41s, nodes=576184
prover 2 s=9: PROVEN INFEASIBLE (exit 1, nodes=576184) OK
PROVEN INFEASIBLE (Dual Prover #3): no [(9, 2), 12, >=6]_3 code exists! elapsed=5.19s, nodes=576184
prover 3 s=9: PROVEN INFEASIBLE (exit 1, nodes=576184) OK
== 7. Depth reduction
If a linear OOA(3^6, 8, F_3, T, 5) existed for T = 3 or T = 4, keeping the first 2 columns of each block would give a linear OOA(3^6, 8, F_3, 2, 5) (how-we-built-it/PROOF.md, section 8).
Section 5 found none, so none exists for T = 3 or T = 4 either.
== 8. Result
PASS
```
