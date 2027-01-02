# Novelty note

Contributor text, unverified.

Claim checked: no linear OOA(3^6, 8, F_3, 2, 5) exists, so the MinT linear lower bound on t at (b=3, T=2, m=6, s=8) is at least 2; and, by depth reduction, the same at depths T = 3 and T = 4.

## MinT snapshot
- http://mint.sbg.ac.at/query.php?i=x&b=3&s=8&m=6&p=smt&de=2 , fetched 2027-01-02T15:50:48Z, sha256 9bd365ce263861bfe5ea9a93f9ce318bd2254fa98cf98dfa8439bf279932dc50. Constructive and linear: t = 2, linear OOA(3^6, 8, F_3, 2, 4), dual of an [(8, 2), 10, 5]-NRT code from the extended algebraic-geometric NRT code AG_e(2; F, 11P). Lower bound on t: t >= 1, because discarding factors would give OOA(3^6, 7, S_3, 2, 6), excluded by the generalized Rao or dual Hamming bound, M >= 925 > 3^6.
- http://mint.sbg.ac.at/query.php?i=x&b=3&s=8&m=6&p=smt&de=3 , fetched 2027-01-02T15:50:51Z, sha256 9f15f638443d5f87180a04c9c3a30312f16fd7fdaa9d828e49ee87965c215ce5. Constructive linear t = 2; lower bound t >= 1 (M >= 737 > 3^6 after discarding factors).
- http://mint.sbg.ac.at/query.php?i=x&b=3&s=8&m=6&p=smt&de=4 , fetched 2027-01-02T15:07:02Z, sha256 8f0f3876e4195ac874d2e779c62d9cb1b5ac16e502dc5fbbd911e1bdbae9477f. Constructive linear t = 2; lower bound t >= 1 (M >= 737 > 3^6 after discarding factors).
- Overview tables for base 3, depths 2, 3 and 4, show 2-1 at (m=6, s=8). sha256 8fd898accb3da80154cbfb7aef9d65bfe4eaacbde68f0a35cad1b129dc5c5cd0, d49477774a2e1463c149454b8ec186e5c67798c7cf8ec64e8bac79c10144afcf, d02746409d0c6e53aa208474bb549d2f05dc6d60589d89179238a7006e3012eb.
- A re-fetch at packaging time, 2027-01-02T18:00:19Z, timed out with no response. The comparison therefore uses the morning snapshots, whose hashes are recorded in `the-record-we-beat/record.md`.

## Classical bounds checked, none of which excludes k = 5
- RT Singleton bound: d_RT <= n - k_code + 1 gives d_RT <= 16 - 10 + 1 = 7 for a [(8, 2), 10]-NRT code, so d_RT = 6 is not excluded.
- Generalized Rao bound for strength k = 5: the resulting lower bound on the number of rows is M >= 429, and 429 <= 729 = 3^6, so it does not exclude strength 5. (MinT's lower bound t >= 1 comes from the same bound applied after discarding factors, which excludes only strength 6.)
- Hamming bound on a subcode: a linear [8, at least 2, at least 6] code over F_3 is compatible with the Griesmer bound (length at least 8), so the Hamming-type argument does not exclude dual RT distance 6.
- Plotkin-type averaging bound on the dual: the average bound is about 12.44, far above 6, so it does not exclude d_RT = 6.
- MinT's linear-programming bound, as displayed on the query page, does not exclude strength 5; the page lists t >= 1.

## Literature and repository checks
- V3R1T4S pull requests and issues were searched for this target. The only claim found is pull request 1050, which is open and unmerged and claims a construction at (b=3, T=2, m=8, s=8), strength 7. It does not address (b=3, T=2, m=6, s=8) and does not claim a lower bound.
- Open-access papers read or searched: Panario, Saaltink, Stevens and Wevrick, "A general construction of ordered orthogonal arrays using LFSRs", arXiv:1805.10350; Schmidt and Weiss, "Existence of small ordered orthogonal arrays", arXiv:2109.01586; Castoldi, Moura, Panario and Stevens, "Ordered Orthogonal Array Construction Using LFSR Sequences", arXiv:2208.00333; Shi, Wang and Sole, "Codes and designs in multivariate q-polynomial association schemes", arXiv:2605.17122; Martinez-Penas, "The ordered sum-rank metric and linearized multiplicity codes: NRT meets sum-rank", arXiv:2611.19996; Xiong and Liu, "Counting Linear Codes with Prescribed Rosenbloom-Tsfasman Type and Hull Dimension", arXiv:2612.13439. None of these was found to prove that no linear OOA(3^6, 8, F_3, 2, 5) exists, or that the linear lower bound on t at this cell is 2.
- Wang, Li and Heng, "New Bounds of Linear Matrix Codes for the Rosenbloom-Tsfasman Metric and Optimal Constructions", IEEE Transactions on Information Theory 71 (2025) 6844-6856, doi:10.1109/TIT.2025.3581994, is named by the target as a paper to check. It is paywalled, no open-access copy was found, and its full text was not read. Only the publicly available description of the paper was seen. It is therefore not ruled out that this paper proves the bound claimed here. This is an open caveat on novelty.

## Conclusion
Within the sources that could be checked, the bound t >= 2 at (b=3, T=2, m=6, s=8), and at depths 3 and 4, was not found already proved. The unread paywalled paper above remains a caveat.
