# Proof and symmetry reduction

This note explains why the exhaustive searches in this package decide, without loss of generality, whether a linear OOA(3^6, s, F_3, 2, 5) exists, for s = 7, 8, 9. The target case is s = 8.

## 1. Definitions

A linear OOA(3^6, s, F_3, 2, 5) is a 6 x (2s) matrix G over F_3 whose columns are grouped into s consecutive blocks of 2 columns. It has strength at least 5 when, for every left-justified selection (d_1, ..., d_s) with 0 <= d_i <= 2 and d_1 + ... + d_s = 5, the selected columns (the first d_i columns of block i) are linearly independent over F_3.

Write block i as the ordered pair (u_i, v_i) of its two columns. The Euclidean dual of G is a linear NRT code. When G has rank 6, the dual has length 2s and dimension 2s - 6. Strength at least 5 is equivalent to the dual having minimum Rosenbloom-Tsfasman (RT) weight at least 6. Prover 3 works in this dual formulation.

A dependent left-justified selection of size less than 5 extends to a dependent left-justified selection of size 5, because 2s >= 14 columns are available and every added column can be the next unused column of its block. So strength at least 5 also rules out dependent left-justified selections of size below 5.

## 2. Blocks are flags

The left-justified selections that use block i take either its first column u_i (when d_i = 1) or both columns (when d_i = 2). So every condition that involves block i depends only on the line span(u_i) and the plane span(u_i, v_i). Call the pair (span(u_i), span(u_i, v_i)) the flag of block i.

Consequences, each of which preserves every rank that the definition tests:
- Replacing (u_i, v_i) by (a u_i, b u_i + c v_i), with a and c in {1, 2} and b in F_3, does not change the flag.
- Permuting the s blocks does not change the property, because the condition quantifies over all selections.
- Multiplying G on the left by any element of GL(6, 3) does not change any rank.

Each flag is stored by one canonical representative: u is scaled so that its first nonzero coordinate is 1, and v is replaced by the lexicographically smallest vector in {c v + b u : c in {1, 2}, b in F_3}. Two blocks have the same canonical representative exactly when they have the same flag. Every flag has exactly one canonical representative, and the representative satisfies the same conditions as the original block.

If u_i = 0, a selection with d_i = 1 is dependent. If v_i lies in span(u_i), a selection with d_i = 2 is dependent. So every block of a strength-5 array is a genuine flag: u_i is nonzero and v_i is not in span(u_i).

## 3. The cost table

For a set of blocks already chosen, and a vector x in F_3^6, let cost(x) be the smallest total size of a left-justified selection from those blocks whose span contains x, with cost(0) = 0. A new block (u, v) closes a left-justified dependency of size at most 5 exactly when one of these holds:
- some earlier selection of cost c, together with u, is dependent, and c + 1 <= 5, that is, cost(u) <= 4;
- some earlier selection of cost c, together with a nonzero vector w of span(u, v), is dependent, and c + 2 <= 5, that is, cost(w) <= 3.

So (u, v) can be added exactly when cost(u) >= 5 and cost(w) >= 4 for every nonzero w in span(u, v). It is enough to test w = v, v + u and v + 2u, because the other nonzero vectors of the plane are scalar multiples of these, and cost is constant on scalar multiples. Provers 1 and 2 use this test. Prover 3 uses its dual form (section 7).

Two blocks with the same flag give a dependent selection of size 3: take the first column of one and both columns of the other. The cost test therefore rejects a repeated flag, so no separate distinctness condition is needed.

## 4. Ranks of triples

Take any three blocks. The selection that takes both columns of each has size 6. If those six columns have rank at most 4, they are dependent, and dropping one of them leaves a dependent left-justified selection of size 5. So in a strength-5 array, every three blocks span a space of rank 5 or 6.

This gives two exhaustive cases:
- Case A: some three blocks span rank 6.
- Case B: every three blocks span rank 5.

## 5. Case A normal form

