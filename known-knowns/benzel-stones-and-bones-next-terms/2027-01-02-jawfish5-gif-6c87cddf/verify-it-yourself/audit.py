# SPDX-License-Identifier: AGPL-3.0-or-later
import json, re, hashlib, csv, sys, copy
from pathlib import Path

root = Path(".")
def load(p): return json.loads((root / p).read_text())
def sha(p): return hashlib.sha256((root / p).read_bytes()).hexdigest()
def require(c, msg):
    if not c: raise ValueError(msg)

def parse(line):
    p = line.split()[0]
    require(p in ("PROG_A", "PROG_B"), "bad output line")
    return p[-1], dict(re.findall(r"(\w+)=([^\s]+)", line))

def main():
    mainobj = load("object/00_claim.json")
    truth = load("how-we-built-it/published_oeis.json")
    runs = {}
    for fn in ["batch1.log", "batch2.log", "B_19_34.out"]:
        for line in (root / "how-we-built-it/evidence" / fn).read_text().splitlines():
            if not line.strip(): continue
            p, d = parse(line)
            key = (p, int(d["a"]), int(d["b"]))
            require(key not in runs, "duplicate run")
            require(d["ovf"] == "0", "overflow")
            runs[key] = d
    pairs = sorted({(a,b) for p,a,b in runs})
    for a,b in pairs:
        require(("A",a,b) in runs and ("B",a,b) in runs, "missing paired run")
        x, y = runs["A",a,b], runs["B",a,b]
        require((x["ans1"],x["ans3"]) == (y["ans1"],y["ans3"]), "A/B disagreement")

    missing = []
    for s in ["A364416","A364417","A364418","A364438"]:
        fam = 4 if s in ("A364416","A364418") else 3
        field = "ans1" if s in ("A364416","A364417") else "ans3"
        count = 0
        for ns, v in truth[s].items():
            n = int(ns)
            if ("A",n,2*n-fam) not in runs:
                missing.append(s+"("+ns+")"); continue
            for p in "AB":
                require(runs[p,n,2*n-fam][field] == str(v), "published term mismatch "+s+"("+ns+")")
            count += 1
        print("%s: both programs reproduce %d of %d published terms" % (s,count,len(truth[s])))
        print("  mod 16:", ", ".join("%s:%d" % (n,int(v)%16) for n,v in truth[s].items()))
    require(sorted(missing) == sorted(["A364416(20)","A364417(19)"]), "unexpected missing terms")
    print("not reproduced because of memory limits:", ", ".join(sorted(missing)))

    expected = [("A364418",18,32),("A364438",18,33),("A364418",19,34)]
    require(len(mainobj["terms"]) == 3 and mainobj["tier"] == "p1", "main object mismatch")
    for idx,(s,n,b) in enumerate(expected):
        d = load("object/%s_%d.json" % (s,n))
        t = mainobj["terms"][idx]
        a, bb = runs["A",n,b], runs["B",n,b]
        v = int(d["value"])
        require(d["sequence"] == s and d["n"] == n and d["benzel"] == [n,b], "term identity")
        require(t == {"sequence":s,"n":n,"value":str(v)}, "combined object mismatch")
        require(str(v) == a["ans3"] == bb["ans3"], "claimed value differs from saved runs")
        require(d["unweighted"] == a["ans1"] == bb["ans1"], "control mismatch")
        for p, r in (("A",a),("B",bb)):
            pp, dd = parse(d["program_"+p])
            require(pp == p and dd == r, "per-term output mismatch")
            require(d["runtime_%s_seconds" % p] == float(r["sec"]), "runtime mismatch")
        require(str(n) not in truth[s], "term already published")
        ref = int(truth[s][str(n-8)]) % 16
        require(v % 16 == d["mod16"] == ref, "mod-16 mismatch")
        if n == 18:
            pattern = [4,4,12,12,4,12,12,4] if s == "A364418" else [14,6,10,2,6,14,2,10]
        else:
            pattern = [4,4,12,12,4,12,12,4]
        start = 5 if s == "A364418" else 4
        require(v % 16 == pattern[(n-start)%8], "Propp pattern mismatch")
        print("%s(%d) = %s: A=B, mod 16 = %d (expected %d)" % (s,n,v,v%16,ref))

    # Modular checks: the recorded A runs follow the order 1000000007, 998244353.
    counts = {}
    checked = 0
    for line in (root/"how-we-built-it/evidence/mod_validation.log").read_text().splitlines():
        if not line.startswith("PROG_"): continue
        p,d = parse(line)
        k=(p,int(d["a"]),int(d["b"]))
        i=counts.get(k,0); counts[k]=i+1
        mod=int(d["mod"]) if p=="B" else [1000000007,998244353][i]
        value=int(d["ans1"] if p=="B" else d["ans3"])
        require(value == int(runs["A",k[1],k[2]]["ans3"]) % mod, "modular mismatch")
        checked += 1
    print("modular validation: %d runs match" % checked)

    for name,h in mainobj["source_sha256"].items():
        require(sha("how-we-built-it/"+name) == h, "source hash mismatch "+name)
    rows=list(csv.DictReader(open("INDEX.csv",newline="")))
    require(len(rows)==1, "INDEX.csv row count")
    row=rows[0]
    require(row["target_id"]=="benzel-stones-and-bones-next-terms","target mismatch")
    require(row["file"]=="object/00_claim.json" and row["sha256"]==sha(row["file"]),"INDEX hash mismatch")
    print("saved evidence and index: OK")

if __name__ == "__main__":
    try:
        main()
    except Exception as e:
        print("CHECK FAILED:",e)
        sys.exit(1)
