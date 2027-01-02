#!/usr/bin/env python3
"""Reproduce the GF(4) nonexistence proof. Run from the package folder."""
import hashlib, json, os, pathlib, shutil, subprocess, sys, tempfile, importlib.util

ROOT = pathlib.Path(__file__).resolve().parent.parent
os.chdir(ROOT)
OBJ = "object/result_b4_T2_m5_s11_p1.json"
PINS = {
 "object/result_b4_T2_m5_s11_p1.json": "341f8fe45db964727a4923096b35104683534edc94f364e86ab56dd0ca47ab63",
 "how-we-built-it/exact_ooa_gf4.cpp": "2fdba2419781c10c4595933f9600bd885315d44d72e8ffdf7d01d19a1d853caa",
 "how-we-built-it/independent_dual_prover_gf4.py": "529898b933cfd61fa1fe1d10d0a863ca9c0b4ccf994d07cb48818c7376d63cc9",
 "verify-it-yourself/skeptic_cpsat_prover_gf4.py": "7340750904e5202a28c37fda8c0561e850a2d57ac24f48253f576343afdada8d",
 "verify-it-yourself/witnesses/witness_s10.txt": "ef4c8bc74b8cbfa2e5992e0acdb2c419e3f444c4369521943d81919c62a749ee",
 "verify-it-yourself/witnesses/witness_s10_py.txt": "ef4c8bc74b8cbfa2e5992e0acdb2c419e3f444c4369521943d81919c62a749ee",
 "verify-it-yourself/witnesses/witness_s10_cpsat.txt": "22b944b38765e1f6e2ab4ac5f5cc2dca6caced7f3e869a83cba3ba8e541ee125",
 "verify-it-yourself/verify_ooa.py": "f2631f80572fde6a8b2053601684b11a2bc84c566373c0b079b7a6af4fc4373a"
}
ENV = dict(os.environ, PYTHONDONTWRITEBYTECODE="1")

def fail(msg):
    print("CHECK FAILED:", msg, flush=True)
    raise SystemExit(1)

def sha(p):
    return hashlib.sha256(pathlib.Path(p).read_bytes()).hexdigest()

def run(cmd, seconds=180):
    if shutil.which("nice"):
        cmd = ["nice", "-n", "10"] + cmd
    try:
        return subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                              text=True, timeout=seconds, env=ENV)
    except subprocess.TimeoutExpired:
        fail("timeout: " + " ".join(cmd))

def find_cpsat_python():
    cands = []
    if os.environ.get("CPSAT_PYTHON"):
        cands.append(os.environ["CPSAT_PYTHON"])
    cands += [sys.executable, shutil.which("python3") or "python3"]
    seen = set()
    for c in cands:
        if c in seen: continue
        seen.add(c)
        r = subprocess.run([c, "-c", "import ortools.sat.python.cp_model"],
                           stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, env=ENV)
        if r.returncode == 0:
            return c
    fail("OR-Tools is required for prover 3. Install how-we-built-it/requirements.txt or set CPSAT_PYTHON to a Python interpreter with ortools.")

def verify(path):
    return run([sys.executable, "verify-it-yourself/verify_ooa.py", str(path),
                "--b", "4", "--T", "2", "--m", "5", "--s", "10", "--k", "4"])

