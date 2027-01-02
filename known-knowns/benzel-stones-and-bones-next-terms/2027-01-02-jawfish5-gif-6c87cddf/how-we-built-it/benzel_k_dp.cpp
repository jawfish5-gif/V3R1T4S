#include <bits/stdc++.h>
#include <thread>
#include <mutex>
using namespace std;

// Independent base-10^9 big unsigned integer (12 limbs = 108 decimal digits, > 358 bits)
struct DecBig {
    static constexpr uint32_t BASE = 1000000000U;
    uint32_t d[12] = {0};
    static DecBig one() { DecBig r; r.d[0] = 1; return r; }
    bool add_mul(const DecBig& o, uint64_t m) {
        uint64_t carry = 0;
        for (int i = 0; i < 12; ++i) {
            uint64_t s = (uint64_t)d[i] + (uint64_t)o.d[i] * m + carry;
            d[i] = (uint32_t)(s % BASE);
            carry = s / BASE;
        }
        return carry != 0;
    }
    string to_dec() const {
        int hi = 11;
        while (hi > 0 && d[hi] == 0) hi--;
        string s = to_string(d[hi]);
        for (int i = hi - 1; i >= 0; --i) {
            string c = to_string(d[i]);
            while (c.size() < 9) c = "0" + c;
            s += c;
        }
        return s;
    }
};

struct U64ModVal {
    uint64_t v = 0;
    static uint64_t MOD; // 0 = exact uint64_t with overflow check; >0 = modulo prime
    static U64ModVal one() { return {1}; }
    bool add_mul(const U64ModVal& o, uint64_t m1, uint64_t /*m3*/) {
        if (MOD == 0) {
            unsigned __int128 s = (unsigned __int128)v + (unsigned __int128)o.v * m1;
            if (s > UINT64_MAX) return true;
            v = (uint64_t)s;
            return false;
        } else {
            unsigned __int128 s = (unsigned __int128)v + (unsigned __int128)o.v * (m1 % MOD);
            v = (uint64_t)(s % MOD);
            return false;
        }
    }
    string str1() const { return to_string(v); }
    string str3() const { return "-"; }
};
uint64_t U64ModVal::MOD = 0;

struct PairBigVal {
    uint64_t v1 = 0;
    DecBig v3;
    static PairBigVal one() { PairBigVal r; r.v1 = 1; r.v3 = DecBig::one(); return r; }
    bool add_mul(const PairBigVal& o, uint64_t m1, uint64_t m3) {
        unsigned __int128 s1 = (unsigned __int128)v1 + (unsigned __int128)o.v1 * m1;
        bool ovf = (s1 > UINT64_MAX);
        v1 = (uint64_t)s1;
        ovf |= v3.add_mul(o.v3, m3);
        return ovf;
    }
    string str1() const { return to_string(v1); }
    string str3() const { return v3.to_dec(); }
};

// Complex-plane geometry in Z[omega], where omega = e^{2*pi*i/3} = -1/2 + i*sqrt(3)/2.
// Represent z = x + y*omega as pair (x, y) in R^2 scaled:
//   Re(z) = x - y/2  =>  2*Re(z) = 2x - y
//   Im(z) = y*sqrt(3)/2 => (2/sqrt(3))*Im(z) = y
// Cross product Im(conj(u)*v) * (2/sqrt(3)) = u_x * v_y - u_y * v_x!
// Because det([1, -1/2; 0, sqrt(3)/2]) = sqrt(3)/2 > 0, the standard integer 2D cross product
// cross((x1,y1), (x2,y2)) = x1*y2 - y1*x2 has the EXACT same sign as the Euclidean 2D cross product!
struct Pt { long long x, y; };
static inline Pt sub_pt(Pt a, Pt b) { return {a.x - b.x, a.y - b.y}; }
static inline long long cross_pt(Pt a, Pt b) { return a.x * b.y - a.y * b.x; }

