# How we found it

Contributor text, unverified.

The brief was to extend Propp's Benzel stones-and-bones sequences after checking OEIS and earlier V3R1T4S claims. An initial cell-by-cell frontier DP matched small published terms but grew quickly. A row-by-row version with safe lookahead pruning was faster. The first version of Program B's geometric region was wrong; its mismatch with the known small terms exposed the error, and it was corrected before the main runs.

Both programs then reproduced the known terms and produced the three claimed weighted terms. A364416(20) and A364417(19) were not reproduced because of memory limits. The (19,35) computation, which corresponds to A364417(19) and would also have given A364438(19), was killed twice for running out of memory. Larger cases, including A364416(20), A364416(21) and A364417(20), were not attempted.
