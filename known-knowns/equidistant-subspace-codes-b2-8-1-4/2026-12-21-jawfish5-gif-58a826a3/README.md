# Equidistant subspace codes: B_2(8, 1; 4) >= 57 (beats 40 by +17), and p1: B_2(10, 1; 5) >= 76 (beats 64 by +12)

## What

Claimed scope (also recorded as confirmed_scope in panel/gate.md, which is still unpanelled):

> Main target: an explicit set of 57 distinct 4-dimensional subspaces of F_2^8 in which every pair of distinct members intersects in a subspace of dimension exactly 1, so B_2(8, 1; 4) >= 57, strictly above the standing lower bound 40 in Kurz, arXiv:2112.11766v3 (20 Dec 2025), Section 12. Partial win p1: an explicit set of 76 distinct 5-dimensional subspaces of F_2^10 in which every pair of distinct members intersects in a subspace of dimension exactly 1, so B_2(10, 1; 5) >= 76, strictly above the standing lower bound 64 noted in the same section. Both sets pass two independently written GF(2) checkers. At the prior-art check of 2026-12-21T15:05:14Z, arXiv:2112.11766 was still at v3 and V3R1T4S had no pull request or known-knowns entry for equidistant-subspace-codes-b2-8-1-4.

B_q(n, t; k) is the largest number of k-dimensional subspaces of F_q^n whose pairwise intersections all have dimension exactly t.

- Main object: object/best_record_57.json (57 generator matrices, each 4 x 8 over F_2; sha256 58a826a34d5232ecd154fecc41afc519c755fd69751a09474e4395b1281f9332).
- p1 object: object/p1_record_76.json (76 generator matrices, each 5 x 10 over F_2; sha256 f5fcd20620cc4b4d301722cdb55d31827a6324d2ed9c21885d7c3fee55db23aa).

Both codes are non-sunflowers: no nonzero vector lies in every member. The 57-member code is invariant under a cyclic group of order 7 acting on F_2^8 = F_(2^3) + (F_(2^3))* + F_2^2 by the dual pair of primitive cubics x^3 + x + 1 and x^3 + x^2 + 1; it splits as 1 + 7 + 7 x 7 orbits. The 76-member code comes from the analogous construction on F_2^10 = F_(2^4) + (F_(2^4))* + F_2^2 under C_15 : C_4 and splits as 1 + 15 + 60.

Why it matters: subspace codes are the codewords of random linear network coding, where packets are mixed at intermediate routers, and they also appear in distributed storage; equidistant codes keep every pair of codewords at the same subspace distance, which makes error behaviour uniform across the code.

## Check it yourself

From this folder:

    sh verify-it-yourself/run_checks.sh

Expected last line: PASS. A few seconds on a laptop (sh, python3, sha256sum; gcc only for the optional rebuild step). It checks SHA256SUMS, verifies both objects and two positive controls with two independently written GF(2) checkers, checks that the main object is maximal (no further 4-subspace of F_2^8 can be added), runs negative controls, and rebuilds the search programs to reproduce the 57-member code. See RUN_IT_YOURSELF.md and verify-it-yourself/RECEIPTS.md.

## Compared to

| table | cell | table value | this package | fetched (UTC) |
|---|---|---|---|---|
| Kurz, arXiv:2112.11766v3, Section 12 | B_2(8, 1; 4) lower bound | 40 | 57 | 2026-12-21T15:05:15Z |
| Kurz, arXiv:2112.11766v3, Section 12 | B_2(10, 1; 5) lower bound (p1) | 64 | 76 | 2026-12-21T15:05:15Z |
| V3R1T4S PRs and known-knowns | equidistant-subspace-codes-b2-8-1-4 | no PR and no known-knowns entry | this claim | 2026-12-21T15:05:16Z |

URLs: https://arxiv.org/abs/2112.11766 , https://arxiv.org/html/2112.11766 . Fetch record: the-record-we-beat/TABLE_SNAPSHOT.md. The bank page cites "Section 9.1"; in v3 the equidistant section is Section 12 (numbered 9.1 in an earlier version's scheme), and it contains the bounds 40 and 64.

Against the V3R1T4S success rule: the main criterion asks for M >= 41 four-dimensional subspaces of F_2^8 with every pair meeting in dimension exactly 1, strictly more than 40 and more than any newer published value. Partial win p1 asks for at least 65 five-dimensional subspaces of F_2^10 with the same property. Partial win p2 (an upper-bound certificate below 210) is not claimed.

## Not claimed

- No exact value of B_2(8, 1; 4) and no upper bound. The 57-member code is maximal (nothing can be added to it), which does not rule out a larger code elsewhere.
- Partial win p2 is not claimed.
- The three-skeptic panel required by V3R1T4S for a CONFIRMED status has not been run; panel/gate.md records the claim as PROMISING (single-context, unpanelled).
- The kit prefers one object or table cell per package; this package bundles the main target and p1 because the user asked for both in one submission.

## Credits

- Credit: jawfish5-gif, with AI assistance from Grok Bot (Newton).
- Sascha Kurz, Constructions and bounds for subspace codes, arXiv:2112.11766v3 (20 Dec 2025), Section 12: https://arxiv.org/abs/2112.11766
- Nigel Boston, Spaces of constant rank matrices over GF(2), cited by Kurz as the source of the lifted 32 and 64 bounds.
- T. Etzion and N. Raviv, Equidistant codes in the Grassmannian, Discrete Applied Mathematics (the sunflower threshold giving B_2(8, 1; 4) <= 210).
- V3R1T4S kit (target bank, panel protocol, checker gate): https://github.com/elder-plinius/V3R1T4S

## AI disclosure

This claim, its search programs, checkers and text were produced with AI assistance by Grok Bot (Newton), working for the contributor credited as jawfish5-gif.
