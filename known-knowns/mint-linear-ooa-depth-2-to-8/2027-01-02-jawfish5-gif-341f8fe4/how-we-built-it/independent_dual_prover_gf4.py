#!/usr/bin/env python3
"""
Completely independent pure-Python dual-code prover for linear OOA(4^5, s, F_4, 2, 4).
Shares NO code with exact_ooa_gf4.cpp, uses NO DP cost table, NO S_5 orbit reduction,
and NO Frobenius automorphism.

Formulation:
  The s first columns H_u (5 x s) of any linear OOA(4^5, s, F_4, 2, 4) (s >= 6) have rank 5
  and every 4 columns linearly independent, so ker(H_u) is a linear [s, s-5, >= 5]_4 code.
  In systematic form (up to GL(5, F_4) x S_s), H_u = [I_5 | P^T] and G_u = [P | I_{s-5}]
  (since char(F_4) = 2), where P is (s-5) x 5 over F_4.
  Minimum Hamming distance d(G_u) >= 5 iff for every nonzero c in F_4^{s-5} with
  1 <= wt(c) <= 4, wt(c * P) >= 5 - wt(c).

  Minimal normalization (pure GL(5, F_4) x S_s, no Frobenius, no S_5 orbit pruning):
    - Branch 1: all rows of P have weight 4 -> WLOG row 0 of P is (1,1,1,1,0).
    - Branch 2: some row of P has weight 5  -> WLOG row 0 of P is (1,1,1,1,1).
  All remaining rows of P are normalized (first nonzero entry = 1) and chosen in
  strictly increasing integer order.

  For each valid [s, s-5, >= 5]_4 code H_u, we check directly over F_4 whether
  every block i has a second column v_i such that rank([u_i, v_i, u_j, u_l]) == 4
  for all j < l (j, l != i), and if so search for (v_0, ..., v_{s-1}) with
  rank([u_i, v_i, u_j, v_j]) == 4 for all i < j.

Usage: python3 independent_dual_prover_gf4.py <s> [out_file]
Exit code: 0 if FOUND, 1 if PROVEN INFEASIBLE.
"""
import sys, time

def gf4_mul(a, b):
    # Polynomial multiplication in F_2[x] / (x^2 + x + 1)
    res = 0
    for i in range(2):
        if (b >> i) & 1:
            res ^= (a << i)
    if res & 4:
        res ^= 7  # x^2 + x + 1 = 0b111
    return res

def gf4_inv(a):
    for b in (1, 2, 3):
        if gf4_mul(a, b) == 1:
            return b
    raise ValueError("zero has no inverse")

MUL = tuple(tuple(gf4_mul(a, b) for b in range(4)) for a in range(4))
INV = (0, gf4_inv(1), gf4_inv(2), gf4_inv(3))

def vec_to_int(v):
    return v[0] | (v[1] << 2) | (v[2] << 4) | (v[3] << 6) | (v[4] << 8)

def int_to_vec(x):
    return ((x) & 3, (x >> 2) & 3, (x >> 4) & 3, (x >> 6) & 3, (x >> 8) & 3)

def hamming_wt(x):
    return ((x & 3) != 0) + (((x >> 2) & 3) != 0) + (((x >> 4) & 3) != 0) + (((x >> 6) & 3) != 0) + (((x >> 8) & 3) != 0)

WT = tuple(hamming_wt(x) for x in range(1024))
SCAL = tuple(tuple(vec_to_int([MUL[c][d] for d in int_to_vec(x)]) for x in range(1024)) for c in range(4))

def is_normalized(x):
    if x == 0: return False
    for d in int_to_vec(x):
        if d: return d == 1
    return False

# Precompute balls of Hamming radius 1 and 2 around 0 in F_4^5
BALL1 = tuple(x for x in range(1024) if WT[x] <= 1)
BALL2 = tuple(x for x in range(1024) if WT[x] <= 2)

# Normalized candidate rows of P of weight >= 4
NORM_W4 = [x for x in range(1, 1024) if is_normalized(x) and WT[x] == 4]
NORM_W45 = [x for x in range(1, 1024) if is_normalized(x) and WT[x] >= 4]

def rank4_gf4(vecs):
    """Exact rank of 4 vectors in F_4^5 by Gaussian elimination."""
    mat = [list(int_to_vec(v)) for v in vecs]
    rk = 0
    for col in range(5):
        piv = -1
        for r in range(rk, 4):
            if mat[r][col] != 0:
                piv = r
                break
        if piv < 0:
            continue
        if piv != rk:
            mat[rk], mat[piv] = mat[piv], mat[rk]
        inv = INV[mat[rk][col]]
        row = mat[rk]
        for j in range(col, 5):
            row[j] = MUL[row[j]][inv]
        for r in range(rk + 1, 4):
            fac = mat[r][col]
            if fac:
                rr = mat[r]
                for j in range(col, 5):
                    rr[j] ^= MUL[fac][row[j]]
        rk += 1
        if rk == 4:
            return 4
    return rk

