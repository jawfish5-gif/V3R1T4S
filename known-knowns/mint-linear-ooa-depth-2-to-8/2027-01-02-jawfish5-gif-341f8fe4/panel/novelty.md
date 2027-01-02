context: delegated review run by the assistant that prepared the original result; three checks performed together, as disclosed below

# NOVELTY check: mint-linear-ooa-depth-2-to-8, partial win p1

How this check was run: by the same assistant that prepared the claim, in a later review requested as a three-skeptic panel. It was not run by three separately spawned, isolated skeptics.

date: 2027-01-02

PASS, subject to the disclosed limitations below.

The MinT snapshot was a cached scrape from Jan 2, 2027, 08:50 MT (2027-01-02T15:50Z), because the live site was unreachable. The depth-2 target query page was saved at 08:50:49 MT, and the depth-2 and depth-3 overview tables at 08:51 MT. An earlier depth-3 query page, saved at 08:07 MT, agrees with the depth-3 overview table.

### Bounds checked
MinT, b=4, m=5. Strength is k = m - t = 5 - t. The largest s at which MinT shows strength 4 is achievable is s=10, at both depths. At s=11 the gap is open; at s=12 MinT already lists exact t=2.

| s | T=2: MinT t | T=3: MinT t |
|---|---|---|
| 3 | exact 0 | exact 0 |
| 4 | exact 0 | exact 0 |
| 5 | exact 0 | exact 0 |
| 6 | exact 1 | exact 1 |
| 7 | exact 1 | exact 1 |
| 8 | exact 1 | exact 1 |
| 9 | exact 1 | exact 1 |
| 10 | exact 1 | exact 1 |
| 11 | constructive linear 2; lower bound 1 | constructive linear 2; lower bound 1 |
| 12 | exact 2 | exact 2 |
| 13 | exact 2 | exact 2 |
| 14 | exact 2 | exact 2 |
| 15 | exact 2 | exact 2 |

### Prior results checked
- MinT's recorded linear programming bound excludes only strength 5 at s=11 (t >= 1); it does not exclude strength 4.
- The dual of a strength-4 array would be a linear [(11, 2), 17, 5]-NRT code over F_4. The Rosenbloom-Tsfasman Singleton bound allows minimum distance up to 6 for this length and dimension, so it does not exclude distance 5.
- The first columns alone form a parity-check matrix of an [11, 6, >= 5]_4 linear code, and such codes exist (the enumerations find them). Cap results in PG(4,4), including Edel and Bierbrauer's result that 41 is the largest cap in PG(4,4), constrain ordinary orthogonal arrays and do not by themselves exclude a depth-2 extension.
- Geometrically, the obstruction is that projecting the first columns from one of them gives ten points of PG(3,4) whose joining lines cover every point.
- Literature searched: classifications of [11,6,5]_4 codes, caps in PG(3,4) and PG(4,4), work of Bierbrauer and Edel on caps and ordered orthogonal arrays, NRT-code bounds including Trinker's explicit bounds for ordered codes (Discrete Mathematics, 2010), and the paper below. No accessible source found already proves this bound.
- Wang, Li & Heng, IEEE TIT 71 (2025) 6844–6856 was paywalled and not read. Only its abstract was read. The abstract describes upper bounds on the minimum RT distance of linear matrix codes, connecting the RT metric and the Hamming metric. Whether the full paper implies this particular bound is unknown.
- V3R1T4S pull requests and issues searched at packaging time: PR #1050 concerns (b=3, T=2, m=8, s=8), and the separate claim for (b=3, T=2, m=6, s=8) is also over F_3. Neither concerns (b=4, m=5, s=11).

pass: true
