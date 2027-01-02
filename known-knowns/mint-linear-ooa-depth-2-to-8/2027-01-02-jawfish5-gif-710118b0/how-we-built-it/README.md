# How we built it

Contributor notes. The proof reduction is in `PROOF.md`. The novelty checks are in `NOVELTY.md`.

## Files
- `prover1_primal_cpp_orbit_reduced.cpp`: prover 1, primal flags, C++17. Uses the Case A/B split, the 11 orbits of B3, the orbit-index ordering and the stabilizer reduction on B4. sha256 759ee29cfdf090a8b6d0b76d9c511ae95eba2127e520624b56b4a2599195c7fa.
- `prover2_primal_python.py`: prover 2, primal flags, pure Python. Uses the Case A/B split and the 11 orbits, but not the orbit-index ordering and not the stabilizer reduction. sha256 ea5fd7f5ddb8f9c230a2dbbd8c9ed0ffe2035d1849b03f72f009f483102d3351.
- `../verify-it-yourself/prover3_dual_nrt_cpp.cpp`: prover 3, dual NRT formulation, C++17. Uses the Case A/B split and the 11 orbits, with no further orbit reduction. sha256 e785006f70c5041dfd9e0774413fb986d123ff3eb83984bf6a646b69d51f92af.
- `../verify-it-yourself/verify_ooa.py`: checks a candidate array by enumerating all left-justified selections of size k, and checks the dual RT condition. sha256 f2631f80572fde6a8b2053601684b11a2bc84c566373c0b079b7a6af4fc4373a.
- `../object/result_b3_T2_m6_s8_p1.json`: the claim record. sha256 710118b09dc38f7f6f38ee5bfc902f856f5596a880d6fd62d25d9086911c0c40. The first 8 hex digits of this hash give the submission id.

## Commands
```sh
g++ -O2 -std=c++17 -pthread how-we-built-it/prover1_primal_cpp_orbit_reduced.cpp -o p1
g++ -O2 -std=c++17 -pthread verify-it-yourself/prover3_dual_nrt_cpp.cpp -o p3
nice -n 10 ./p1 8 3 p1_s8.txt
nice -n 10 python3 how-we-built-it/prover2_primal_python.py 8
nice -n 10 ./p3 8 3 p3_s8.txt
```
Use s = 7 or s = 9 for the controls. Expected outputs are listed in `RUN_IT_YOURSELF.md`.