def verify_code_d5(P_rows):
    """Direct brute-force check that G_u = [P | I_k] has minimum distance >= 5."""
    k = len(P_rows)
    # Check all nonzero combinations of <= 4 rows
    for i in range(k):
        if WT[P_rows[i]] < 4: return False
    for i in range(k):
        ri = P_rows[i]
        for j in range(i + 1, k):
            rj = P_rows[j]
            for c in (1, 2, 3):
                if WT[ri ^ SCAL[c][rj]] < 3: return False
    for i in range(k):
        ri = P_rows[i]
        for j in range(i + 1, k):
            rj = P_rows[j]
            for l in range(j + 1, k):
                rl = P_rows[l]
                for cj in (1, 2, 3):
                    xij = ri ^ SCAL[cj][rj]
                    for cl in (1, 2, 3):
                        if WT[xij ^ SCAL[cl][rl]] < 2: return False
    for i in range(k):
        ri = P_rows[i]
        for j in range(i + 1, k):
            rj = P_rows[j]
            for l in range(j + 1, k):
                rl = P_rows[l]
                for m in range(l + 1, k):
                    rm = P_rows[m]
                    for cj in (1, 2, 3):
                        x2 = ri ^ SCAL[cj][rj]
                        for cl in (1, 2, 3):
                            x3 = x2 ^ SCAL[cl][rl]
                            for cm in (1, 2, 3):
                                if (x3 ^ SCAL[cm][rm]) == 0: return False
    return True

def check_second_columns(U):
    """
    Given s first columns U in F_4^5, find all canonical second columns v_i
    satisfying (u_i, v_i, u_j, u_l) independent for all j < l (j, l != i).
    If all blocks have >= 1 candidate, search for (v_0..v_{s-1}) with
    (u_i, v_i, u_j, v_j) independent for all i < j.
    Returns (V or None, max_v_per_block).
    """
    s = len(U)
    vcands = []
    max_v = 0
    for i in range(s):
        ui = U[i]
        # Build forbidden set = union over j<l (j,l != i) of span(u_i, u_j, u_l)
        forb = bytearray(1024)
        u_sp = (0, ui, SCAL[2][ui], SCAL[3][ui])
        for x in u_sp: forb[x] = 1
        others = [U[j] for j in range(s) if j != i]
        for a in range(len(others)):
            ua = others[a]
            a_sp = (0, ua, SCAL[2][ua], SCAL[3][ua])
            for b in range(a + 1, len(others)):
                ub = others[b]
                b_sp = (0, ub, SCAL[2][ub], SCAL[3][ub])
                for x in u_sp:
                    for y in a_sp:
                        xy = x ^ y
                        for z in b_sp:
                            forb[xy ^ z] = 1
        # Deduplicate cosets {c*v + b*u_i} by smallest element
        seen = set()
        vi_list = []
        for v in range(1, 1024):
            if forb[v]: continue
            best = min(SCAL[c][v] ^ b_u for c in (1, 2, 3) for b_u in u_sp)
            if best not in seen:
                seen.add(best)
                vi_list.append(best)
        if len(vi_list) > max_v:
            max_v = len(vi_list)
        vcands.append(vi_list)
    if any(len(lst) == 0 for lst in vcands):
        return None, max_v
    # Backtrack for v_0..v_{s-1}
    chosen_v = [0] * s
    def bt(idx):
        if idx == s:
            return True
        ui = U[idx]
        for vi in vcands[idx]:
            ok = True
            for j in range(idx):
                if rank4_gf4((U[j], chosen_v[j], ui, vi)) < 4:
                    ok = False
                    break
            if ok:
                chosen_v[idx] = vi
                if bt(idx + 1):
                    return True
        return False
    if bt(0):
        return chosen_v, max_v
    return None, max_v