// Enclosing hexagon of the (a, b)-benzel in Propp (arXiv:2206.06472 Sec 2):
// Vertices in CCW order (using omega^2 = -1 - omega):
//   V0 = b + a*omega                 = (b, a)
//   V1 = -a - b*omega                = (-a, -b)  -- wait, let's sort by angle to be 100% sure of CCW order!
// All 6 vertices from Propp:
//   a*w + b       = (b, a)
//   -a*w^2 - b    = (a - b, a)
//   a*w^2 + b*w   = (-a, b - a)
//   -a - b*w      = (-a, -b)
//   a + b*w^2     = (a - b, -b)
//   -a*w - b*w^2  = (b, b - a)
// A unit hexagonal cell centered at alpha = (x, y) in Z[omega] has its 6 corners at
// alpha + (1/3)*{ (2,1), (1,2), (-1,1), (-2,-1), (-1,-2), (1,-1) } — i.e., in 3x scaled coords:
// 3*alpha + { (2,1), (1,2), (-1,1), (-2,-1), (-1,-2), (1,-1) }.
// The cell lies FULLY INSIDE the closed hexagon iff all 6 corners lie inside or on the boundary!
static vector<Pt> build_benzel_complex(int a, int b) {
    vector<Pt> verts = {
        {b, a},
        {a - b, a},
        {-a, b - a},
        {-a, -b},
        {a - b, -b},
        {b, b - a}
    };
    // Sort vertices in strict CCW order around origin using atan2 on Euclidean coords (2x-y, y*sqrt(3))
    sort(verts.begin(), verts.end(), [](Pt p, Pt q) {
        double ap = atan2((double)p.y * 1.7320508075688772, (double)(2 * p.x - p.y));
        double aq = atan2((double)q.y * 1.7320508075688772, (double)(2 * q.x - q.y));
        return ap < aq;
    });
    // Unit hexagon centered at alpha = (x,y) in sublattice x+y ≡ 1 (mod 3) has
    // 6 corners at alpha + { (1,0), (0,1), (-1,0), (0,-1), (1,1), (-1,-1) } (wait: in Z[omega],
    // vertices of the hexagon dual to triangular lattice of spacing sqrt(3) are at alpha ± 1, alpha ± w, alpha ± w^2,
    // i.e. ±(1,0), ±(0,1), ±(-1,-1) = {(1,0),(0,1),(-1,-1),(-1,0),(0,-1),(1,1)}!).
    const Pt corners[6] = {{1,0},{0,1},{-1,-1},{-1,0},{0,-1},{1,1}};
    const vector<Pt>& V3 = verts;

    auto point_in_hex = [&](Pt p) -> bool {
        for (int i = 0; i < 6; ++i) {
            Pt A = V3[i], B = V3[(i + 1) % 6];
            if (cross_pt(sub_pt(B, A), sub_pt(p, A)) < 0) return false;
        }
        return true;
    };

    vector<Pt> cells;
    int M = a + b + 2;
    for (int x = -M; x <= M; ++x) {
        for (int y = -M; y <= M; ++y) {
            if (((x + y) % 3 + 3) % 3 != 1) continue;
            bool all_in = true;
            for (int c = 0; c < 6; ++c) {
                if (!point_in_hex({x + corners[c].x, y + corners[c].y})) {
                    all_in = false;
                    break;
                }
            }
            if (all_in) cells.push_back({x, y});
        }
    }
    return cells;
}

static inline uint64_t splitmix64(uint64_t x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}

template<typename ValT>
struct TableB {
    static constexpr uint64_t EMPTY = ~0ULL;
    vector<uint64_t> ks;
    vector<ValT> vs;
    size_t mask = 0, cnt = 0;
    void init(size_t cap) { ks.assign(cap, EMPTY); vs.assign(cap, ValT{}); mask = cap - 1; cnt = 0; }
    void free_mem() { vector<uint64_t>().swap(ks); vector<ValT>().swap(vs); mask = 0; cnt = 0; }
    void grow() {
        TableB nt; nt.init((mask + 1) * 2);
        for (size_t i = 0; i <= mask; ++i)
            if (ks[i] != EMPTY) nt.add(ks[i], splitmix64(ks[i]) >> 4, vs[i], 1, 1);
        ks.swap(nt.ks); vs.swap(nt.vs); mask = nt.mask; cnt = nt.cnt;
    }
    bool add(uint64_t k, uint64_t h, const ValT& v, uint64_t m1, uint64_t m3) {
        if ((cnt + 1) * 10 >= (mask + 1) * 7) grow();
        size_t i = h & mask;
        while (ks[i] != EMPTY) {
            if (ks[i] == k) return vs[i].add_mul(v, m1, m3);
            i = (i + 1) & mask;
        }
        ks[i] = k; vs[i] = ValT{}; cnt++;
        return vs[i].add_mul(v, m1, m3);
    }
};

struct Mask192 {
    uint64_t b[3] = {0, 0, 0};
    inline bool get(int p) const { return (b[p >> 6] >> (p & 63)) & 1ULL; }
    inline void set(int p) { b[p >> 6] |= (1ULL << (p & 63)); }
    inline bool no_overlap(const Mask192& o) const {
        return ((b[0] & o.b[0]) | (b[1] & o.b[1]) | (b[2] & o.b[2])) == 0ULL;
    }
    inline void add_bits(const Mask192& o) { b[0] |= o.b[0]; b[1] |= o.b[1]; b[2] |= o.b[2]; }
    inline Mask192 with_bits(const Mask192& o) const { return {{b[0]|o.b[0], b[1]|o.b[1], b[2]|o.b[2]}}; }
};

