# How we found it

Contributor text, unverified.

The brief was partial win p1 of the V3R1T4S target mint-linear-ooa-depth-2-to-8: an exhaustive proof that no linear OOA of strength k = m minus MinT's linear lower bound on t exists in a depth 2 to 8 gap cell with k > T, raising that lower bound by one.

The MinT base-3 depth-2 table was scanned for gap cells, and (m, s) = (6, 8) was the smallest cell over F_3 with constructive linear t = 2 and linear lower bound t = 1. There k = 5 > T = 2. A direct randomized search did not find a strength-5 array, which suggested that none exists, but it could not prove it.

The proof came from an exact depth-first search over blocks, keeping for every vector the least left-justified selection cost that reaches it, as suggested on the target page. Without symmetry the search was too large, so each depth-2 block was reduced to its flag, and the blocks were split into Case A (some three blocks span rank 6) and Case B (every three blocks span rank 5). In Case A the stabilizer of the normal form, of order 10368, splits the 14364 compatible flags for the fourth block into 11 orbits, and a stabilizer reduction and an orbit ordering cut the search further. In Case B a normal form leaves 251 candidate flags. The details are in `how-we-built-it/PROOF.md`.

A second program, in pure Python, repeats the primal search with the 11 orbits but without the two extra reductions of the first program. A third program searches the dual NRT code directly. All three found a strength-5 array at s = 7, and the witnesses pass `verify_ooa.py`. All three exhausted the search at s = 8 without finding one. All three also found none at s = 9, which matches MinT's exact value there.

Because keeping the first 2 columns of each block turns a depth-T array of strength 5 into a depth-2 array of strength 5, the s = 8 result also applies at depths 3 and 4.
