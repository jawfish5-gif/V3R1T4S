#!/usr/bin/env python3
"""Independent exact verifier for linear ordered orthogonal arrays (linear OOAs).

A linear OOA(b^m, s, F_b, T, k) is an m x (s*T) matrix G over F_b whose columns are
grouped into s consecutive blocks of T columns.  It has strength >= k iff for every
left-justified selection (d_1..d_s), 0 <= d_i <= T, sum d_i = k, the selected columns
(the first d_i columns of block i) are linearly independent over F_b.

Dual check: strength >= k iff the Euclidean dual code (right nullspace of G) has
minimum Rosenbloom-Tsfasman weight >= k+1, where the RT weight of a vector is the sum
over blocks of (index of the last nonzero entry in the block, 1-based; 0 if the block is 0).

Field model: prime b -> integers mod b. b = 4 -> GF(4) = {0,1,2,3} with XOR addition and
2*2=3, 2*3=1, 3*3=2 (i.e. 2 = x, 3 = x+1, x^2+x+1 = 0).

Usage: verify_ooa.py FILE --b B --T T --m M --s S --k K [--matrix G|H]
FILE: whitespace/tsv rows of integers; lines may start with a label 'G'/'H' and a row index.
--matrix H means the file rows (labelled H) are a dual basis; G is recovered as its nullspace.
Exit code 0 iff strength >= k (and dual check agrees).
"""
import sys, argparse, itertools

def field(b):
    if b == 4:
        mul = [[0,0,0,0],[0,1,2,3],[0,2,3,1],[0,3,1,2]]
        add = [[(x ^ y) for y in range(4)] for x in range(4)]
    elif all(b % d for d in range(2, int(b**0.5)+1)) and b > 1:
        mul = [[(x*y) % b for y in range(b)] for x in range(b)]
        add = [[(x+y) % b for y in range(b)] for x in range(b)]
    else:
        raise SystemExit(f"unsupported base {b}")
    inv = [None]*b
    for x in range(1, b):
        for y in range(1, b):
            if mul[x][y] == 1: inv[x] = y
    neg = [next(y for y in range(b) if add[x][y] == 0) for x in range(b)]
    return add, mul, inv, neg

def rref(rows, b):
    add, mul, inv, neg = field(b)
    A = [list(r) for r in rows]
    if not A: return [], []
    ncol = len(A[0]); piv = []; r = 0
    for c in range(ncol):
        p = next((i for i in range(r, len(A)) if A[i][c] != 0), None)
        if p is None: continue
        A[r], A[p] = A[p], A[r]
        iv = inv[A[r][c]]
        A[r] = [mul[iv][x] for x in A[r]]
        for i in range(len(A)):
            if i != r and A[i][c] != 0:
                f = A[i][c]
                A[i] = [add[x][neg[mul[f][y]]] for x, y in zip(A[i], A[r])]
        piv.append(c); r += 1
        if r == len(A): break
    return A[:r], piv

def rank(cols, b):
    # cols: list of column vectors
    if not cols: return 0
    rows = [list(r) for r in zip(*cols)]
    R, piv = rref(rows, b)
    return len(piv)

def nullspace(rows, b, ncol):
    add, mul, inv, neg = field(b)
    R, piv = rref(rows, b)
    free = [c for c in range(ncol) if c not in piv]
    basis = []
    for f in free:
        v = [0]*ncol; v[f] = 1
        for i, p in enumerate(piv):
            v[p] = neg[R[i][f]]
        basis.append(v)
    return basis

def selections(s, T, k):
    for d in itertools.product(range(T+1), repeat=s):
        if sum(d) == k: yield d

def check_primal(G, b, T, m, s, k):
    cols = [[G[r][c] for r in range(m)] for c in range(s*T)]
    n = 0; bad = []
    for d in selections(s, T, k):
        sel = []
        for i in range(s):
            sel += cols[i*T:(i*T)+d[i]]
        n += 1
        if rank(sel, b) < k:
            bad.append(d)
    return n, bad

def rt_weight(v, T, s):
    w = 0
    for i in range(s):
        blk = v[i*T:(i+1)*T]
        last = 0
        for j in range(T):
            if blk[j] != 0: last = j+1
        w += last
    return w

