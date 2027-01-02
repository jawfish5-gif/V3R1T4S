context: delegated review run by the assistant that prepared the original result; three checks performed together, as disclosed below

# REPRODUCE check: mint-linear-ooa-depth-2-to-8, partial win p1

How this check was run: by the same assistant that prepared the claim, in a later review requested as a three-skeptic panel. It was not run by three separately spawned, isolated skeptics.

date: 2027-01-02

A third prover, `verify-it-yourself/skeptic_cpsat_prover_gf4.py`, was written from scratch as a CP-SAT model over all 5,797 three-dimensional subspaces of F_4^5 and the 357 lines of the quotient. It shares no code with the first two provers and uses neither the S_5 orbit reduction nor Frobenius. Its first version, which fixed only five basis columns, found a verified s=10 array but timed out after 120 seconds at s=11. The final version adds the two-way split on the sixth column.

- s=10: FOUND; the witness passes `verify_ooa.py` (615 selections, 0 dependent; 69,405 dual vectors of RT weight at most 4, 0 dual words).
- s=11: INFEASIBLE in both branches.
- s=12, rerun at packaging: INFEASIBLE for all three provers.

Audit: the first columns have rank 5, and their kernel is an [11,6,>=5]_4 code. The U1/U2 split is exhaustive. Frobenius preserves rank when applied to every entry, including both u and v; provers 2 and 3 do not rely on it. Depth reduction preserves every depth-2 left-justified selection. Details: `how-we-built-it/PROOF.md`.

pass: true
