context: stress-test novelty review, recorded before packaging

# NOVELTY check: mint-linear-ooa-depth-2-to-8, partial win p1

How this check was run: during the stress-test stage, by the same assistant that prepared the claim. It was not run by a separately spawned, isolated skeptic.

The checked bounds, the MinT snapshot and the literature list are in how-we-built-it/NOVELTY.md.

- MinT, morning of 2027-01-02: linear lower bound t = 1 and constructive linear t = 2 at (b=3, T=2, m=6, s=8), and the same at depths 3 and 4.
- RT Singleton, generalized Rao for k = 5, Hamming/Griesmer on a subcode, dual Plotkin averaging, and the MinT LP display do not exclude k = 5.
- Pull request 1050 is the only earlier claim on this target, and it is a construction at (b=3, T=2, m=8, s=8).
- The open-access papers listed in the novelty note were not found to prove this bound.
- Caveat: Wang, Li and Heng, IEEE Transactions on Information Theory 71 (2025) 6844-6856, was paywalled and its full text was not read. Novelty is therefore conditional on that paper not already proving the bound.

pass: true
