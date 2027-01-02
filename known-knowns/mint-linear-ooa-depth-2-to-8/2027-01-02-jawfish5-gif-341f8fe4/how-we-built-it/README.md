# How we built it

- Prover 1: `exact_ooa_gf4.cpp`, primal enumeration over F_4.
- Prover 2: `independent_dual_prover_gf4.py`, separate pure-Python enumeration of dual codes.
- Prover 3: `../verify-it-yourself/skeptic_cpsat_prover_gf4.py`, separate CP-SAT model.

See `PROOF.md` for the reductions, `NOVELTY.md` for the comparison with prior results, and `../RUN_IT_YOURSELF.md` for the exact commands and expected outputs. Prover 3 depends on `requirements.txt`; the others need only C++17 or the Python standard library.
