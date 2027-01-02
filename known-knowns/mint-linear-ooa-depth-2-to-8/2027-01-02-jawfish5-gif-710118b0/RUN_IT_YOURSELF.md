# Run it yourself (from this folder, fresh shell)

```sh
sh verify-it-yourself/run_checks.sh
```
Expected: `SHA256SUMS` all OK; pinned hashes match; object content OK; both s = 7 witnesses pass `verify_ooa.py`; the corrupted witness is rejected; all three provers find a strength-5 array at s = 7; all three prove infeasibility at s = 8 and at s = 9; last line `PASS`.

Rough time: about 7 to 8 minutes. The runs use `nice -n 10` and at most 3 threads. Compiled binaries and temporary copies go to a temporary directory outside the package.

## The three provers
| prover | file | sha256 | command |
|---|---|---|---|
| 1, primal flags, C++ | how-we-built-it/prover1_primal_cpp_orbit_reduced.cpp | 759ee29cfdf090a8b6d0b76d9c511ae95eba2127e520624b56b4a2599195c7fa | `./p1 <s> <threads> OUTFILE` |
| 2, primal flags, Python | how-we-built-it/prover2_primal_python.py | ea5fd7f5ddb8f9c230a2dbbd8c9ed0ffe2035d1849b03f72f009f483102d3351 | `python3 how-we-built-it/prover2_primal_python.py <s>` |
| 3, dual NRT code, C++ | verify-it-yourself/prover3_dual_nrt_cpp.cpp | e785006f70c5041dfd9e0774413fb986d123ff3eb83984bf6a646b69d51f92af | `./p3 <s> <threads> OUTFILE` |

Compile outside the package:
```sh
g++ -O2 -std=c++17 -pthread how-we-built-it/prover1_primal_cpp_orbit_reduced.cpp -o ../p1
g++ -O2 -std=c++17 -pthread verify-it-yourself/prover3_dual_nrt_cpp.cpp -o ../p3
```

Expected results (exit code 0 means a strength-5 array was found, exit code 1 means the search was exhausted with none found):

| s | prover 1 | prover 2 | prover 3 |
|---|---|---|---|
| 7 | FOUND, exit 0, nodes=2180, writes a witness | FOUND, exit 0, nodes=4849 | FOUND, exit 0, nodes=5487, writes a witness |
| 8 | PROVEN INFEASIBLE, exit 1, nodes=52954 | PROVEN INFEASIBLE, exit 1, nodes=597647 | PROVEN INFEASIBLE, exit 1, nodes=597647 |
| 9 | PROVEN INFEASIBLE, exit 1, nodes=50278 | PROVEN INFEASIBLE, exit 1, nodes=576184 | PROVEN INFEASIBLE, exit 1, nodes=576184 |

Node counts are deterministic for these programs. Timings vary by machine. Prover 1 at s = 7 printed nodes=2180 on the packaging rerun.

Check a witness (the packaged s = 7 witnesses, or a fresh one written by prover 1 or prover 3 at s = 7):
```sh
python3 verify-it-yourself/verify_ooa.py verify-it-yourself/witnesses/witness_s7_prover1.txt --b 3 --T 2 --m 6 --s 7 --k 5
python3 verify-it-yourself/verify_ooa.py verify-it-yourself/witnesses/witness_s7_prover3.txt --b 3 --T 2 --m 6 --s 7 --k 5
```
Expected for each:
```text
b=3 T=2 m=6 s=7 k=5: selections checked=266, dependent=0
dual: nonzero vectors of RT weight <= 5 checked=19712, dual words among them=0
PASS
```

Witness hashes:
- verify-it-yourself/witnesses/witness_s7_prover1.txt: 042d3c921f80c0d815b5bca51b48a274f54afe8670a5382c7b817bd189ed19c4
- verify-it-yourself/witnesses/witness_s7_prover3.txt: 55088334a0e69deba24d1eb3bc864a68d9d4e1537991cc19b06731a6a80c07d9
- verify-it-yourself/verify_ooa.py: f2631f80572fde6a8b2053601684b11a2bc84c566373c0b079b7a6af4fc4373a
- object/result_b3_T2_m6_s8_p1.json: 710118b09dc38f7f6f38ee5bfc902f856f5596a880d6fd62d25d9086911c0c40
