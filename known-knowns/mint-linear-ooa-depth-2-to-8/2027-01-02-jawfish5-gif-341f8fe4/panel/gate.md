# Honesty gate: mint-linear-ooa-depth-2-to-8 (partial win p1)

gate_time_utc: 2027-01-02T18:05:43Z
status: CONFIRMED_PARTIAL
confirmed_scope: Three exhaustive programs agree that no linear OOA(4^5, 11, F_4, 2, 4) exists: prover 1 (primal C++ with orbit reduction), prover 2 (pure Python dual-code enumeration) and prover 3 (CP-SAT geometric model). This raises the MinT linear lower bound on t at (b=4, T=2, m=5, s=11) from 1 to 2, and with MinT's constructive linear t = 2 the value is exact, t = 2. By keeping the first 2 columns of each block, the same nonexistence closes (b=4, T=3, m=5, s=11), where the linear lower bound on t likewise rises from 1 to 2 and t = 2 is exact.

## Gate notes
- Object: `object/result_b4_T2_m5_s11_p1.json`, sha256 341f8fe45db964727a4923096b35104683534edc94f364e86ab56dd0ca47ab63.
- panel/reproduce.md, panel/novelty.md and panel/criterion.md each end with pass: true.
- The three checks were done by the same assistant that prepared the claim, not by three separately spawned, isolated skeptics.
- Wang, Li & Heng, IEEE TIT 71 (2025) 6844–6856 was paywalled and not read.
- The MinT snapshot was a cached scrape from Jan 2, 2027, 08:50 MT (2027-01-02T15:50Z), because the live site was unreachable. The depth-2 target query page was saved at 08:50:49 MT, and the depth-2 and depth-3 overview tables at 08:51 MT. An earlier depth-3 query page, saved at 08:07 MT, agrees with the depth-3 overview table.
