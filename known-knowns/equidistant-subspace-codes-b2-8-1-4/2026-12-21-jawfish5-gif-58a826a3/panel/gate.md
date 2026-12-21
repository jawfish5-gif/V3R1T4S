# Honesty gate (main session): equidistant-subspace-codes-b2-8-1-4

Panel: NOT RUN. No three-skeptic panel (reproduce, novelty, criterion) in fresh contexts has reviewed this claim, so it cannot be CONFIRMED under the V3R1T4S contract. This file is a self-review by the single context that produced the claim.

Self-review checks:
- Reproduction: object/best_record_57.json has 57 distinct rank-4 matrices of size 4 x 8, and all 1596 pairs have dim(U cap V) = 1. object/p1_record_76.json has 76 distinct rank-5 matrices of size 5 x 10, and all 2850 pairs have dim(U cap V) = 1. Both results are confirmed by verify-it-yourself/verify_code.py (bit-packed elimination plus span intersection) and by verify-it-yourself/independent_check.py (explicit 0/1 matrix elimination plus vector-set intersection). Positive controls: Kurz's lifted 32-member code and a reproduced 40-member code both pass.
- Maximality: no 4-subspace of the 200787 members of Gr_2(8, 4) outside the 57 can be added to the main object. This says nothing about larger codes elsewhere.
- Novelty: at 2026-12-21T15:05:14Z arXiv:2112.11766 was at v3 (20 Dec 2025) with B_2(8, 1; 4) >= 40 and B_2(10, 1; 5) >= 64, and V3R1T4S had no pull request or known-knowns entry for this target (the-record-we-beat/TABLE_SNAPSHOT.md). An arXiv search for "equidistant subspace" returned only papers from 2014 and 2015. Boston's paper was not re-read directly; Kurz reports its bounds as 32 and 64.
- Criterion: main criterion met (57 > 40). Partial win p1 met (76 >= 65). p2 not claimed.
- Scope: the main target and p1 are bundled in one package; the kit prefers one cell per package.

status: PROMISING (single-context, unpanelled)
confirmed_scope: Main target: an explicit set of 57 distinct 4-dimensional subspaces of F_2^8 in which every pair of distinct members intersects in a subspace of dimension exactly 1, so B_2(8, 1; 4) >= 57, strictly above the standing lower bound 40 in Kurz, arXiv:2112.11766v3 (20 Dec 2025), Section 12. Partial win p1: an explicit set of 76 distinct 5-dimensional subspaces of F_2^10 in which every pair of distinct members intersects in a subspace of dimension exactly 1, so B_2(10, 1; 5) >= 76, strictly above the standing lower bound 64 noted in the same section. Both sets pass two independently written GF(2) checkers. At the prior-art check of 2026-12-21T15:05:14Z, arXiv:2112.11766 was still at v3 and V3R1T4S had no pull request or known-knowns entry for equidistant-subspace-codes-b2-8-1-4.
