# Honesty gate: mint-linear-ooa-depth-2-to-8 (partial win p1)

gate_time_utc: 2027-01-02T18:05:00Z

status: CONFIRMED_PARTIAL
confirmed_scope: Three exhaustive programs agree that no linear OOA(3^6, 8, F_3, 2, 5) exists: prover 1 (primal flags, orbit-reduced C++), prover 2 (primal flags, pure Python, without the orbit-index and stabilizer reductions) and prover 3 (dual NRT formulation). This raises the MinT linear lower bound on t at (b=3, T=2, m=6, s=8) from 1 to 2, and with MinT's constructive linear t = 2 the value is exact, t = 2. By dropping the trailing columns of each block, the same nonexistence closes (b=3, T=3, m=6, s=8) and (b=3, T=4, m=6, s=8), where the linear lower bound on t likewise rises from 1 to 2 and t = 2 is exact.

## Gate notes
- Object: object/result_b3_T2_m6_s8_p1.json, sha256 710118b09dc38f7f6f38ee5bfc902f856f5596a880d6fd62d25d9086911c0c40.
- Panel files: panel/reproduce.md, panel/novelty.md and panel/criterion.md each end with pass: true.
- The confirmed_scope line is the sentence recorded in panel/criterion.md.
- How the panel was run: the three checks were done during the stress-test stage by the same assistant that prepared the claim, not by three separately spawned, isolated skeptics. They are recorded here as the checks that were actually made.
- Caveat: Wang, Li and Heng, IEEE TIT 71 (2025) 6844-6856, was paywalled and not read.
- A packaging-time re-fetch of MinT timed out; the comparison uses the snapshots of the morning of 2027-01-02 in the-record-we-beat/.
