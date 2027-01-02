context: stress-test criterion review, recorded before packaging

# CRITERION check: mint-linear-ooa-depth-2-to-8, partial win p1

How this check was run: during the stress-test stage, by the same assistant that prepared the claim. It was not run by a separately spawned, isolated skeptic.

Partial win p1, quoted from the target: "A raised lower bound: a re-runnable exhaustive proof (two independent programs that agree, or a DRAT proof checked with drat-trim) that no linear OOA(b^m, s, F_b, T, k) exists for k = m minus MinT's live linear lower bound on t, for some depth 2 <= T <= 8 gap cell with k > T, so the linear bound on t rises by one. It counts only if no paper or preprint already proves that bound (check the RT-metric literature since 2008, e.g. Wang, Li and Heng, IEEE Trans. Inf. Theory 71 (2025) 6844-6856)."

- Depth T = 2 is between 2 and 8.
- The cell is a gap cell: constructive linear t = 2, linear lower bound t = 1.
- k = 6 - 1 = 5, and k = 5 > T = 2.
- Three exhaustive programs agree that no linear OOA(3^6, 8, F_3, 2, 5) exists, so the linear bound on t rises by one, from 1 to 2.
- The literature condition has the paywall caveat recorded in the novelty check.
- Depth reduction extends the result to T = 3 and T = 4, where k = 5 > T.

confirmed_scope: Three exhaustive programs agree that no linear OOA(3^6, 8, F_3, 2, 5) exists: prover 1 (primal flags, orbit-reduced C++), prover 2 (primal flags, pure Python, without the orbit-index and stabilizer reductions) and prover 3 (dual NRT formulation). This raises the MinT linear lower bound on t at (b=3, T=2, m=6, s=8) from 1 to 2, and with MinT's constructive linear t = 2 the value is exact, t = 2. By dropping the trailing columns of each block, the same nonexistence closes (b=3, T=3, m=6, s=8) and (b=3, T=4, m=6, s=8), where the linear lower bound on t likewise rises from 1 to 2 and t = 2 is exact.

pass: true