def main():
    listed = {}
    for line in pathlib.Path("SHA256SUMS").read_text().splitlines():
        h, name = line.split(None, 1)
        listed[name.strip().lstrip("*")] = h
    for name, h in list(listed.items()) + list(PINS.items()):
        if not os.path.isfile(name) or sha(name) != h:
            fail("SHA-256 mismatch: " + name)
    print("integrity: SHA256SUMS and pinned hashes OK", flush=True)
    o = json.loads(pathlib.Path(OBJ).read_text())
    ok = (o["target_id"] == "mint-linear-ooa-depth-2-to-8" and o["partial_win"] == "p1"
          and o["claim"] == "No linear OOA(4^5, 11, F_4, 2, 4) exists."
          and o["cell"] == {"b":4,"T":2,"m":5,"s":11} and o["k_excluded"] == 4
          and o["mint_before"] == {"constructive_linear_t":2,"linear_lower_bound_t":1}
          and o["mint_after"] == {"linear_lower_bound_t":2,"exact_t":2,"exact_strength_k":3}
          and [c["T"] for c in o["depth_reduction_cells"]] == [3]
          and o["depth_reduction_cells"][0]["exact_t"] == 2)
    if not ok: fail("object content")
    print("object content: OK", flush=True)

    cpsat = find_cpsat_python()
    with tempfile.TemporaryDirectory() as td:
        td = pathlib.Path(td)
        for w in o["witnesses_s10"]:
            r = verify(w["file"])
            print(w["file"] + ":\n" + r.stdout, end="", flush=True)
            if r.returncode != 0 or r.stdout.strip().splitlines()[-1:] != ["PASS"]:
                fail("stored witness " + w["file"])

        orig = [[int(x) for x in l.split()] for l in pathlib.Path(o["witnesses_s10"][0]["file"]).read_text().splitlines() if l.strip()]
        for kind in ("flip", "zero column", "duplicate block"):
            m = [r[:] for r in orig]
            for i in range(5):
                if kind == "zero column": m[i][1] = 0
                if kind == "duplicate block":
                    m[i][2], m[i][3] = m[i][0], m[i][1]
            if kind == "flip": m[0][0] ^= 1
            bad = td / "corrupt.txt"
            bad.write_text("\n".join(" ".join(map(str,r)) for r in m) + "\n")
            r = verify(bad)
            if r.returncode == 0: fail("corrupted witness accepted: " + kind)
            print("corrupted witness (" + kind + "): REJECTED", flush=True)

        cxx = shutil.which("g++") or shutil.which("c++")
        if not cxx: fail("no C++ compiler")
        p1 = str(td / "exact_ooa_gf4")
        r = run([cxx, "-O3", "-std=c++17", o["provers"][0]["file"], "-o", p1])
        if r.returncode: fail("compilation\n" + r.stdout)
        print("compiled prover 1", flush=True)

        marks = [
          {10:None, 11:"total_u_nodes=11685, total_u_sols=88", 12:"total_u_nodes=8486, total_u_sols=0"},
          {10:None, 11:"total_nodes=53765, total_[s,s-5,>=5]_4_codes=1728", 12:"total_nodes=37155, total_[s,s-5,>=5]_4_codes=0"},
          {10:None, 11:None, 12:None},
        ]
        for s in (10, 11, 12):
            for i, pr in enumerate(o["provers"]):
                out = td / f"p{i+1}_s{s}.txt"
                cmd = [p1] if i == 0 else [sys.executable if i == 1 else cpsat, pr["file"]]
                r = run(cmd + [str(s), str(out)])
                print(f"--- prover {i+1}, s={s}, exit={r.returncode}", flush=True)
                print(r.stdout.replace(str(td), "<tmp>"), end="", flush=True)
                desc = f"linear OOA(4^5, {s}, F_4, 2, 4)"
                if s == 10:
                    if r.returncode != 0 or "FOUND" not in r.stdout or desc not in r.stdout:
                        fail(f"prover {i+1}, s={s}")
                    v = verify(out)
                    if v.returncode != 0 or v.stdout.strip().splitlines()[-1:] != ["PASS"]:
                        fail(f"fresh witness prover {i+1}\n" + v.stdout)
                    print(f"fresh s=10 witness, prover {i+1}: verify_ooa.py PASS", flush=True)
                else:
                    want = f"no {desc} exists"
                    if r.returncode != 1 or "PROVEN INFEASIBLE" not in r.stdout or want not in r.stdout:
                        fail(f"prover {i+1}, s={s}")
                    if marks[i][s] and marks[i][s] not in r.stdout:
                        fail(f"unexpected counts, prover {i+1}, s={s}")
    print("Depth reduction: keeping the first 2 columns of each block excludes depth T=3 as well.")
    print("PASS")
    raise SystemExit(0)

if __name__ == "__main__":
    try:
        main()
    except SystemExit as e:
        if e.code != 0:
            print("FAIL")
            raise
    except Exception as e:
        print("CHECK FAILED:", repr(e))
        print("FAIL")
        raise SystemExit(1)
