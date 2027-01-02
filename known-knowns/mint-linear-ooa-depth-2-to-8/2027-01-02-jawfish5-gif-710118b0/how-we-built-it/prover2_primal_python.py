#!/usr/bin/env python3
"""Completely independent exhaustive prover for linear OOA(3^6, s, F_3, 2, 5).

Independent design choices (zero shared code with exact_ooa_f3.cpp):
- Pure Python, no C++.
- Uses explicit Gaussian-elimination rank check on small tuples when verifying any candidate
  and uses a standalone BFS-free cost table over integers 0..728.
- Does NOT use H_r Block-4 orbit reduction and does NOT use orbit-index ordering (orb >= r)!
  Only uses:
    1) Case B (all triples rank <= 5): B0=(e0,e1), B1=(e2,e3), B2=(e4, e1+e3).
    2) Case A (some triple rank 6): B0=(e0,e1), B1=(e2,e3), B2=(e4,e5),
       with B3 ranging over the 11 orbit representatives of Stab({B0,B1,B2}) = B_2(F_3) wr S_3,
       and B4 < B5 < ... < B_{s-1} ranging over ALL surviving flags in S_r (NO orb >= r filter,
       NO H_r reduction!).
- Also verifies the 11 orbits cover ALL 14,364 valid flags after (B0,B1,B2).
"""
import sys, time, itertools

N = 729
# Encode/decode base-3 vectors of length 6
DIG = []
for x in range(N):
    d = []
    y = x
    for _ in range(6):
        d.append(y % 3); y //= 3
    DIG.append(tuple(d))

def enc(t):
    x = 0
    for i in range(5, -1, -1): x = x * 3 + t[i]
    return x

ADD = [[0]*N for _ in range(N)]
NEG = [0]*N
for x in range(N):
    dx = DIG[x]
    NEG[x] = enc(tuple((3 - a) % 3 for a in dx))
    row = ADD[x]
    for y in range(N):
        dy = DIG[y]
        row[y] = enc(tuple((dx[i] + dy[i]) % 3 for i in range(6)))

def is_proj(x):
    if x == 0: return False
    for a in DIG[x]:
        if a != 0: return a == 1
    return False

def canon(u, v):
    if not is_proj(u): u = NEG[u]
    u2 = NEG[u]
    cands = (v, ADD[v][u], ADD[v][u2], NEG[v], ADD[NEG[v]][u], ADD[NEG[v]][u2])
    bv = min(cands)
    return (u, bv, ADD[bv][u], ADD[bv][u2])

def apply_block(cost, flag):
    u, v, v1, v2 = flag
    nxt = list(cost)
    u2 = NEG[u]
    s2 = (v, NEG[v], v1, NEG[v1], v2, NEG[v2])
    for x, c in enumerate(cost):
        if c >= 5: continue
        ax = ADD[x]
        c1 = c + 1
        y = ax[u]
        if c1 < nxt[y]: nxt[y] = c1
        y = ax[u2]
        if c1 < nxt[y]: nxt[y] = c1
        if c <= 3:
            c2 = c + 2
            for w in s2:
                z = ax[w]
                if c2 < nxt[z]: nxt[z] = c2
    return nxt

def rank6(cols):
    M = [list(DIG[c]) for c in cols]
    r = 0
    for j in range(6):
        piv = None
        for i in range(r, len(M)):
            if M[i][j] != 0: piv = i; break
        if piv is None: continue
        M[r], M[piv] = M[piv], M[r]
        inv = 1 if M[r][j] == 1 else 2
        M[r] = [(x * inv) % 3 for x in M[r]]
        for i in range(len(M)):
            if i != r and M[i][j] != 0:
                f = M[i][j]
                M[i] = [(M[i][k] - f * M[r][k]) % 3 for k in range(6)]
        r += 1
    return r

def dfs(blk, S, cost, cands, chosen, stats):
    need = S - blk
    if need == 0: return list(chosen)
    nc = len(cands)
    if nc < need: return None
    if need == 1: return chosen + [cands[0]]
    for i in range(nc - need + 1):
        stats[0] += 1
        f = cands[i]
        nxt = apply_block(cost, f)
        sub = [g for g in cands[i+1:] if nxt[g[0]] >= 5 and nxt[g[1]] >= 4 and nxt[g[2]] >= 4 and nxt[g[3]] >= 4]
        if len(sub) < need - 1: continue
        chosen.append(f)
        res = dfs(blk + 1, S, nxt, sub, chosen, stats)
        if res is not None: return res
        chosen.pop()
    return None