struct PrunerB {
    int n_cells = 0;
    vector<vector<Mask192>> opts;
    bool dfs(Mask192 st, int& nodes, int lim) const {
        while (true) {
            int bc = -1, bcnt = 99;
            bool prop = false;
            for (int c = 0; c < n_cells; ++c) {
                if (st.get(c)) continue;
                int cnt = 0; const Mask192* one = nullptr;
                for (const auto& m : opts[c]) {
                    if (st.no_overlap(m)) { cnt++; one = &m; if (cnt >= bcnt) break; }
                }
                if (cnt == 0) return false;
                if (cnt == 1) { st.add_bits(*one); prop = true; break; }
                if (cnt < bcnt) { bcnt = cnt; bc = c; }
            }
            if (prop) continue;
            if (bc == -1) return true;
            if (++nodes > lim) return true;
            for (const auto& m : opts[bc]) {
                if (st.no_overlap(m)) {
                    if (dfs(st.with_bits(m), nodes, lim)) return true;
                }
            }
            return false;
        }
    }
    bool ok(uint64_t s0, int lim) const {
        if (n_cells <= 0) return true;
        Mask192 st; st.b[0] = s0; int nodes = 0;
        return dfs(st, nodes, lim);
    }
};

template<typename ValT>
struct SolverB {
    int a, b, hrows, nlim, nthreads;
    vector<Pt> cells;
    vector<int> row_start;
    struct Pl { uint64_t rel; bool stone; };
    vector<vector<Pl>> place;
    vector<PrunerB> p1, pH;
    int N = 0, R = 0;

    // Independent sweep order in Z[omega]:
    // Notice in barycentric coords: i + j*w + k*w^2 = (i-k) + (j-k)*w = (x, y) with i+j+k=1
    // => 3k = 1 - x - y, 3i = 1 + 2x - y, 3j = 1 - x + 2y.
    // Sweep by primary = (-x - y) ascending (= k ascending!), secondary = (2x - y) descending (= i descending!)
    static inline long long prim_key(Pt p) { return -(p.x + p.y); }
    static inline long long sec_key(Pt p) { return -(2 * p.x - p.y); }

    void build_pruner(const vector<array<int, 3>>& all_t, int h, vector<PrunerB>& out) {
        out.resize(R + 1);
        if (h <= 0) return;
        for (int r = 1; r < R; ++r) {
            int u0 = row_start[r], u_end = row_start[min(R, r + h)];
            while (u_end > u0) {
                int mr = 0;
                for (auto& t : all_t)
                    if (t[0] >= u0 && (t[0] < u_end || t[1] < u_end || t[2] < u_end)) mr = max(mr, t[2] - u0);
                if (mr < 192) break;
                u_end--;
            }
            out[r].n_cells = u_end - u0;
            out[r].opts.assign(u_end - u0, {});
            for (auto& t : all_t) {
                if (t[0] < u0) continue;
                if (t[0] >= u_end && t[1] >= u_end && t[2] >= u_end) continue;
                Mask192 m; m.set(t[0]-u0); m.set(t[1]-u0); m.set(t[2]-u0);
                for (int c = 0; c < 3; ++c)
                    if (t[c] >= u0 && t[c] < u_end) out[r].opts[t[c]-u0].push_back(m);
            }
        }
    }

