# RECEIPTS.md: real output of sh verify-it-yourself/run_checks.sh

Run from the package folder, 2026-12-21T15:07:50Z (UTC).

```
== 1. sha256sum -c SHA256SUMS
SHA256SUMS: all OK
== 2. verify_code.py
PASS: 57 distinct 4-subspaces in F_2^8, all 1596 pairs have dim(U∩V)=1
PASS: 76 distinct 5-subspaces in F_2^10, all 2850 pairs have dim(U∩V)=1
PASS: 40 distinct 4-subspaces in F_2^8, all 780 pairs have dim(U∩V)=1
PASS: 32 distinct 4-subspaces in F_2^8, all 496 pairs have dim(U∩V)=1
== 3. independent_check.py
INDEPENDENT PASS [object/best_record_57.json]: n=8, k=4, t=1, M=57, pairs=1596, non-sunflower=True, sha256=58a826a34d5232ecd154fecc41afc519c755fd69751a09474e4395b1281f9332
INDEPENDENT PASS [object/p1_record_76.json]: n=10, k=5, t=1, M=76, pairs=2850, non-sunflower=True, sha256=f5fcd20620cc4b4d301722cdb55d31827a6324d2ed9c21885d7c3fee55db23aa
INDEPENDENT PASS [how-we-built-it/controls/best_code_40.json]: n=8, k=4, t=1, M=40, pairs=780, non-sunflower=True, sha256=4312450cad7764c76fc1a31718dd32b6937cf9ef7a2133d8217cee4b21630b69
INDEPENDENT PASS [how-we-built-it/controls/kurz_lifted_32.json]: n=8, k=4, t=1, M=32, pairs=496, non-sunflower=True, sha256=b7d60b5e4f6cf8308ee40384610e98ed4532dac1c2a5da46f6c95cfc911b5b46
INDEPENDENT CHECK PASS
== 4. maximality of the 57-member code
enumerated 4-subspaces of F_2^8: 200787
4-subspaces outside the code compatible with all 57 members: 0
MAXIMALITY PASS
== 5. negative controls (corrupted copies must be rejected)
negative controls: corrupted copies rejected by both checkers
== 6. rebuild the search programs and reproduce both objects
rebuilt best_record_57.json equals object/best_record_57.json as a set of subspaces: True
rebuilt p1_record_76.json equals object/p1_record_76.json as a set of subspaces: True
PASS
```