Suppose blocks i, j and l span rank 6. Move them to the front as B0, B1, B2. Their six columns form a basis of F_3^6. Apply the element of GL(6, 3) that sends u_0, v_0, u_1, v_1, u_2, v_2 to e_0, e_1, e_2, e_3, e_4, e_5. Then
B0 = (e_0, e_1), B1 = (e_2, e_3), B2 = (e_4, e_5).

The linear maps that preserve these three flags are the block-triangular maps that permute the three coordinate pairs and act on each pair by an invertible matrix of the form [[a, b], [0, c]]. They form the wreath product B_2(F_3) wr S_3, of order 12^3 * 6 = 10368. Call this group G.

After B0, B1 and B2 are fixed, exactly 14364 canonical flags are compatible with them at strength 5. Under G these flags fall into exactly 11 orbits. All three provers compute this independently and agree on 14364 flags and 11 orbits.

Since s >= 7, a further block B3 exists. An element of G maps B3 to the representative of its orbit. So without loss of generality B3 is one of the 11 orbit representatives, and it is enough to search once for each representative.

Two further reductions are used only by prover 1:
- Orbit-index ordering. Number the 11 orbits. If one of B3, ..., B_{s-1} lies in an orbit with a smaller index than the orbit of B3, swap that block with B3 and renormalize by G. So every later block may be assumed to lie in an orbit whose index is at least the index of B3.
- Stabilizer reduction on B4. Let H_r be the stabilizer in G of the chosen representative B3. The group H_r permutes the flags compatible with B0, ..., B3. Since s >= 7, a block B4 exists. Map B4 to the representative of its H_r-orbit. The remaining candidates are listed in H_r-orbit order, and later blocks are taken only from positions at or after B4 in that list.

Provers 2 and 3 use neither the orbit-index ordering nor the stabilizer reduction. For each of the 11 representatives B3 they search all compatible flags for every remaining block. They therefore confirm prover 1 without relying on those two extra reductions.

## 6. Case B normal form

Suppose every three blocks span rank 5, and s >= 3. Fix three blocks B0, B1, B2.

Step 1. The four columns of B0 and B1 are independent. Otherwise the selection with d = 2 on B0 and on B1, extended by one column of B2, would be a dependent left-justified selection of size 5. Apply an element of GL(6, 3) that sends these four columns to e_0, e_1, e_2, e_3. Write W = span(e_0, e_1, e_2, e_3).

Step 2. The first column u_2 of B2 is not in W. Otherwise the selection with d_0 = 2, d_1 = 2 and d_2 = 1, of size 5, would be dependent. So u_2 lies outside W, and an element of GL(6, 3) that fixes e_0, e_1, e_2, e_3 sends u_2 to e_4.

Step 3. The six columns of B0, B1 and B2 have rank 5, and they contain the four independent columns of B0 and B1 together with e_4. So they span W + span(e_4), and the second column v_2 lies in W + span(e_4). Write v_2 = w + a e_4 with w in W. Replacing v_2 by v_2 - a u_2 is a block-triangular change and does not change the flag. So v_2 may be taken in W.

Step 4. Write v_2 = a_0 e_0 + a_1 e_1 + a_2 e_2 + a_3 e_3. The selection with d_0 = 1, d_1 = 2, d_2 = 2 has size 5 and consists of e_0, e_2, e_3, e_4, v_2. It is dependent exactly when a_1 = 0, so a_1 != 0. The selection with d_0 = 2, d_1 = 1, d_2 = 2 consists of e_0, e_1, e_2, e_4, v_2 and is dependent exactly when a_3 = 0, so a_3 != 0.

Step 5. Define a linear map A by A e_0 = e_0, A e_2 = e_2, A e_4 = e_4, A e_5 = e_5, and
A e_1 = a_1^{-1} (e_1 - a_0 e_0), A e_3 = a_3^{-1} (e_3 - a_2 e_2).
The coefficient of e_1 in A e_1 is nonzero, and the coefficient of e_3 in A e_3 is nonzero, so A is invertible. Then:
- A e_0 = e_0 and A e_1 lies in span(e_0, e_1) with a nonzero e_1 component, so the flag of B0, namely (span(e_0), span(e_0, e_1)), is preserved.
- Likewise the flag of B1, namely (span(e_2), span(e_2, e_3)), is preserved.
- A u_2 = e_4, and A v_2 = a_0 e_0 + a_1 A e_1 + a_2 e_2 + a_3 A e_3 = e_1 + e_3.

