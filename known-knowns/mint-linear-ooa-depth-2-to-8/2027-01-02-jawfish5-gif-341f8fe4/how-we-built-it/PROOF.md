# Reductions and proof

## 1. Definition and field
A linear OOA(4^5, s, F_4, 2, 4) is a 5 x 2s matrix over F_4 with s blocks (u_i, v_i). For every (d_1, ..., d_s) with 0 <= d_i <= 2 and sum d_i = 4, the first d_i columns of each block i must be linearly independent.
F_4 = F_2[x]/(x^2 + x + 1). The elements are 0, 1, 2 = w, 3 = w^2 = w + 1. Addition is XOR, and w^2 = w + 1, w*(w+1) = 1, (w+1)^2 = w.

The partitions of 4 into parts at most 2 are exactly:
- (1,1,1,1): every four distinct first columns are linearly independent;
- (2,1,1): u_i, v_i, u_j, u_l are independent for distinct i, j, l;
- (2,2): u_i, v_i, u_j, v_j are independent for distinct i, j.

These operations preserve validity and are reversible: permuting blocks; applying an invertible linear map to all rows; scaling a first column u_i by a nonzero scalar; replacing v_i by c*v_i + b*u_i with c nonzero. Thus each first column can be represented by a projective point, and each block by a flag (span(u_i), span(u_i, v_i)). Provers 1 and 2 enumerate one representative of each such flag.

## 2. The first columns form a [11, 6, >= 5]_4 dual structure
Let U be the 5 x s matrix of first columns, s >= 6. Every four columns of U are independent. Hence U has rank at least 4.
Suppose U had rank 4. Map four of its columns to a basis of a 4-dimensional space and take a fifth. The fifth has all four coordinates nonzero in that basis, otherwise it and the basis vectors of its support would be dependent. Scale the basis vectors so that the fifth becomes (1,1,1,1). A sixth column likewise has four nonzero coordinates. There are only three nonzero elements of F_4, so two coordinates of the sixth column are equal to some c. Subtracting c times the fifth leaves a vector supported on at most two of the four basis vectors. This gives a linear dependence among two, three or four columns, which extends to four dependent columns. Contradiction.
Therefore rank(U) = 5. By rank-nullity, ker(U) has dimension s - 5. If c is a nonzero kernel vector of Hamming weight at most 4, the columns in its support are linearly dependent. Thus ker(U) has minimum Hamming distance at least 5. Conversely, a kernel code of minimum distance at least 5 means every four columns are independent. For s = 11, ker(U) is a linear [11, 6, >= 5]_4 code and U is one of its parity-check matrices.

## 3. Normal form and the U1/U2 split
Choose five independent first columns and move their blocks to the front. Apply GL(5, F_4) to map them to e_0, ..., e_4. Every remaining first column has Hamming weight 4 or 5: a column of weight at most 3 lies in the span of at most three basis vectors, giving a dependent set of at most four columns.
- Case U1: some remaining first column has weight 5. Move it to position u_5 and apply a diagonal invertible map, which fixes each basis line, to make it (1,1,1,1,1).
- Case U2: no remaining first column has weight 5. Move any remaining first column to position u_5; it has weight 4. Permute coordinates to put its zero in the last position and apply diagonal scaling to make it (1,1,1,1,0). Restrict the remaining search to weight 4.
The cases are exhaustive and disjoint. Each linear map acts on every column of the matrix, including all second columns.

## 4. S_5 x Gal(F_4/F_2) orbit reduction
Only prover 1 uses this reduction, in case U1. Coordinate permutations and the Frobenius map phi(x) = x^2 fix the set of basis lines and the line of (1,1,1,1,1).
Frobenius is a field automorphism: phi(x+y) = phi(x)+phi(y) and phi(xy) = phi(x)phi(y). Apply the same transformation to every entry of the entire matrix, both u and v of every block. Then
sum_j a_j g_j = 0  implies  sum_j phi(a_j) phi(g_j) = 0,
and the inverse transformation gives the converse. Hence every left-justified selection preserves its rank, and linear OOAs map to linear OOAs. The prover searches projective first columns for the representative; the same transformation acts on all second columns of the corresponding array. Projective normalization is harmless because nonzero rescaling of a column preserves independence.

The 120 candidate seventh columns fall into three orbits, of sizes 30, 60 and 30. In a valid array, choose among the remaining first columns one whose orbit index r is minimal, and apply a group element taking it to the representative. All other remaining columns then have orbit index at least r. The search tries every r and restricts later columns accordingly. Afterwards, it enumerates increasing subsets of the candidate list, which covers every remaining set.

## 5. Enumeration and second columns
- Prover 1 maintains, for each vector, the minimum number of chosen first columns whose linear combination gives that vector, capped above 3. A new first column is accepted exactly when this value is at least 4, i.e. it is not a combination of at most three previous ones.
- Prover 2 enumerates systematic generators [P | I_(s-5)] of the kernel code, where the columns of U are [I_5 | P^T]. It enforces, for every nonzero combination with 1 to 4 rows, that the left part has weight at least 5 minus the number of rows used. Combinations with 5 or more rows already have weight at least 5. It does not use the S_5 orbit reduction or Frobenius.
- For each complete first-column set, provers 1 and 2 collect the second-column flags satisfying all (2,1,1) conditions, then backtrack over the (2,2) conditions. At s = 11, no complete first-column set has even one admissible second column.
- Prover 3 uses CP-SAT. Given nonzero, projectively distinct chosen points, every four are independent if and only if every 3-dimensional subspace of F_4^5 contains at most three of them. It enumerates all 5,797 such subspaces. It additionally requires a second column for block 0 by imposing, for each of the 357 lines of the quotient PG(3,4), that the other first columns on that line plus the second column number at most 2. This is a necessary condition, so infeasibility of this model proves infeasibility of the OOA. For a feasible instance it runs a second CP-SAT model for all second columns and both (2,1,1) and (2,2) conditions. If that second stage failed, the program would return an unresolved status rather than claim infeasibility.

## 6. Results
All three programs find a verified array at s = 10 and prove infeasibility at s = 11 and at the control s = 12.
At s = 11, prover 1 checks 88 orbit-reduced first-column sets; prover 2 checks 1,728 such sets without the orbit reduction. Both report zero admissible second columns for every block. Prover 3 reports INFEASIBLE in both branches.

## 7. Depth reduction
Suppose a linear OOA(4^5, 11, F_4, 3, 4) existed. Keep the first two columns of each block. Every left-justified selection of the resulting depth-2 array is also a left-justified selection of the original array, and therefore consists of independent columns. The result would be a linear OOA(4^5, 11, F_4, 2, 4), a contradiction.
For both T = 2 and T = 3, MinT gives a constructive linear array with t = 2, i.e. strength 3. The exclusion of strength 4 therefore makes the linear value exactly t = 2.