    void build() {
        cells = build_benzel_complex(a, b);
        sort(cells.begin(), cells.end(), [](Pt p, Pt q) {
            if (prim_key(p) != prim_key(q)) return prim_key(p) < prim_key(q);
            return sec_key(p) < sec_key(q);
        });
        N = (int)cells.size();
        map<pair<long long, long long>, int> idx;
        for (int u = 0; u < N; ++u) idx[{cells[u].x, cells[u].y}] = u;

        for (int u = 0; u < N; ++u)
            if (u == 0 || prim_key(cells[u]) != prim_key(cells[u-1])) row_start.push_back(u);
        row_start.push_back(N);
        R = (int)row_start.size() - 1;

        // 5 prototiles in Z[omega] lattice vectors:
        // Unit steps in Z[omega]: e1=(1,0), e2=(0,1), e3=(1,1) [note |1+w| = |-w^2| = 1!]
        // Bones: 3 collinear along e1, e2, e3
        // Stones: unit triangles {(0,0),(1,0),(1,1)} and {(0,0),(0,1),(1,1)}
        struct TDef { bool stone; Pt d[3]; };
        // Sublattice neighbor steps: e1=(2,1), e2=(-1,1), e3=(1,2) [note e1+e2 = (1,2) = e3!]
        TDef tdefs[5] = {
            {false, {{0,0},{2,1},{4,2}}},     // bone along e1
            {false, {{0,0},{-1,1},{-2,2}}},   // bone along e2
            {false, {{0,0},{1,2},{2,4}}},     // bone along e3
            {true,  {{0,0},{2,1},{1,2}}},     // stone 1 (0, e1, e3)
            {true,  {{0,0},{-1,1},{1,2}}},    // stone 2 (0, e2, e3)
        };
        place.resize(N);
        vector<array<int, 3>> all_t;
        for (int u = 0; u < N; ++u) {
            for (int t = 0; t < 5; ++t) {
                int ids[3]; bool ok = true;
                for (int c = 0; c < 3; ++c) {
                    auto it = idx.find({cells[u].x + tdefs[t].d[c].x, cells[u].y + tdefs[t].d[c].y});
                    if (it == idx.end()) { ok = false; break; }
                    ids[c] = it->second;
                }
                if (!ok) continue;
                sort(ids, ids + 3);
                if (ids[2] - ids[0] >= 63) { cerr << "ERROR B: span>=63\n"; exit(2); }
                uint64_t rmask = (1ULL << 0) | (1ULL << (ids[1] - ids[0])) | (1ULL << (ids[2] - ids[0]));
                place[ids[0]].push_back({rmask, tdefs[t].stone});
                all_t.push_back({ids[0], ids[1], ids[2]});
            }
        }
        sort(all_t.begin(), all_t.end());
        all_t.erase(unique(all_t.begin(), all_t.end()), all_t.end());
        for (int u = 0; u < N; ++u) {
            sort(place[u].begin(), place[u].end(), [](const Pl& x, const Pl& y){ return x.rel < y.rel; });
            place[u].erase(unique(place[u].begin(), place[u].end(), [](const Pl& x, const Pl& y){ return x.rel == y.rel; }), place[u].end());
        }
        build_pruner(all_t, 1, p1);
        build_pruner(all_t, hrows, pH);
    }

    static constexpr int SHARDS = 16;

    void row_dfs(int u, int u_end, unsigned __int128 st, const ValT& bv, uint64_t m3,
                 vector<pair<uint64_t, pair<ValT, uint64_t>>>& buf) const {
        while (u < u_end && ((st & 1) != 0)) { st >>= 1; u++; }
        if (u >= u_end) { buf.push_back({(uint64_t)st, {bv, m3}}); return; }
        for (const auto& p : place[u]) {
            if ((st & (unsigned __int128)p.rel) == 0) {
                row_dfs(u + 1, u_end, (st | (unsigned __int128)p.rel) >> 1, bv, p.stone ? (m3 * 3ULL) : m3, buf);
            }
        }
    }

