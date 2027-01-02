# Weighted stones-and-bones tilings of benzels: A364418(18), A364438(18), A364418(19) (partial win p1)

- Target: `benzel-stones-and-bones-next-terms` (`known-unknowns/graphs-games-automata/benzel-stones-and-bones-next-terms.md`)
- Submission id: `2027-01-02-jawfish5-gif-6c87cddf`
- Author: jawfish5-gif, with AI assistance from Grok Bot (Newton)
- Status: **CONFIRMED_PARTIAL** (partial win p1). All skeptic checks were run by the same assistant that prepared the claim, not by three separately spawned, isolated skeptics.

## What
confirmed_scope: Two independently written exact frontier-DP programs agree without overflow on A364418(18) = 293386208657897976437408350505472187184430540255673411771426017490479990060, A364438(18) = 865754551936830269541157542428611867049743092895660923070794028370837273010, and A364418(19) = 177572869191375382819313571661780797867233809828512815591490055411099478000393840220, and both programs reproduce every published term of A364418 and A364438 (n = 3..17), A364416 (n = 3..19), and A364417 (n = 3..18).

| term | benzel | exact value | A runtime (s) | B runtime (s) | mod 16 |
|---|---|---|---|---|---|
| A364418(18) | (18,32) | 293386208657897976437408350505472187184430540255673411771426017490479990060 | 82.417 | 150.139 | 12 |
| A364438(18) | (18,33) | 865754551936830269541157542428611867049743092895660923070794028370837273010 | 236.854 | 403.316 | 2 |
| A364418(19) | (19,34) | 177572869191375382819313571661780797867233809828512815591490055411099478000393840220 | 292.996 | 558.879 | 12 |

Partial win p1 asks for the next term of A364418 (n = 18) or A364438 (n = 18), the stone-weight-3 sums, with the code reproducing all published terms of both, under the two-run rule. Both n = 18 terms meet this; A364418(19) is included as a further term. The three related terms are submitted together in one package, with one INDEX.csv row listing all three.

## Validation against published terms
Both programs agree with each other and with OEIS on every published term reproduced:

| sequence | published range | reproduced by Program A | reproduced by Program B |
|---|---|---|---|
| A364416 | n=3..20 | n=3..19 | n=3..19 |
| A364417 | n=3..19 | n=3..18 | n=3..18 |
| A364418 | n=3..17 | n=3..17 (all) | n=3..17 (all) |
| A364438 | n=3..17 | n=3..17 (all) | n=3..17 (all) |

A364416(20) and A364417(19) were not reproduced because of memory limits. PR #903 (A364417(20) = 225354012176304818) was neither confirmed nor contradicted.

## Modulo 16
The check uses Propp's reported mod-16 patterns in arXiv:2206.06472v5. For A364418, starting at n=5, the pattern is 4, 4, 12, 12, 4, 12, 12, 4. For A364438, starting at n=4, it is 14, 6, 10, 2, 6, 14, 2, 10. Equivalently, each new term below matches the published value eight indices earlier.

| term | computed mod 16 | reference |
|---|---|---|
| A364418(18) | 12 | A364418(10) = 12 mod 16 |
| A364438(18) | 2 | A364438(10) = 2 mod 16 |
| A364418(19) | 12 | A364418(11) = 12 mod 16 |

These congruences are consistency checks, not additional proofs of the values.

## Check it yourself
From this folder:
```sh
sh verify-it-yourself/run_checks.sh
```

Expected last line: `PASS`. Rough laptop time: under one minute. The script checks hashes and INDEX.csv, compares all saved outputs, checks the mod-16 values, runs an independent Python exact-cover count for n=3..5, and compiles and reruns both C++ programs for n=3..10. It does not recompute the new terms; commands for that are in `RUN_IT_YOURSELF.md`. Real output is in `verify-it-yourself/RECEIPTS.md`.

## Compared to
| source | cell | value | URL | fetched (UTC) |
|---|---|---|---|---|
| OEIS A364418 b-file | A364418(18) | absent; last term n=17 | https://oeis.org/A364418/b364418.txt | 2027-01-02T19:18:49Z |
| OEIS A364438 b-file | A364438(18) | absent; last term n=17 | https://oeis.org/A364438/b364438.txt | 2027-01-02T19:18:50Z |
| OEIS A364418 b-file | A364418(19) | absent; last term n=17 | https://oeis.org/A364418/b364418.txt | 2027-01-02T19:18:49Z |

## Not claimed
- No full win: A364416(21) and A364417(20) are not claimed. No p2 win is claimed.
- A364416(20) and A364417(19) were not reproduced because of memory limits.
- PR #903 (A364417(20) = 225354012176304818) was neither confirmed nor contradicted. That PR concerns a different sequence.
- No closed formula, and no proof of 2-adic continuity.
- This is an exact computer enumeration, not a formal certificate.

## Credits
- James Propp, Trimer covers in the triangular grid: twenty mostly open problems, https://arxiv.org/abs/2206.06472v5, and the OEIS entries https://oeis.org/A364416, https://oeis.org/A364417, https://oeis.org/A364418, https://oeis.org/A364438.
- OEIS Foundation, https://oeis.org.
- CharanRayudu, earlier claim PR #903, https://github.com/elder-plinius/V3R1T4S/pull/903.
- Contributor: jawfish5-gif, with AI assistance from Grok Bot (Newton)
