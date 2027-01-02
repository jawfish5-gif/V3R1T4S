# Run it yourself

Run these commands from the package folder in a fresh shell. Requirements: POSIX shell, coreutils, Python 3 (standard library only), and g++ with C++20.

## Quick check
```sh
sha256sum -c SHA256SUMS
sh verify-it-yourself/run_checks.sh
```
Expected last line: `PASS`. Optional argument: NMAX=14 sh verify-it-yourself/run_checks.sh reruns both programs through n=14; the default is n=10.

## Build
```sh
mkdir -p build
g++ -O3 -std=c++20 -pthread how-we-built-it/benzel_row_dp.cpp -o build/benzel_row_dp
g++ -O3 -std=c++20 -pthread how-we-built-it/benzel_k_dp.cpp -o build/benzel_k_dp
```
The original runs were also compiled with `-march=native`, which is not required.

## Recompute the three new terms
Run sequentially:
```sh
timeout -k 10 1500 nice -n 10 ./build/benzel_row_dp 18 32 both 3 200 2 0
timeout -k 10 1500 nice -n 10 ./build/benzel_k_dp 18 32 both 3 200 2 0
timeout -k 10 1500 nice -n 10 ./build/benzel_row_dp 18 33 both 3 200 2 0
timeout -k 10 1500 nice -n 10 ./build/benzel_k_dp 18 33 both 3 200 2 0
timeout -k 10 1500 nice -n 10 ./build/benzel_row_dp 19 34 both 3 200 2 0
timeout -k 10 1500 nice -n 10 ./build/benzel_k_dp 19 34 both 3 200 2 0
```
Each program takes arguments `a b mode hrows nlim threads verbose`. In output, `ans1` is the number of tilings and `ans3` is the weighted sum with weight 3 per stone; `ovf=0` means no overflow occurred. Expected values and runtimes:

| term | benzel | exact value | A runtime (s) | B runtime (s) | mod 16 |
|---|---|---|---|---|---|
| A364418(18) | (18,32) | 293386208657897976437408350505472187184430540255673411771426017490479990060 | 82.417 | 150.139 | 12 |
| A364438(18) | (18,33) | 865754551936830269541157542428611867049743092895660923070794028370837273010 | 236.854 | 403.316 | 2 |
| A364418(19) | (19,34) | 177572869191375382819313571661780797867233809828512815591490055411099478000393840220 | 292.996 | 558.879 | 12 |

These runs use several gigabytes of memory. Program B on (19,34) used roughly 4 to 5 GB.

## Recompute all published controls and new terms
```sh
for n in $(seq 3 18); do
  for off in 4 3; do
    timeout -k 10 1500 nice -n 10 ./build/benzel_row_dp "$n" "$((2*n-off))" both 3 200 2 0
    timeout -k 10 1500 nice -n 10 ./build/benzel_k_dp   "$n" "$((2*n-off))" both 3 200 2 0
  done
done
timeout -k 10 1500 nice -n 10 ./build/benzel_row_dp 19 34 both 3 200 2 0
timeout -k 10 1500 nice -n 10 ./build/benzel_k_dp   19 34 both 3 200 2 0
```
The saved original runs took 750.935 s in total for Program A and 1330.078 s for Program B, with two threads.

## Additional modular check
```sh
g++ -O3 -std=c++20 -pthread how-we-built-it/benzel_row_dp_modw.cpp -o build/benzel_row_dp_modw
g++ -O3 -std=c++20 -pthread how-we-built-it/benzel_k_dp_modw.cpp -o build/benzel_k_dp_modw
timeout -k 10 600 nice -n 10 ./build/benzel_row_dp_modw 18 32 modw1000000007 3 200 2 0
timeout -k 10 600 nice -n 10 ./build/benzel_k_dp_modw 18 32 mod1000000007 3 200 2 0
```
These modular variants show the weighted residue in `ans3` (variant A) or `ans1` (variant B). Both should give 678667561. They were run on earlier known terms only.

## Rebuild the object files
The per-term files `object/A364418_18.json`, `object/A364438_18.json` and `object/A364418_19.json` are the original saved records. Each contains the value, both programs' output lines, runtimes, the unweighted control and the residue mod 16. `object/00_claim.json` lists the three terms and the SHA-256 of both main programs. A fresh run gives the same values; timings may differ, so a new record will not necessarily have the same hash.
