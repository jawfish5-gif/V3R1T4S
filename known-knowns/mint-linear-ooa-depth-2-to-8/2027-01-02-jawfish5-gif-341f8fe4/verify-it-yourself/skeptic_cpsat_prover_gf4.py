#!/usr/bin/env python3
r"""
Skeptic 1 (REPRODUCE): Independent CP-SAT geometric prover for linear OOA(4^5, s, F_4, 2, 4).
Built from scratch using projective geometry of PG(4, 4) and OR-Tools CP-SAT.
Shares ZERO code with exact_ooa_gf4.cpp or independent_dual_prover_gf4.py.
Uses NO S_5 orbit reduction, NO Frobenius automorphism, NO DP cost table,
and NO dual-code [P | I] formulation.

Only symmetry used: GL(5, F_4) x S_s to fix a basis u_0..u_4 = e_0..e_4 (exact for s >= 6)
and diagonal scaling (plus one basis swap in Branch B) to fix u_5:
  - Branch A (at least one weight-5 point among u_5..u_{s-1}): WLOG u_5 = (1,1,1,1,1).
  - Branch B (all u_5..u_{s-1} have weight 4): WLOG u_5 = (1,1,1,1,0).

Geometric encoding in PG(4, 4):
  - Every 4 columns of U are linearly independent iff EVERY 3-dimensional subspace
    (2-flat) W of F_4^5 (all 5,797 of them) contains at most 3 projective points of U.
  - Block 0 (u_0 = e_0) admits a second column v_0 satisfying rank(e_0, v_0, u_j, u_l) = 4
    for all 1 <= j < l < s iff there exists q in PG(3, 4) = P(F_4^5 / <e_0>) such that
    every 2-flat W containing e_0 (all 357 lines L of PG(3, 4)) satisfies
      |(U  {e_0}) cap W| + 1_{q in L} <= 2.

Usage: python3 skeptic_cpsat_prover_gf4.py <s> [out_file]
Exit code: 0 if FOUND, 1 if INFEASIBLE, 2 if TIMEOUT/UNKNOWN.
"""
import sys, time
from ortools.sat.python import cp_model

def gmul(a, b):
    r = 0
    if b & 1: r ^= a
    if b & 2: r ^= (a << 1)
    if r & 4: r ^= 7
    return r

MUL = [[gmul(a, b) for b in range(4)] for a in range(4)]
INV = [0, 1, 3, 2]

def v_dot(u, v):
    s = 0
    for i in range(5): s ^= MUL[u[i]][v[i]]
    return s

def all_proj_points(dim):
    pts = []
    def gen(prefix):
        if len(prefix) == dim:
            for x in prefix:
                if x:
                    if x == 1: pts.append(tuple(prefix))
                    return
            return
        for c in range(4):
            gen(prefix + [c])
    gen([])
    return pts

def rank_gf4(vecs):
    mat = [list(v) for v in vecs]
    rk = 0
    for col in range(5):
        piv = next((r for r in range(rk, len(mat)) if mat[r][col]), -1)
        if piv < 0: continue
        mat[rk], mat[piv] = mat[piv], mat[rk]
        inv = INV[mat[rk][col]]
        mat[rk] = [MUL[x][inv] for x in mat[rk]]
        for r in range(rk + 1, len(mat)):
            fac = mat[r][col]
            if fac:
                mat[r] = [mat[r][j] ^ MUL[fac][mat[rk][j]] for j in range(5)]
        rk += 1
    return rk

def build_flats(PG4, E, cands):
    cand_id = {p: i for i, p in enumerate(cands)}
    flats = []
    for p1 in range(5):
        for p2 in range(p1 + 1, 5):
            free0 = [j for j in range(p1 + 1, 5) if j != p2]
            free1 = [j for j in range(p2 + 1, 5)]
            for mask0 in range(4 ** len(free0)):
                r0 = [0] * 5; r0[p1] = 1
                m = mask0
                for j in free0: r0[j] = m & 3; m >>= 2
                r0 = tuple(r0)
                for mask1 in range(4 ** len(free1)):
                    r1 = [0] * 5; r1[p2] = 1
                    m = mask1
                    for j in free1: r1[j] = m & 3; m >>= 2
                    r1 = tuple(r1)
                    e_cnt = sum(1 for e in E if v_dot(r0, e) == 0 and v_dot(r1, e) == 0)
                    c_in = [cand_id[p] for p in cands if v_dot(r0, p) == 0 and v_dot(r1, p) == 0]
                    flats.append((r0, r1, e_cnt, c_in))
    assert len(flats) == 5797
    return flats