Therefore in Case B we may assume
B0 = (e_0, e_1), B1 = (e_2, e_3), B2 = (e_4, e_1 + e_3).

Every later block B_j must satisfy rank(B0, B1, B_j) = 5, rank(B0, B2, B_j) = 5 and rank(B1, B2, B_j) = 5, because every triple has rank 5. All three provers restrict the candidates for the remaining blocks to the flags that are compatible with B0, B1, B2 and meet these three rank conditions. There are exactly 251 such canonical flags, and all three provers report 251.

The Case B search does not impose the rank-5 condition on triples made only of later blocks. It does not need to. The search asks whether any completion of B0, B1, B2 by s - 3 further blocks exists under the conditions it does impose. If no completion exists under those weaker conditions, none exists under the full Case B conditions. For s = 8 and s = 9 no completion was found. (If a completion were found, it would be checked in full before being accepted.)

## 7. Prover 3: the dual formulation

Prover 3 searches for the dual code instead of the array.

In Case A the six columns of B0, B1, B2 form a basis, so the dual has a systematic generator matrix H = [Q | I], with the identity on the remaining 2(s - 3) coordinates. Each later block contributes two rows of H. Prover 3 keeps, for each p in F_3^6, the least RT weight of the tail of a dual word whose head is p, and accepts a new pair of rows exactly when no linear combination brings the total RT weight down to 5 or less. This is the dual form of the cost test in section 3. The same group G acts on the row pairs, and prover 3 again finds 14364 valid row pairs in 11 orbits. It does not use the orbit-index ordering or the stabilizer reduction.

In Case B the first six columns span only rank 5, so there is no systematic form on them. Prover 3 measures the head by the least RT weight of a coefficient vector on blocks 0, 1, 2 that produces a given syndrome, and applies the same distance test. The Case B candidate filter again keeps 251 row pairs.

## 8. Depth reduction to T = 3 and T = 4

Lemma. If a linear OOA(3^6, 8, F_3, T, 5) exists for some T >= 2, then a linear OOA(3^6, 8, F_3, 2, 5) exists.

Proof. Let G have 8 blocks of T columns and strength at least 5. Form G' by keeping, in each block, only its first 2 columns. Every left-justified selection of total size 5 in G' uses, in each block, a prefix of length d_i <= 2 <= T. That selection is therefore also a left-justified selection of G, hence independent. So G' is a linear OOA(3^6, 8, F_3, 2, 5).

Therefore nonexistence for T = 2 implies nonexistence for T = 3 and for T = 4. In both of those cells k = 5 > T, so both lie inside this target. For T = 5 one would have k = 5 <= T, the digital-net regime, and no depth-reduction claim is made there.

MinT lists, for (b, m, s) = (3, 6, 8) at depths T = 2, 3 and 4, constructive linear t = 2 and linear lower bound t = 1. Nonexistence of strength k = 5 means t >= 2, and the constructive entry gives t <= 2, so t = 2 exactly in all three cells.

## 9. Outcome

For s = 8, all three provers exhaust Case A and Case B and find no completion. So no linear OOA(3^6, 8, F_3, 2, 5) exists.

For the control s = 7, all three provers find a completion. The witnesses written by provers 1 and 3 pass verify_ooa.py, which checks all 266 left-justified selections of size 5 and the dual RT condition.

For the control s = 9, all three provers report infeasibility. This agrees with MinT, whose linear value at (b, T, m, s) = (3, 2, 6, 9) is t = 2 with no gap, and it is consistent with s = 8: a strength-5 array with 9 blocks would give one with 8 blocks by dropping a block.
