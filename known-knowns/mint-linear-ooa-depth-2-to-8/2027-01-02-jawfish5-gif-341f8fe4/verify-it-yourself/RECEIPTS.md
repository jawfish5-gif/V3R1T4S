# Receipts

Actual output of running the reproduction script from the package folder on 2027-01-02.

```text
integrity: SHA256SUMS and pinned hashes OK
object content: OK
verify-it-yourself/witnesses/witness_s10.txt:
b=4 T=2 m=5 s=10 k=4: selections checked=615, dependent=0
dual: nonzero vectors of RT weight <= 4 checked=69405, dual words among them=0
PASS
verify-it-yourself/witnesses/witness_s10_py.txt:
b=4 T=2 m=5 s=10 k=4: selections checked=615, dependent=0
dual: nonzero vectors of RT weight <= 4 checked=69405, dual words among them=0
PASS
verify-it-yourself/witnesses/witness_s10_cpsat.txt:
b=4 T=2 m=5 s=10 k=4: selections checked=615, dependent=0
dual: nonzero vectors of RT weight <= 4 checked=69405, dual words among them=0
PASS
corrupted witness (flip): REJECTED
corrupted witness (zero column): REJECTED
corrupted witness (duplicate block): REJECTED
compiled prover 1
--- prover 1, s=10, exit=0
[Case U2] s=10: rem_w4=96, u_nodes=4, u_sols=1, found=1, elapsed=0.0001s
FOUND (Case U2) linear OOA(4^5, 10, F_4, 2, 4) saved to <tmp>/p1_s10.txt
fresh s=10 witness, prover 1: verify_ooa.py PASS
--- prover 2, s=10, exit=0
[Dual Py Branch 1 (wt=4)] s=10: nodes=4, codes=1, found=True, elapsed=0.003s
FOUND (Dual Py Branch 1) linear OOA(4^5, 10, F_4, 2, 4)
fresh s=10 witness, prover 2: verify_ooa.py PASS
--- prover 3, s=10, exit=0
[CP-SAT Branch B (wt=4 only)] s=10: status=OPTIMAL, branches=204, conflicts=0, elapsed=0.283s
FOUND (CP-SAT Branch B (wt=4 only)) linear OOA(4^5, 10, F_4, 2, 4) in 0.739s
fresh s=10 witness, prover 3: verify_ooa.py PASS
--- prover 1, s=11, exit=1
[Case U2] s=11: rem_w4=96, u_nodes=9714, u_sols=0, found=0, elapsed=0.0327s
[Case U1] s=11: cands6=120, orbits=3
  orbit 0 (size=30, rem=76): u_sols=72
  orbit 1 (size=60, rem=40): u_sols=16
  orbit 2 (size=30, rem=8): u_sols=0
PROVEN INFEASIBLE (C++ primal): no linear OOA(4^5, 11, F_4, 2, 4) exists!
  total_u_nodes=11685, total_u_sols=88, u_sols_with_all_v_nonempty=0, max_v_per_block=0, elapsed=0.0407s
--- prover 2, s=11, exit=1
[Dual Py Branch 1 (wt=4)] s=11: nodes=9714, codes=0, found=False, elapsed=0.346s
[Dual Py Branch 2 (wt=5, NO S_5, NO Frob)] s=11: nodes=44051, codes=1728, found=False, elapsed=5.243s
PROVEN INFEASIBLE (Dual Py, zero S_5/Frob): no linear OOA(4^5, 11, F_4, 2, 4) exists!
  total_nodes=53765, total_[s,s-5,>=5]_4_codes=1728, max_v_per_block=0, elapsed=5.243s
--- prover 3, s=11, exit=1
[CP-SAT Branch B (wt=4 only)] s=11: status=INFEASIBLE, branches=0, conflicts=0, elapsed=0.163s
[CP-SAT Branch A (wt=5 exists)] s=11: status=INFEASIBLE, branches=35151, conflicts=5578, elapsed=1.860s
PROVEN INFEASIBLE (CP-SAT geometric, zero S_5/Frob): no linear OOA(4^5, 11, F_4, 2, 4) exists! total=2.377s
--- prover 1, s=12, exit=1
[Case U2] s=12: rem_w4=96, u_nodes=7153, u_sols=0, found=0, elapsed=0.0237s
[Case U1] s=12: cands6=120, orbits=3
  orbit 0 (size=30, rem=76): u_sols=0
  orbit 1 (size=60, rem=40): u_sols=0
  orbit 2 (size=30, rem=8): u_sols=0
PROVEN INFEASIBLE (C++ primal): no linear OOA(4^5, 12, F_4, 2, 4) exists!
  total_u_nodes=8486, total_u_sols=0, u_sols_with_all_v_nonempty=0, max_v_per_block=0, elapsed=0.0281s
--- prover 2, s=12, exit=1
[Dual Py Branch 1 (wt=4)] s=12: nodes=7153, codes=0, found=False, elapsed=0.248s
[Dual Py Branch 2 (wt=5, NO S_5, NO Frob)] s=12: nodes=30002, codes=0, found=False, elapsed=1.415s
PROVEN INFEASIBLE (Dual Py, zero S_5/Frob): no linear OOA(4^5, 12, F_4, 2, 4) exists!
  total_nodes=37155, total_[s,s-5,>=5]_4_codes=0, max_v_per_block=0, elapsed=1.415s
--- prover 3, s=12, exit=1
[CP-SAT Branch B (wt=4 only)] s=12: status=INFEASIBLE, branches=0, conflicts=0, elapsed=0.165s
[CP-SAT Branch A (wt=5 exists)] s=12: status=INFEASIBLE, branches=16016, conflicts=2436, elapsed=1.040s
PROVEN INFEASIBLE (CP-SAT geometric, zero S_5/Frob): no linear OOA(4^5, 12, F_4, 2, 4) exists! total=1.596s
Depth reduction: keeping the first 2 columns of each block excludes depth T=3 as well.
PASS
```
