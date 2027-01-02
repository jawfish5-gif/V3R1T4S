context: stress-test rerun of the three provers, recorded before packaging

# REPRODUCE check: mint-linear-ooa-depth-2-to-8, partial win p1

How this check was run: during the stress-test stage, by the same assistant that prepared the claim. It was not run by a separately spawned, isolated skeptic.

The target says: "For p1, re-run both exhaustive programs."

Reruns on 2027-01-02, nice -n 10, 3 threads for the C++ provers:
- s = 7 control: prover 1 FOUND (exit 0), prover 2 FOUND (exit 0), prover 3 FOUND (exit 0). The witnesses written by provers 1 and 3 pass verify_ooa.py: 266 left-justified selections, 0 dependent; 19712 dual vectors of RT weight at most 5, 0 dual words.
- s = 8 target: prover 1 PROVEN INFEASIBLE (exit 1, nodes=52954), prover 2 PROVEN INFEASIBLE (exit 1, nodes=597647), prover 3 PROVEN INFEASIBLE (exit 1, nodes=597647).
- s = 9 control: prover 1 PROVEN INFEASIBLE (exit 1, nodes=50278), prover 2 PROVEN INFEASIBLE (exit 1, nodes=576184), prover 3 PROVEN INFEASIBLE (exit 1, nodes=576184).

Source hashes:
- prover 1: 759ee29cfdf090a8b6d0b76d9c511ae95eba2127e520624b56b4a2599195c7fa
- prover 2: ea5fd7f5ddb8f9c230a2dbbd8c9ed0ffe2035d1849b03f72f009f483102d3351
- prover 3: e785006f70c5041dfd9e0774413fb986d123ff3eb83984bf6a646b69d51f92af

Prover 3 was written from the dual NRT definition. Prover 2 uses the primal formulation but omits the orbit-index ordering and the stabilizer reduction used by prover 1. The three programs agree on s = 8.

pass: true
