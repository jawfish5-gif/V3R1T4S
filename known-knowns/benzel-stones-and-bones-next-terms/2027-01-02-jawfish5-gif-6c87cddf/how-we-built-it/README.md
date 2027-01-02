# How we built it

- Program A, `benzel_row_dp.cpp`: builds the (a,b)-benzel from barycentric triples i+j+k=1 with -(a-1) <= j-i, k-j, i-k <= b-1. Sweeps by increasing i, then j. Uses 384-bit binary weighted counts.
- Program B, `benzel_k_dp.cpp`: builds the region by testing whether each unit hexagon lies inside the enclosing hexagon in the complex plane. Sweeps by increasing k, then decreasing i. Uses base-10^9 weighted counts.
- Both are row-by-row frontier dynamic programs. At each row boundary they discard a state only if a bounded exact-cover search proves that the next rows cannot be covered. If the search limit is reached, the state is kept.
- The two programs share this general method, but differ in region construction, sweep order and arithmetic.
- `benzel_row_dp_modw.cpp` and `benzel_k_dp_modw.cpp` are variants computing only the weighted sum modulo a prime.

## Source hashes
| source | SHA-256 |
|---|---|
| how-we-built-it/benzel_k_dp.cpp | 1e62ce3f77cc9767431e62012fed6bb272cea632ac8800460784f4430d89c9ec |
| how-we-built-it/benzel_k_dp_modw.cpp | bc8105b96960c7fbe2b3112bb72d612f2619f2f077ed73adc5fde0f323642e46 |
| how-we-built-it/benzel_row_dp.cpp | 7babe76cfd42318d052bfbb956bbef3c2d5e49e9738f8c4595403cb3f895f70d |
| how-we-built-it/benzel_row_dp_modw.cpp | 22df202941bc85b2e06211195ec61d71a7ac891647837c3e9d40f1a4b5bb29da |

## Evidence
- `evidence/batch1.log`: both programs, both families, n=3..18.
- `evidence/batch2.log` and `evidence/B_19_34.out`: Programs A and B on (19,34). The first B run on (19,34) completed its rows, but its final output line was lost after an interruption; B was rerun and the saved rerun is included.
- `evidence/mod_validation.log`: additional modular checks.
- `evidence/A_19_35.*` and `evidence/A_19_35_mm.*`: runs on (19,35) that were killed by the operating system for running out of memory. A364416(20) and A364417(19) were not reproduced because of memory limits.
- `published_oeis.json`: the published OEIS terms extracted from the b-files fetched on 2027-01-02, source https://oeis.org.

Compilation and run commands are in `../RUN_IT_YOURSELF.md`.