def solve(S):
    t0 = time.time()
    P = [1, 3, 9, 27, 81, 243]
    B0 = canon(P[0], P[1])
    B1 = canon(P[2], P[3])
    B2A = canon(P[4], P[5])
    B2B = canon(P[4], ADD[P[1]][P[3]])
    stats = [0]

    # Case B
    cB = [99]*N; cB[0] = 0
    for b in (B0, B1, B2B): cB = apply_block(cB, b)
    candsB = []
    seen = set()
    for u in range(1, N):
        if not is_proj(u) or cB[u] < 5: continue
        for v in range(1, N):
            if v == u or v == NEG[u]: continue
            f = canon(u, v)
            if f in seen: continue
            seen.add(f)
            if cB[f[1]] >= 4 and cB[f[2]] >= 4 and cB[f[3]] >= 4:
                if (rank6([B0[0],B0[1],B1[0],B1[1],f[0],f[1]]) <= 5 and
                    rank6([B0[0],B0[1],B2B[0],B2B[1],f[0],f[1]]) <= 5 and
                    rank6([B1[0],B1[1],B2B[0],B2B[1],f[0],f[1]]) <= 5):
                    candsB.append(f)
    candsB.sort()
    res = dfs(3, S, cB, candsB, [B0, B1, B2B], stats)
    if res is not None:
        print(f'FOUND Case B s={S} in {time.time()-t0:.2f}s nodes={stats[0]}')
        return True
    print(f'[Py Case B] s={S}: cands={len(candsB)}, exhausted in {time.time()-t0:.2f}s, nodes={stats[0]}')

    # Case A
    cA = [99]*N; cA[0] = 0
    for b in (B0, B1, B2A): cA = apply_block(cA, b)
    VA = []
    seen = set()
    for u in range(1, N):
        if not is_proj(u) or cA[u] < 5: continue
        for v in range(1, N):
            if v == u or v == NEG[u]: continue
            f = canon(u, v)
            if f in seen: continue
            seen.add(f)
            if cA[f[1]] >= 4 and cA[f[2]] >= 4 and cA[f[3]] >= 4:
                VA.append(f)
    VA.sort()
    VA_set = set(VA)
    # Group generators for Stab({B0,B1,B2A})
    gens = [
        ((1,0,2), ((1,0,1),(1,0,1),(1,0,1))),
        ((1,2,0), ((1,0,1),(1,0,1),(1,0,1))),
        ((0,1,2), ((2,0,1),(1,0,1),(1,0,1))),
        ((0,1,2), ((1,1,1),(1,0,1),(1,0,1))),
        ((0,1,2), ((1,0,2),(1,0,1),(1,0,1))),
    ]
    def act(g, x):
        perm, mats = g
        dx = DIG[x]
        out = [0]*6
        for i in range(3):
            pi = perm[i]; a,b,c = mats[i]
            out[2*pi] = (a*dx[2*i] + b*dx[2*i+1]) % 3
            out[2*pi+1] = (c*dx[2*i+1]) % 3
        return enc(out)
    unvis = set(VA)
    reps = []
    tot = 0
    while unvis:
        st = min(unvis)
        orb = {st}; q = [st]
        while q:
            cur = q.pop()
            for g in gens:
                nf = canon(act(g, cur[0]), act(g, cur[1]))
                if nf not in orb:
                    orb.add(nf); q.append(nf)
        unvis -= orb
        tot += len(orb)
        reps.append((min(orb), len(orb)))
    assert tot == len(VA) == 14364
    print(f'[Py Case A] VA={len(VA)}, {len(reps)} orbits (NO orb>=r filter, NO H_r reduction!)')
    for oi, (B3, sz) in enumerate(reps):
        c4 = apply_block(cA, B3)
        surv = [f for f in VA if c4[f[0]] >= 5 and c4[f[1]] >= 4 and c4[f[2]] >= 4 and c4[f[3]] >= 4]
        res = dfs(4, S, c4, surv, [B0, B1, B2A, B3], stats)
        if res is not None:
            print(f'FOUND Case A s={S} at orbit {oi} in {time.time()-t0:.2f}s nodes={stats[0]}')
            return True
        print(f'  orbit {oi:2d} (sz={sz:4d}, surv={len(surv):4d}) exhausted, elapsed={time.time()-t0:.1f}s, nodes={stats[0]}', flush=True)
    print(f'PROVEN INFEASIBLE (Python independent): no linear OOA(3^6, {S}, F_3, 2, 5) exists! elapsed={time.time()-t0:.2f}s, nodes={stats[0]}')
    return False

if __name__ == '__main__':
    S = int(sys.argv[1])
    sys.exit(0 if solve(S) else 1)