    void run(bool verbose) {
        auto t0 = chrono::steady_clock::now();
        vector<pair<uint64_t, ValT>> cur;
        cur.push_back({0ULL, ValT::one()});
        size_t peak = 1; int peak_r = 0;
        bool ovf = false;

        for (int r = 0; r < R; ++r) {
            int u0 = row_start[r], u1 = row_start[r + 1];
            array<TableB<ValT>, SHARDS> sh;
            size_t icap = max<size_t>(64, 1ULL << min<int>(22, (int)log2(max<size_t>(64, cur.size() * 2 / SHARDS))));
            for (int s = 0; s < SHARDS; ++s) sh[s].init(icap);
            array<mutex, SHARDS> mtx;
            atomic<bool> of{false};

            int nt = (cur.size() < 1500) ? 1 : nthreads;
            auto w_exp = [&](int tid) {
                size_t ch = (cur.size() + nt - 1) / nt;
                size_t lo = tid * ch, hi = min(cur.size(), lo + ch);
                vector<pair<uint64_t, pair<ValT, uint64_t>>> buf; buf.reserve(512);
                array<vector<tuple<uint64_t, uint64_t, ValT, uint64_t>>, SHARDS> sb;
                auto flush = [&](int s) {
                    if (sb[s].empty()) return;
                    lock_guard<mutex> lk(mtx[s]);
                    for (auto& [k, h, v, m3] : sb[s])
                        if (sh[s].add(k, h, v, 1, m3)) of.store(true, memory_order_relaxed);
                    sb[s].clear();
                };
                for (size_t i = lo; i < hi; ++i) {
                    buf.clear();
                    row_dfs(u0, u1, (unsigned __int128)cur[i].first, cur[i].second, 1, buf);
                    for (auto& [k, vm] : buf) {
                        uint64_t h = splitmix64(k);
                        int s = (int)(h & (SHARDS - 1));
                        sb[s].push_back({k, h >> 4, vm.first, vm.second});
                        if (sb[s].size() >= 256) flush(s);
                    }
                }
                for (int s = 0; s < SHARDS; ++s) flush(s);
            };
            if (nt == 1) w_exp(0);
            else {
                vector<thread> th;
                for (int t = 0; t < nt; ++t) th.emplace_back(w_exp, t);
                for (auto& x : th) x.join();
            }
            if (of.load()) ovf = true;
            vector<pair<uint64_t, ValT>>().swap(cur);

            size_t raw = 0;
            for (int s = 0; s < SHARDS; ++s) raw += sh[s].cnt;

            vector<vector<pair<uint64_t, ValT>>> kept(SHARDS);
            int nt_p = (raw < 1500) ? 1 : nthreads;
            auto w_prn = [&](int tid) {
                for (int s = tid; s < SHARDS; s += nt_p) {
                    auto& tb = sh[s];
                    kept[s].reserve(tb.cnt / 4 + 1);
                    for (size_t i = 0; i <= tb.mask; ++i) {
                        if (tb.ks[i] == TableB<ValT>::EMPTY) continue;
                        bool ok = true;
                        if (hrows > 0 && r + 1 < R) {
                            ok = p1[r + 1].ok(tb.ks[i], 32);
                            if (ok && hrows >= 2) ok = pH[r + 1].ok(tb.ks[i], nlim);
                        }
                        if (ok) kept[s].push_back({tb.ks[i], tb.vs[i]});
                    }
                    tb.free_mem();
                }
            };
            if (nt_p == 1) w_prn(0);
            else {
                vector<thread> th;
                for (int t = 0; t < nt_p; ++t) th.emplace_back(w_prn, t);
                for (auto& x : th) x.join();
            }
            size_t tk = 0;
            for (int s = 0; s < SHARDS; ++s) tk += kept[s].size();
            cur.reserve(tk);
            for (int s = 0; s < SHARDS; ++s) {
                cur.insert(cur.end(), kept[s].begin(), kept[s].end());
                vector<pair<uint64_t, ValT>>().swap(kept[s]);
            }
            if (cur.size() > peak) { peak = cur.size(); peak_r = r + 1; }
            if (verbose) {
                cerr << "  [B] row " << r << "/" << R << " (w=" << (u1-u0) << "): raw=" << raw
                     << " kept=" << cur.size() << "\n" << flush;
            }
        }
        auto t1 = chrono::steady_clock::now();
        double sec = chrono::duration<double>(t1 - t0).count();
        ValT ans{};
        for (auto& [k, v] : cur) if (k == 0ULL) ans = v;
        cout << "PROG_B a=" << a << " b=" << b << " h=" << hrows << " nlim=" << nlim
             << " N=" << N << " peak=" << peak << "@r=" << peak_r
             << " sec=" << fixed << setprecision(3) << sec
             << " ovf=" << ovf << " mod=" << U64ModVal::MOD
             << " ans1=" << ans.str1() << " ans3=" << ans.str3() << "\n" << flush;
    }
};

int main(int argc, char** argv) {
    if (argc < 6) { cerr << "Usage: benzel_k_dp a b mode(u64|both|modP) hrows nlim [threads=2] [verbose=0]\n"; return 1; }
    int a = atoi(argv[1]), b = atoi(argv[2]);
    string mode = argv[3];
    int hrows = atoi(argv[4]), nlim = atoi(argv[5]);
    int nt = (argc >= 7) ? atoi(argv[6]) : 2;
    bool verb = (argc >= 8) ? (atoi(argv[7]) != 0) : false;
    if (mode == "u64") {
        U64ModVal::MOD = 0;
        SolverB<U64ModVal> s{a, b, hrows, nlim, nt};
        s.build(); s.run(verb);
    } else if (mode.rfind("mod", 0) == 0) {
        U64ModVal::MOD = stoull(mode.substr(3));
        SolverB<U64ModVal> s{a, b, hrows, nlim, nt};
        s.build(); s.run(verb);
    } else {
        SolverB<PairBigVal> s{a, b, hrows, nlim, nt};
        s.build(); s.run(verb);
    }
    return 0;
}
