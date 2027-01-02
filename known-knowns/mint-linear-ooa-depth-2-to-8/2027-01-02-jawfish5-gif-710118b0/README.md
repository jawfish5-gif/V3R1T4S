# MinT linear OOA: no linear OOA(3^6, 8, F_3, 2, 5); t = 2 exact at (b=3, T=2, m=6, s=8) (partial win p1)

- Target: `mint-linear-ooa-depth-2-to-8` (`known-unknowns/record-tables/mint-linear-ooa-depth-2-to-8.md`)
- Submission id: `2027-01-02-jawfish5-gif-710118b0`
- Author: jawfish5-gif, with AI assistance from Grok Bot (Newton)
- Status: **CONFIRMED_PARTIAL** (partial win p1). See `panel/` and the note on how the panel checks were run.

## What
> confirmed_scope: Three exhaustive programs agree that no linear OOA(3^6, 8, F_3, 2, 5) exists: prover 1 (primal flags, orbit-reduced C++), prover 2 (primal flags, pure Python, without the orbit-index and stabilizer reductions) and prover 3 (dual NRT formulation). This raises the MinT linear lower bound on t at (b=3, T=2, m=6, s=8) from 1 to 2, and with MinT's constructive linear t = 2 the value is exact, t = 2. By dropping the trailing columns of each block, the same nonexistence closes (b=3, T=3, m=6, s=8) and (b=3, T=4, m=6, s=8), where the linear lower bound on t likewise rises from 1 to 2 and t = 2 is exact.

Partial win p1 asks for a re-runnable exhaustive proof that no linear OOA(b^m, s, F_b, T, k) exists for k = m minus MinT's live linear lower bound on t, in a depth 2 <= T <= 8 gap cell with k > T, so that the linear bound on t rises by one.

Here b = 3, T = 2, m = 6, s = 8. MinT's live linear lower bound on t is 1, so k = 6 - 1 = 5, and k = 5 > T = 2. The three programs prove that no such array of strength 5 exists, so the linear lower bound on t rises from 1 to 2. MinT's constructive linear entry is t = 2, so t = 2 is exact and the exact strength is k = 4.

Dually, the claim says that no linear [(8, 2), 10, 6]-NRT code over F_3 exists.

The depth-reduction lemma in `how-we-built-it/PROOF.md` (section 8) says that a linear OOA of strength 5 at depth T >= 2 would give one at depth 2 by keeping the first 2 columns of each block. So the same nonexistence also raises the linear lower bound on t from 1 to 2, with exact t = 2, at (b=3, T=3, m=6, s=8) and (b=3, T=4, m=6, s=8). In both cells k = 5 > T.

The symmetry reduction (flags, Case A and Case B normal forms, the 11 orbits) is written out in `how-we-built-it/PROOF.md`.

### Note on the panel
The reproduce, novelty and criterion checks in `panel/` were run during the stress-test stage of this work by the same assistant that prepared the claim. They were not run by three separately spawned, isolated skeptics. The files record what was checked and the result of each check. Maintainers may wish to repeat the panel independently.

## Check it yourself
From this folder, in a fresh shell (needs `sh`, coreutils, `python3` with only the standard library, and `g++` with C++17 support):
```sh
sh verify-it-yourself/run_checks.sh
```
Expected last line: `PASS`. Rough laptop time: about 7 to 8 minutes, mostly the pure-Python prover 2 at s = 8 and at s = 9 (about 3.5 minutes each). The script checks `SHA256SUMS` and pinned hashes, checks the content of `object/result_b3_T2_m6_s8_p1.json`, checks the two s = 7 witnesses with `verify_ooa.py` and checks that a corrupted witness is rejected, compiles provers 1 and 3, and reruns all three provers at s = 7 (all FOUND, witnesses verified), s = 8 (all PROVEN INFEASIBLE) and s = 9 (all PROVEN INFEASIBLE). If an integrity or content check fails, it prints `FAIL` and exits before the reruns. Real output is in `verify-it-yourself/RECEIPTS.md`.

## Compared to
| source | cell | value | URL |
|---|---|---|---|
| MinT query page, base 3, depth 2 | (b=3, T=2, m=6, s=8) | constructive linear t = 2, linear lower bound t = 1 | http://mint.sbg.ac.at/query.php?i=x&b=3&s=8&m=6&p=smt&de=2 |
| MinT query page, base 3, depth 3 | (b=3, T=3, m=6, s=8) | constructive linear t = 2, linear lower bound t = 1 | http://mint.sbg.ac.at/query.php?i=x&b=3&s=8&m=6&p=smt&de=3 |
| MinT query page, base 3, depth 4 | (b=3, T=4, m=6, s=8) | constructive linear t = 2, linear lower bound t = 1 | http://mint.sbg.ac.at/query.php?i=x&b=3&s=8&m=6&p=smt&de=4 |
| this package | (b=3, T=2, m=6, s=8), and by depth reduction T=3 and T=4 | linear lower bound t = 2, exact t = 2 | object/result_b3_T2_m6_s8_p1.json |

The depth-2 query page was fetched on 2027-01-02T15:50:48Z, the depth-3 page on 2027-01-02T15:50:51Z, and the depth-4 page on 2027-01-02T15:07:02Z. A re-fetch at packaging time (2027-01-02T18:00:19Z) timed out with no response, so the comparison uses the snapshots saved that morning. Their URLs, fetch times and SHA-256 hashes are recorded in `the-record-we-beat/record.md`; the pages themselves are not included. The MinT database footer reads "Last update to the database: 2024-09-05".

## Not claimed
- No explicit linear OOA that beats a MinT constructive linear strength (the full win of this target).
- No claim for depths T >= 5 at (b, m, s) = (3, 6, 8): there k = 5 <= T, the digital-net regime, which this target excludes.
- No claim for any other base, dimension or number of blocks.
- No claim about arbitrary (not necessarily linear) OOAs, and no partial win p2 certificate.
- No claim that the paywalled paper of Wang, Li and Heng (IEEE TIT 71 (2025) 6844-6856) was read. It was not; see `how-we-built-it/NOVELTY.md`.

## Credits
- Rudolf Schurer and Wolfgang Ch. Schmid, MinT, the database of optimal net, code, OA and OOA parameters, University of Salzburg, http://mint.sbg.ac.at/ (database 2024-09-05).
- M. Yu. Rosenbloom and M. A. Tsfasman, "Codes for the m-metric", Problems of Information Transmission 33 (1997) 45-52.
- The contributor of pull request 1050, whose package for this target (cell (b=3, T=2, m=8, s=8)) was used as a layout reference.
- Protocol: V3R1T4S, https://github.com/elder-plinius/V3R1T4S.
- Author: jawfish5-gif, with AI assistance from Grok Bot (Newton).