def block_patterns(b, T, j):
    """all block contents whose RT weight is exactly j (1-based index of last nonzero; j=0 -> zero block)"""
    if j == 0:
        yield (0,) * T; return
    for pre in itertools.product(range(b), repeat=j-1):
        for last in range(1, b):
            yield tuple(pre) + (last,) + (0,) * (T - j)

def rt_ball(b, T, s, w):
    """iterate all nonzero vectors of length s*T with RT weight <= w"""
    def comps(i, rem):
        if i == s:
            yield (); return
        for j in range(min(T, rem) + 1):
            for rest in comps(i + 1, rem - j):
                yield (j,) + rest
    for prof in comps(0, w):
        if all(j == 0 for j in prof): continue
        for blocks in itertools.product(*[list(block_patterns(b, T, j)) for j in prof]):
            yield tuple(x for blk in blocks for x in blk)

def check_dual(G, b, T, m, s, k):
    """Dual formulation: strength >= k iff no nonzero y with G y^T = 0 has RT weight <= k.
    Enumerates every nonzero y of RT weight <= k directly (independent of the primal selection test)."""
    add, mul, inv, neg = field(b)
    cols = [[G[r][c] for r in range(m)] for c in range(s * T)]
    checked = 0; bad = []
    for y in rt_ball(b, T, s, k):
        checked += 1
        acc = [0] * m
        for c, yc in enumerate(y):
            if yc:
                acc = [add[a][mul[yc][g]] for a, g in zip(acc, cols[c])]
        if all(a == 0 for a in acc):
            bad.append(y)
            if len(bad) > 5: break
    return checked, bad

def read_matrix(path, label):
    rows = []
    for line in open(path):
        line = line.split('#')[0].strip()
        if not line: continue
        tok = line.split()
        if tok[0] in ('G', 'H'):
            if tok[0] != label: continue
            tok = tok[2:] if tok[1].isdigit() else tok[1:]
        elif label != 'G':
            continue
        if tok and tok[0] in ('matrix', 'row'): continue
        try:
            rows.append([int(x) for x in tok])
        except ValueError:
            continue
    return rows

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('file')
    ap.add_argument('--b', type=int, required=True)
    ap.add_argument('--T', type=int, required=True)
    ap.add_argument('--m', type=int, required=True)
    ap.add_argument('--s', type=int, required=True)
    ap.add_argument('--k', type=int, required=True)
    ap.add_argument('--matrix', default='G', choices=['G', 'H'])
    ap.add_argument('--quiet', action='store_true')
    a = ap.parse_args()
    rows = read_matrix(a.file, a.matrix)
    if a.matrix == 'H':
        if not rows or any(len(r) != a.s*a.T for r in rows):
            print('FAIL: bad H shape'); sys.exit(1)
        G = nullspace(rows, a.b, a.s*a.T)
        # G rows span the left nullspace of H; dimension should be m
    else:
        G = rows
    if len(G) != a.m or any(len(r) != a.s*a.T for r in G):
        print(f'FAIL: expected {a.m} x {a.s*a.T} matrix, got {len(G)} x {[len(r) for r in G]}'); sys.exit(1)
    if any(x < 0 or x >= a.b for r in G for x in r):
        print('FAIL: entry outside field'); sys.exit(1)
    n, bad = check_primal(G, a.b, a.T, a.m, a.s, a.k)
    dchecked, dbad = check_dual(G, a.b, a.T, a.m, a.s, a.k)
    primal_ok = not bad
    dual_ok = not dbad
    ok = primal_ok and dual_ok and (primal_ok == dual_ok)
    if not a.quiet:
        print(f'b={a.b} T={a.T} m={a.m} s={a.s} k={a.k}: selections checked={n}, dependent={len(bad)}'
              + (f', first bad={bad[0]}' if bad else ''))
        print(f'dual: nonzero vectors of RT weight <= {a.k} checked={dchecked}, dual words among them={len(dbad)}'
              + (f', e.g. {dbad[0]}' if dbad else ''))
        print('PASS' if ok else 'FAIL')
    sys.exit(0 if ok else 1)

if __name__ == '__main__':
    main()
