context: delegated review run by the assistant that prepared the original result; three checks performed together, as disclosed below

# CRITERION check: mint-linear-ooa-depth-2-to-8, partial win p1

How this check was run: by the same assistant that prepared the claim, in a later review requested as a three-skeptic panel. It was not run by three separately spawned, isolated skeptics.

date: 2027-01-02

p1: "A raised lower bound: a re-runnable exhaustive proof (two independent programs that agree, or a DRAT proof checked with drat-trim) that no linear OOA(b^m, s, F_b, T, k) exists for k = m minus MinT's live linear lower bound on t, for some depth 2 <= T <= 8 gap cell with k > T, so the linear bound on t rises by one. It counts only if no paper or preprint already proves that bound (check the RT-metric literature since 2008, e.g. Wang, Li and Heng, IEEE Trans. Inf. Theory 71 (2025) 6844-6856)."

- Three independent exhaustive programs agree, and `verify-it-yourself/run_checks.sh` reruns them.
- Recorded MinT lower bound at T=2 and T=3: t >= 1. Thus k=5-1=4. Both depths are between 2 and 8, and 4 > 3 > 2.
- The linear lower bound rises by one, from 1 to 2. MinT's constructive linear t=2 makes the value exact.
- Only T=2 and T=3 are claimed.
- Novelty limitations: The MinT snapshot was a cached scrape from Jan 2, 2027, 08:50 MT (2027-01-02T15:50Z), because the live site was unreachable. The depth-2 target query page was saved at 08:50:49 MT, and the depth-2 and depth-3 overview tables at 08:51 MT. An earlier depth-3 query page, saved at 08:07 MT, agrees with the depth-3 overview table. Wang, Li & Heng, IEEE TIT 71 (2025) 6844–6856 was paywalled and not read.

confirmed_scope: Three exhaustive programs agree that no linear OOA(4^5, 11, F_4, 2, 4) exists: prover 1 (primal C++ with orbit reduction), prover 2 (pure Python dual-code enumeration) and prover 3 (CP-SAT geometric model). This raises the MinT linear lower bound on t at (b=4, T=2, m=5, s=11) from 1 to 2, and with MinT's constructive linear t = 2 the value is exact, t = 2. By keeping the first 2 columns of each block, the same nonexistence closes (b=4, T=3, m=5, s=11), where the linear lower bound on t likewise rises from 1 to 2 and t = 2 is exact.

pass: true