def enumerate_branch(S, row0, pool, stats):
    """
    Enumerate all P of size (S-5) x 5 with first row = row0 and remaining rows
    strictly increasing from pool such that G_u = [P | I_{S-5}] has d >= 5.
    Maintains exact sets comb1, comb2, comb3 of 1-, 2-, 3-row nonzero F_4-combinations,
    plus a forbidden-row bitmask/bytearray derived directly from d >= 5.
    """
    k_target = S - 5
    E = [1 << (2 * i) for i in range(5)]

    def add_row_state(r, comb1, comb2, comb3, forb):
        r1, r2, r3 = r, SCAL[2][r], SCAL[3][r]
        nforb = bytearray(forb)
        ncomb1 = list(comb1)
        ncomb2 = list(comb2)
        ncomb3 = list(comb3)
        # New 3-combinations from comb2 + c*r -> forbid exact match (wt >= 1)
        for x in comb2:
            for rr in (r1, r2, r3):
                y = x ^ rr
                ncomb3.append(y)
                nforb[y] = 1
        # New 2-combinations from comb1 + c*r -> forbid ball of radius 1 (wt >= 2)
        for x in comb1:
            for rr in (r1, r2, r3):
                y = x ^ rr
                ncomb2.append(y)
                for b1 in BALL1:
                    nforb[y ^ b1] = 1
        # New 1-combinations c*r -> forbid ball of radius 2 (wt >= 3)
        for rr in (r1, r2, r3):
            ncomb1.append(rr)
            for b2 in BALL2:
                nforb[rr ^ b2] = 1
        return ncomb1, ncomb2, ncomb3, nforb

    c1, c2, c3, fb = add_row_state(row0, [], [], [], bytearray(1024))
    cands = [x for x in pool if not fb[x]]

    def dfs(P_rows, comb1, comb2, comb3, forb, cand_list):
        need = k_target - len(P_rows)
        if need == 0:
            stats["codes"] += 1
            U = E + P_rows
            V, mv = check_second_columns(U)
            if mv > stats["max_v"]:
                stats["max_v"] = mv
            if V is not None:
                return (U, V)
            return None
        nc = len(cand_list)
        if nc < need:
            return None
        for i in range(nc - need + 1):
            stats["nodes"] += 1
            r = cand_list[i]
            n1, n2, n3, nfb = add_row_state(r, comb1, comb2, comb3, forb)
            nxt = [x for x in cand_list[i + 1:] if not nfb[x]]
            if len(nxt) < need - 1:
                continue
            P_rows.append(r)
            res = dfs(P_rows, n1, n2, n3, nfb, nxt)
            if res is not None:
                return res
            P_rows.pop()
        return None

    return dfs([row0], c1, c2, c3, fb, cands)

def solve(S, out_file=None):
    t0 = time.time()
    stats = {"nodes": 0, "codes": 0, "max_v": 0}

    # Branch 1: all rows of P have weight 4 -> WLOG row0 = (1,1,1,1,0)
    r0_b1 = vec_to_int((1, 1, 1, 1, 0))
    res = enumerate_branch(S, r0_b1, NORM_W4, stats)
    dt1 = time.time() - t0
    print(f"[Dual Py Branch 1 (wt=4)] s={S}: nodes={stats['nodes']}, codes={stats['codes']}, found={res is not None}, elapsed={dt1:.3f}s")
    if res is not None:
        U, V = res
        if out_file:
            with open(out_file, "w") as f:
                for row in range(5):
                    vals = []
                    for i in range(S):
                        vals.append(str(int_to_vec(U[i])[row]))
                        vals.append(str(int_to_vec(V[i])[row]))
                    f.write(" ".join(vals) + "\n")
        print(f"FOUND (Dual Py Branch 1) linear OOA(4^5, {S}, F_4, 2, 4)")
        return True

    # Branch 2: some row of P has weight 5 -> WLOG row0 = (1,1,1,1,1) (NO S_5, NO Frobenius!)
    nodes_b1, codes_b1 = stats["nodes"], stats["codes"]
    r0_b2 = vec_to_int((1, 1, 1, 1, 1))
    res = enumerate_branch(S, r0_b2, NORM_W45, stats)
    dt2 = time.time() - t0
    print(f"[Dual Py Branch 2 (wt=5, NO S_5, NO Frob)] s={S}: nodes={stats['nodes']-nodes_b1}, codes={stats['codes']-codes_b1}, found={res is not None}, elapsed={dt2:.3f}s")
    if res is not None:
        U, V = res
        if out_file:
            with open(out_file, "w") as f:
                for row in range(5):
                    vals = []
                    for i in range(S):
                        vals.append(str(int_to_vec(U[i])[row]))
                        vals.append(str(int_to_vec(V[i])[row]))
                    f.write(" ".join(vals) + "\n")
        print(f"FOUND (Dual Py Branch 2) linear OOA(4^5, {S}, F_4, 2, 4)")
        return True

    print(f"PROVEN INFEASIBLE (Dual Py, zero S_5/Frob): no linear OOA(4^5, {S}, F_4, 2, 4) exists!")
    print(f"  total_nodes={stats['nodes']}, total_[s,s-5,>=5]_4_codes={stats['codes']}, max_v_per_block={stats['max_v']}, elapsed={dt2:.3f}s")
    return False

if __name__ == "__main__":
    S = int(sys.argv[1])
    out = sys.argv[2] if len(sys.argv) > 2 else None
    sys.exit(0 if solve(S, out) else 1)
