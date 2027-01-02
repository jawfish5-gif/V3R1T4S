# SPDX-License-Identifier: AGPL-3.0-or-later
# Standalone exact-cover counter written from the definition in Propp, arXiv:2206.06472v5.
import json, sys

def count(a, b):
    cells = set()
    m = a + b
    for i in range(-m, m + 1):
        for j in range(-m, m + 1):
            k = 1 - i - j
            if all(-(a - 1) <= x <= b - 1 for x in (j - i, k - j, i - k)):
                cells.add((i, j, k))
    order = sorted(cells)
    total = 0
    weighted = 0

    def adj(p, q):
        return sum(abs(x - y) for x, y in zip(p, q)) == 2

    def options(p):
        out = []
        steps = [(1,-1,0),(0,1,-1),(1,0,-1),(-1,1,0),(0,-1,1),(-1,0,1)]
        nb = [tuple(p[t] + d[t] for t in range(3)) for d in steps]
        for x in range(6):
            for y in range(x + 1, 6):
                q, s = nb[x], nb[y]
                if adj(q, s):
                    tile = (p, q, s)
                    if all(c in cells for c in tile):
                        out.append((tile, 3))
            q = nb[x]
            # A bone with p as an endpoint extends twice in one direction.
            r = tuple(p[t] + 2 * steps[x][t] for t in range(3))
            middle = nb[x + 3] if x < 3 else nb[x - 3]
            for tile in ((p, q, r), (middle, p, q)):
                if all(c in cells for c in tile):
                    canon = tuple(sorted(tile))
                    if (canon, 1) not in out:
                        out.append((canon, 1))
        return out

    opts = {p: options(p) for p in order}
    used = set()

    def rec(pos, w):
        nonlocal total, weighted
        while pos < len(order) and order[pos] in used:
            pos += 1
        if pos == len(order):
            total += 1
            weighted += w
            return
        for tile, tw in opts[order[pos]]:
            if any(c in used for c in tile):
                continue
            used.update(tile)
            rec(pos + 1, w * tw)
            used.difference_update(tile)

    rec(0, 1)
    return total, weighted

def main():
    truth = json.load(open("how-we-built-it/published_oeis.json"))
    for n in range(3, 6):
        for fam, s1, s3 in ((4, "A364416", "A364418"), (3, "A364417", "A364438")):
            got = count(n, 2 * n - fam)
            want = (int(truth[s1][str(n)]), int(truth[s3][str(n)]))
            if got != want:
                print("MISMATCH", n, fam, got, want)
                return 1
            print("exact cover (%d,%d): %s=%d %s=%d OK" % (n, 2*n-fam, s1, got[0], s3, got[1]))
    return 0

if __name__ == "__main__":
    sys.exit(main())