def solve_branch(S, branch_name, u5, allow_w5, PG4, PG3, E, cands, flats, time_limit=120.0):
    t0 = time.time()
    cand_id = {p: i for i, p in enumerate(cands)}
    u5_idx = cand_id[u5]

    model = cp_model.CpModel()
    x = [model.NewBoolVar(f"x_{i}") for i in range(len(cands))]
    y = [model.NewBoolVar(f"y_{j}") for j in range(len(PG3))]

    model.Add(x[u5_idx] == 1)
    if not allow_w5:
        for i, p in enumerate(cands):
            if sum(1 for d in p if d != 0) == 5:
                model.Add(x[i] == 0)

    model.Add(sum(x) == S - 5)
    model.Add(sum(y) == 1)

    for (r0, r1, e_cnt, c_in) in flats:
        if c_in:
            model.Add(sum(x[i] for i in c_in) <= 3 - e_cnt)
        if r0[0] == 0 and r1[0] == 0:
            q_in = [j for j, q in enumerate(PG3) if v_dot(r0, q) == 0 and v_dot(r1, q) == 0]
            model.Add(sum(x[i] for i in c_in) + sum(y[j] for j in q_in) <= 3 - e_cnt)

    solver = cp_model.CpSolver()
    solver.parameters.num_search_workers = 2
    solver.parameters.max_time_in_seconds = time_limit
    status = solver.Solve(model)
    dt = time.time() - t0
    print(f"[CP-SAT {branch_name}] s={S}: status={solver.StatusName(status)}, branches={solver.NumBranches()}, conflicts={solver.NumConflicts()}, elapsed={dt:.3f}s")
    if status == cp_model.INFEASIBLE:
        return "INFEASIBLE", None
    if status in (cp_model.OPTIMAL, cp_model.FEASIBLE):
        U = list(E) + [cands[i] for i in range(len(cands)) if solver.Value(x[i]) == 1]
        return "FEASIBLE", U
    return "UNKNOWN", None

def complete_v_cpsat(S, U, PG4, out_file):
    vcands = []
    for i in range(S):
        ui = U[i]
        piv = next(c for c in range(5) if ui[c] != 0)
        reps = [p for p in PG4 if p[piv] == 0]
        ok_reps = []
        for v in reps:
            good = True
            for j in range(S):
                if j == i: continue
                for l in range(j + 1, S):
                    if l == i: continue
                    if rank_gf4([ui, v, U[j], U[l]]) < 4:
                        good = False; break
                if not good: break
            if good: ok_reps.append(v)
        vcands.append(ok_reps)
    m2 = cp_model.CpModel()
    vvars = [[m2.NewBoolVar(f"v_{i}_{k}") for k in range(len(vcands[i]))] for i in range(S)]
    for i in range(S): m2.Add(sum(vvars[i]) == 1)
    for i in range(S):
        for j in range(i + 1, S):
            for ki, vi in enumerate(vcands[i]):
                for kj, vj in enumerate(vcands[j]):
                    if rank_gf4([U[i], vi, U[j], vj]) < 4:
                        m2.Add(vvars[i][ki] + vvars[j][kj] <= 1)
    s2 = cp_model.CpSolver()
    s2.parameters.num_search_workers = 2
    s2.parameters.max_time_in_seconds = 60.0
    st2 = s2.Solve(m2)
    if st2 not in (cp_model.OPTIMAL, cp_model.FEASIBLE):
        return False
    V = [vcands[i][next(k for k in range(len(vcands[i])) if s2.Value(vvars[i][k]) == 1)] for i in range(S)]
    if out_file:
        with open(out_file, "w") as f:
            for r in range(5):
                vals = []
                for i in range(S):
                    vals.append(str(U[i][r]))
                    vals.append(str(V[i][r]))
                f.write(" ".join(vals) + "\n")
    return True

def main():
    S = int(sys.argv[1])
    out_file = sys.argv[2] if len(sys.argv) > 2 else None
    t0 = time.time()
    PG4 = all_proj_points(5)
    PG3 = [(0,) + q for q in all_proj_points(4)]
    E = [tuple(1 if j == i else 0 for j in range(5)) for i in range(5)]
    cands = [p for p in PG4 if sum(1 for d in p if d != 0) >= 4]
    flats = build_flats(PG4, E, cands)

    for bname, u5, allow_w5 in [
        ("Branch B (wt=4 only)", (1,1,1,1,0), False),
        ("Branch A (wt=5 exists)", (1,1,1,1,1), True),
    ]:
        st, U = solve_branch(S, bname, u5, allow_w5, PG4, PG3, E, cands, flats)
        if st == "FEASIBLE":
            if complete_v_cpsat(S, U, PG4, out_file):
                print(f"FOUND (CP-SAT {bname}) linear OOA(4^5, {S}, F_4, 2, 4) in {time.time()-t0:.3f}s")
                return 0
            return 2
        if st == "UNKNOWN":
            print(f"TIMEOUT in {bname}")
            return 2

    print(f"PROVEN INFEASIBLE (CP-SAT geometric, zero S_5/Frob): no linear OOA(4^5, {S}, F_4, 2, 4) exists! total={time.time()-t0:.3f}s")
    return 1

if __name__ == "__main__":
    sys.exit(main())
