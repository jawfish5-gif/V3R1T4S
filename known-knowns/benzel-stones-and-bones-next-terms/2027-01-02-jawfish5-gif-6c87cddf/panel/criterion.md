context: packaging-time criterion review, recorded before packaging

# CRITERION check: benzels (p1)

How this check was run: All skeptic checks were run by the same assistant that prepared the claim, not by three separately spawned, isolated skeptics.

Partial win p1: "The next term of A364418 (n = 18) or A364438 (n = 18), the stone-weight-3 sums, with the code reproducing all published terms of both, under the same two-run rule."

- A364418(18) and A364438(18) are the next terms of those sequences; A364418(19) follows A364418(18).
- Two independent programs agree exactly on all three terms.
- Both programs reproduce all published terms of A364418 and A364438.
- The p1 rule therefore selects partial win p1. This is not a full win and not p2.
- The target's general skeptic description mentions all published terms of A364416-A364418 and A364438. A364416(20) and A364417(19) were not reproduced because of memory limits.

The check uses Propp's reported mod-16 patterns in arXiv:2206.06472v5. For A364418, starting at n=5, the pattern is 4, 4, 12, 12, 4, 12, 12, 4. For A364438, starting at n=4, it is 14, 6, 10, 2, 6, 14, 2, 10. Equivalently, each new term below matches the published value eight indices earlier.

| term | computed mod 16 | reference |
|---|---|---|
| A364418(18) | 12 | A364418(10) = 12 mod 16 |
| A364438(18) | 2 | A364438(10) = 2 mod 16 |
| A364418(19) | 12 | A364418(11) = 12 mod 16 |

These congruences are consistency checks, not additional proofs of the values.

confirmed_scope: Two independently written exact frontier-DP programs agree without overflow on A364418(18) = 293386208657897976437408350505472187184430540255673411771426017490479990060, A364438(18) = 865754551936830269541157542428611867049743092895660923070794028370837273010, and A364418(19) = 177572869191375382819313571661780797867233809828512815591490055411099478000393840220, and both programs reproduce every published term of A364418 and A364438 (n = 3..17), A364416 (n = 3..19), and A364417 (n = 3..18).

pass: true
