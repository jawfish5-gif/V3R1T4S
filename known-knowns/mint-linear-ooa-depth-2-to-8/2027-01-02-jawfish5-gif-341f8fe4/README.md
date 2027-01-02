# MinT linear OOA: no linear OOA(4^5, 11, F_4, 2, 4); t = 2 exact at (b=4, T=2..3, m=5, s=11) (partial win p1)

- Target: `mint-linear-ooa-depth-2-to-8` (`known-unknowns/record-tables/mint-linear-ooa-depth-2-to-8.md`)
- Submission id: `2027-01-02-jawfish5-gif-341f8fe4`
- Author: jawfish5-gif, with AI assistance from Grok Bot (Newton)
- Status: **CONFIRMED_PARTIAL** (partial win p1). See `panel/` and the note below.

## What
> confirmed_scope: Three exhaustive programs agree that no linear OOA(4^5, 11, F_4, 2, 4) exists: prover 1 (primal C++ with orbit reduction), prover 2 (pure Python dual-code enumeration) and prover 3 (CP-SAT geometric model). This raises the MinT linear lower bound on t at (b=4, T=2, m=5, s=11) from 1 to 2, and with MinT's constructive linear t = 2 the value is exact, t = 2. By keeping the first 2 columns of each block, the same nonexistence closes (b=4, T=3, m=5, s=11), where the linear lower bound on t likewise rises from 1 to 2 and t = 2 is exact.

Here b=4, T=2, m=5, s=11. The recorded MinT linear lower bound on t is 1, so the excluded strength is k=5-1=4, and k=4 > T. At T=3, k=4 > T also holds. Dually, no linear [(11, 2), 17, 5]-NRT code over F_4 exists.

Field model: F_4 = F_2[x]/(x^2+x+1), with 0, 1, 2=w, 3=w^2=w+1. The reductions are proved in `how-we-built-it/PROOF.md`.

### Note on the panel
The three panel checks were run by the same assistant that prepared the claim, not by three separately spawned, isolated skeptics. The third prover was written from scratch without rereading the first two programs during that review. Maintainers may wish to repeat the panel independently.

## Check it yourself
From this folder (needs `sh`, `python3`, C++17 `g++`, and OR-Tools for the third prover):
```sh
sh verify-it-yourself/run_checks.sh
```
Expected last line: `PASS`. Rough laptop time: under one minute. Individual commands, expected outputs and hashes are in `RUN_IT_YOURSELF.md`.

## Compared to
| source | cell | value | URL |
|---|---|---|---|
| MinT query page, base 4, depth 2 | (b=4, T=2, m=5, s=11) | constructive linear t = 2, lower bound t >= 1 | http://mint.sbg.ac.at/query.php?i=x&b=4&s=11&m=5&p=smt&de=2 |
| MinT overview table, base 4, depth 3 | (b=4, T=3, m=5, s=11) | constructive linear t = 2, lower bound t >= 1 | http://mint.sbg.ac.at/query.php?i=x&b=4&s=11&m=5&p=smt&de=3 |
| this package | (b=4, T=2, m=5, s=11), and by depth reduction T=3 | exact linear t = 2 | object/result_b4_T2_m5_s11_p1.json |

The MinT snapshot was a cached scrape from Jan 2, 2027, 08:50 MT (2027-01-02T15:50Z), because the live site was unreachable. The depth-2 target query page was saved at 08:50:49 MT, and the depth-2 and depth-3 overview tables at 08:51 MT. An earlier depth-3 query page, saved at 08:07 MT, agrees with the depth-3 overview table. Details and neighboring cells are in `the-record-we-beat/record.md` and `how-we-built-it/NOVELTY.md`.

## Not claimed
- No explicit linear OOA that beats a MinT constructive linear strength (the full win of this target).
- Only T=2 and T=3 are claimed. Nothing is claimed under this target for T >= 4, where k=4 <= T is the digital-net regime.
- No claim for any other base, dimension or number of blocks.
- No claim about arbitrary (not necessarily linear) OOAs, and no partial win p2 certificate.
- Wang, Li & Heng, IEEE TIT 71 (2025) 6844–6856 was paywalled and not read.

## Credits
- Rudolf Schurer and Wolfgang Ch. Schmid, MinT, University of Salzburg, http://mint.sbg.ac.at/.
- J. Bierbrauer, Y. Edel and W. Ch. Schmid, "Coding-theoretic constructions for (t, m, s)-nets and ordered orthogonal arrays", Journal of Combinatorial Designs 10 (2002) 403-418.
- M. Yu. Rosenbloom and M. A. Tsfasman, "Codes for the m-metric", Problems of Information Transmission 33 (1997) 45-52.
- The contributor of pull request 1050, an earlier package for this target.
- Protocol: V3R1T4S, https://github.com/elder-plinius/V3R1T4S.
- Author: jawfish5-gif, with AI assistance from Grok Bot (Newton).
