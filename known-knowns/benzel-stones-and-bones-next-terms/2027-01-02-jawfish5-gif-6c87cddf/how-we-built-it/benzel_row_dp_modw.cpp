#include <bits/stdc++.h>
#include <thread>
#include <mutex>
using namespace std;

struct U64Val {
    uint64_t v = 0;
    static U64Val one() { return {1}; }
    bool add_mul(const U64Val& o, uint64_t m1, uint64_t /*m3*/) {
        unsigned __int128 s = (unsigned __int128)v + (unsigned __int128)o.v * m1;
        if (s > UINT64_MAX) return true;
        v = (uint64_t)s;
        return false;
    }
    string str1() const { return to_string(v); }
    string str3() const { return "-"; }
};

struct U384 {
    uint64_t w[6] = {0,0,0,0,0,0};
    bool is_zero() const { return (w[0]|w[1]|w[2]|w[3]|w[4]|w[5]) == 0; }
    bool add_mul(const U384& o, uint64_t m) {
        unsigned __int128 c = 0;
        for (int i = 0; i < 6; ++i) {
            unsigned __int128 s = (unsigned __int128)w[i] + (unsigned __int128)o.w[i] * m + c;
            w[i] = (uint64_t)s; c = s >> 64;
        }
        return c != 0;
    }
    string to_dec() const {
        U384 tmp = *this;
        if (tmp.is_zero()) return "0";
        string s;
        while (!tmp.is_zero()) {
            unsigned __int128 rem = 0;
            for (int i = 5; i >= 0; --i) {
                unsigned __int128 cur = (rem << 64) | tmp.w[i];
                tmp.w[i] = (uint64_t)(cur / 1000000000ULL);
                rem = cur % 1000000000ULL;
            }
            string chunk = to_string((uint64_t)rem);
            if (!tmp.is_zero()) while (chunk.size() < 9) chunk = "0" + chunk;
            s = chunk + s;
        }
        return s;
    }
};

struct BothVal {
    uint64_t v1 = 0;
    U384 v3;
    static BothVal one() { BothVal r; r.v1 = 1; r.v3.w[0] = 1; return r; }
    bool add_mul(const BothVal& o, uint64_t m1, uint64_t m3) {
        unsigned __int128 s1 = (unsigned __int128)v1 + (unsigned __int128)o.v1 * m1;
        bool ovf = (s1 > UINT64_MAX);
        v1 = (uint64_t)s1;
        ovf |= v3.add_mul(o.v3, m3);
        return ovf;
    }
    string str1() const { return to_string(v1); }
    string str3() const { return v3.to_dec(); }
};

struct ModWVal {
    uint64_t v = 0;
    static uint64_t MOD;
    static ModWVal one() { return {1 % MOD}; }
    bool add_mul(const ModWVal& o, uint64_t /*m1*/, uint64_t m3) {
        unsigned __int128 s = (unsigned __int128)v + (unsigned __int128)o.v * (m3 % MOD);
        v = (uint64_t)(s % MOD);
        return false;
    }
    string str1() const { return "-"; }
    string str3() const { return to_string(v); }
};
uint64_t ModWVal::MOD = 0;

struct Bits192 {
    uint64_t w[3] = {0, 0, 0};
    inline bool test(int bit) const { return (w[bit >> 6] >> (bit & 63)) & 1ULL; }
    inline void set_bit(int bit) { w[bit >> 6] |= (1ULL << (bit & 63)); }
    inline bool disjoint(const Bits192& o) const {
        return ((w[0] & o.w[0]) | (w[1] & o.w[1]) | (w[2] & o.w[2])) == 0ULL;
    }
    inline void merge_or(const Bits192& o) { w[0] |= o.w[0]; w[1] |= o.w[1]; w[2] |= o.w[2]; }
    inline Bits192 or_with(const Bits192& o) const { return {{w[0]|o.w[0], w[1]|o.w[1], w[2]|o.w[2]}}; }
};

static inline uint64_t hash64(uint64_t x) {
    x ^= x >> 30; x *= 0xbf58476d1ce4e5b9ULL;
    x ^= x >> 27; x *= 0x94d049bb133111ebULL;
    x ^= x >> 31; return x;
}

template<typename ValT>
struct FlatMap {
    static constexpr uint64_t EMPTY = ~0ULL;
    vector<uint64_t> keys;
    vector<ValT> vals;
    size_t mask = 0, count = 0;
    FlatMap(size_t cap = 64) { init(cap); }
    void init(size_t cap) {
        keys.assign(cap, EMPTY);
        vals.assign(cap, ValT{});
        mask = cap - 1; count = 0;
    }
    void shrink_and_clear() {
        vector<uint64_t>().swap(keys);
        vector<ValT>().swap(vals);
        mask = 0; count = 0;
    }
    void rehash(size_t new_cap) {
        FlatMap nm(new_cap);
        for (size_t i = 0; i <= mask; ++i)
            if (keys[i] != EMPTY) nm.add_hashed(keys[i], hash64(keys[i]) >> 4, vals[i], 1, 1);
        keys.swap(nm.keys); vals.swap(nm.vals);
        mask = nm.mask; count = nm.count;
    }
    bool add_hashed(uint64_t key, uint64_t h, const ValT& v, uint64_t m1, uint64_t m3) {
        if ((count + 1) * 10 >= (mask + 1) * 7) rehash((mask + 1) * 2);
        size_t idx = h & mask;
        while (keys[idx] != EMPTY) {
            if (keys[idx] == key) return vals[idx].add_mul(v, m1, m3);
            idx = (idx + 1) & mask;
        }
        keys[idx] = key;
        vals[idx] = ValT{};
        count++;
        return vals[idx].add_mul(v, m1, m3);
    }
};

struct Cell { int i, j, k; };
struct Placement { uint64_t rel_mask; bool is_stone; };

struct RowLookahead {
    int n_cells = 0;
    vector<vector<Bits192>> cover_opts;

    bool mrv_dfs(Bits192 st, int& nodes, int lim) const {
        while (true) {
            int best_c = -1, best_cnt = 100;
            bool propagated = false;
            for (int c = 0; c < n_cells; ++c) {
                if (st.test(c)) continue;
                int cnt = 0;
                const Bits192* only = nullptr;
                for (const auto& tm : cover_opts[c]) {
                    if (st.disjoint(tm)) {
                        cnt++;
                        only = &tm;
                        if (cnt >= best_cnt) break;
                    }
                }
                if (cnt == 0) return false;
                if (cnt == 1) { st.merge_or(*only); propagated = true; break; }
                if (cnt < best_cnt) { best_cnt = cnt; best_c = c; }
            }
            if (propagated) continue;
            if (best_c == -1) return true;
            if (++nodes > lim) return true; // SOUND
            for (const auto& tm : cover_opts[best_c]) {
                if (st.disjoint(tm)) {
                    if (mrv_dfs(st.or_with(tm), nodes, lim)) return true;
                }
            }
            return false;
        }
    }

    bool feasible(uint64_t st0, int lim) const {
        if (n_cells <= 0) return true;
        Bits192 st; st.w[0] = st0;
        int nodes = 0;
        return mrv_dfs(st, nodes, lim);
    }
};

template<typename ValT>
struct SolverA {
    int a, b, hrows, nlim, nthreads;
    vector<Cell> cells;
    vector<int> row_start;
    vector<vector<Placement>> place;
    vector<RowLookahead> la1, laH;
    int N = 0, R = 0;

    void build_la(const vector<array<int, 3>>& all_tiles, int h, vector<RowLookahead>& out) {
        out.resize(R + 1);
        if (h <= 0) return;
        for (int r = 1; r < R; ++r) {
            int u0 = row_start[r];
            int u_end = row_start[min(R, r + h)];
            while (u_end > u0) {
                int max_rel = 0;
                for (auto& tri : all_tiles) {
                    if (tri[0] >= u0 && (tri[0] < u_end || tri[1] < u_end || tri[2] < u_end))
                        max_rel = max(max_rel, tri[2] - u0);
                }
                if (max_rel < 192) break;
                u_end--;
            }
            auto& la = out[r];
            la.n_cells = u_end - u0;
            la.cover_opts.assign(la.n_cells, {});
            for (auto& tri : all_tiles) {
                if (tri[0] < u0) continue;
                if (tri[0] >= u_end && tri[1] >= u_end && tri[2] >= u_end) continue;
                Bits192 bm;
                bm.set_bit(tri[0] - u0); bm.set_bit(tri[1] - u0); bm.set_bit(tri[2] - u0);
                for (int c = 0; c < 3; ++c)
                    if (tri[c] >= u0 && tri[c] < u_end) la.cover_opts[tri[c] - u0].push_back(bm);
            }
        }
    }

    void build() {
        int M = a + b;
        for (int i = -M; i <= M; ++i)
            for (int j = -M; j <= M; ++j) {
                int k = 1 - i - j;
                int d1 = j - i, d2 = k - j, d3 = i - k;
                if (d1 >= -(a-1) && d1 <= b-1 && d2 >= -(a-1) && d2 <= b-1 && d3 >= -(a-1) && d3 <= b-1)
                    cells.push_back({i, j, k});
            }
        N = (int)cells.size();
        map<pair<int,int>, int> idx;
        for (int u = 0; u < N; ++u) idx[{cells[u].i, cells[u].j}] = u;

        for (int u = 0; u < N; ++u)
            if (u == 0 || cells[u].i != cells[u-1].i) row_start.push_back(u);
        row_start.push_back(N);
        R = (int)row_start.size() - 1;

        struct TileDef { bool stone; int d[3][2]; };
        TileDef tiles[5] = {
            {false, {{0,0},{1,-1},{2,-2}}},
            {false, {{0,0},{0,1},{0,2}}},
            {false, {{0,0},{1,0},{2,0}}},
            {true,  {{0,0},{-1,1},{-1,0}}},
            {true,  {{0,0},{1,-1},{1,0}}},
        };
        place.resize(N);
        vector<array<int, 3>> all_tiles;
        for (int u = 0; u < N; ++u) {
            int i = cells[u].i, j = cells[u].j;
            for (int t = 0; t < 5; ++t) {
                int ids[3]; bool ok = true;
                for (int c = 0; c < 3; ++c) {
                    auto it = idx.find({i + tiles[t].d[c][0], j + tiles[t].d[c][1]});
                    if (it == idx.end()) { ok = false; break; }
                    ids[c] = it->second;
                }
                if (!ok) continue;
                sort(ids, ids + 3);
                if (ids[2] - ids[0] >= 63) { cerr << "ERROR: span>=63\n"; exit(2); }
                uint64_t rmask = (1ULL << 0) | (1ULL << (ids[1] - ids[0])) | (1ULL << (ids[2] - ids[0]));
                place[ids[0]].push_back({rmask, tiles[t].stone});
                all_tiles.push_back({ids[0], ids[1], ids[2]});
            }
        }
        sort(all_tiles.begin(), all_tiles.end());
        all_tiles.erase(unique(all_tiles.begin(), all_tiles.end()), all_tiles.end());
        for (int u = 0; u < N; ++u) {
            sort(place[u].begin(), place[u].end(), [](const Placement& x, const Placement& y){ return x.rel_mask < y.rel_mask; });
            place[u].erase(unique(place[u].begin(), place[u].end(), [](const Placement& x, const Placement& y){ return x.rel_mask == y.rel_mask; }), place[u].end());
        }
        build_la(all_tiles, 1, la1);
        build_la(all_tiles, hrows, laH);
    }

    static constexpr int SHARDS = 16;

    void row_dfs(int u, int u_end, unsigned __int128 st, const ValT& base_val, uint64_t m3,
                 vector<pair<uint64_t, pair<ValT, uint64_t>>>& buf) const {
        while (u < u_end && ((st & 1) != 0)) { st >>= 1; u++; }
        if (u >= u_end) {
            buf.push_back({(uint64_t)st, {base_val, m3}});
            return;
        }
        for (const auto& p : place[u]) {
            if ((st & (unsigned __int128)p.rel_mask) == 0) {
                row_dfs(u + 1, u_end, (st | (unsigned __int128)p.rel_mask) >> 1, base_val,
                        p.is_stone ? (m3 * 3ULL) : m3, buf);
            }
        }
    }

    void run(bool verbose) {
        auto t0 = chrono::steady_clock::now();
        double t_expand = 0, t_prune = 0;
        vector<pair<uint64_t, ValT>> cur_list;
        cur_list.push_back({0ULL, ValT::one()});
        size_t peak = 1; int peak_r = 0;
        bool overflow = false;

        for (int r = 0; r < R; ++r) {
            int u0 = row_start[r], u1 = row_start[r + 1];
            auto te0 = chrono::steady_clock::now();

            array<FlatMap<ValT>, SHARDS> shards;
            size_t init_cap = max<size_t>(64, 1ULL << min<int>(22, (int)log2(max<size_t>(64, cur_list.size() * 2 / SHARDS))));
            for (int s = 0; s < SHARDS; ++s) shards[s].init(init_cap);
            array<mutex, SHARDS> mtx;
            atomic<bool> ovf_flag{false};

            int nt = (cur_list.size() < 1500) ? 1 : nthreads;
            auto worker_expand = [&](int tid) {
                size_t chunk = (cur_list.size() + nt - 1) / nt;
                size_t lo = tid * chunk, hi = min(cur_list.size(), lo + chunk);
                vector<pair<uint64_t, pair<ValT, uint64_t>>> buf;
                buf.reserve(512);
                array<vector<tuple<uint64_t, uint64_t, ValT, uint64_t>>, SHARDS> sbuf;
                auto flush_shard = [&](int sh) {
                    if (sbuf[sh].empty()) return;
                    lock_guard<mutex> lk(mtx[sh]);
                    for (auto& [k, h, v, m3] : sbuf[sh]) {
                        if (shards[sh].add_hashed(k, h, v, 1, m3)) ovf_flag.store(true, memory_order_relaxed);
                    }
                    sbuf[sh].clear();
                };
                for (size_t idx = lo; idx < hi; ++idx) {
                    buf.clear();
                    row_dfs(u0, u1, (unsigned __int128)cur_list[idx].first, cur_list[idx].second, 1, buf);
                    for (auto& [k, vm] : buf) {
                        uint64_t h = hash64(k);
                        int sh = (int)(h & (SHARDS - 1));
                        sbuf[sh].push_back({k, h >> 4, vm.first, vm.second});
                        if (sbuf[sh].size() >= 256) flush_shard(sh);
                    }
                }
                for (int sh = 0; sh < SHARDS; ++sh) flush_shard(sh);
            };

            if (nt == 1) worker_expand(0);
            else {
                vector<thread> th;
                for (int t = 0; t < nt; ++t) th.emplace_back(worker_expand, t);
                for (auto& x : th) x.join();
            }
            if (ovf_flag.load()) overflow = true;
            vector<pair<uint64_t, ValT>>().swap(cur_list);

            auto te1 = chrono::steady_clock::now();
            t_expand += chrono::duration<double>(te1 - te0).count();

            size_t raw_cnt = 0;
            for (int sh = 0; sh < SHARDS; ++sh) raw_cnt += shards[sh].count;

            auto tp0 = chrono::steady_clock::now();
            vector<vector<pair<uint64_t, ValT>>> kept(SHARDS);
            int nt_p = (raw_cnt < 1500) ? 1 : nthreads;
            const auto& l1 = la1[r + 1];
            const auto& lH = laH[r + 1];
            auto worker_prune = [&](int tid) {
                for (int sh = tid; sh < SHARDS; sh += nt_p) {
                    auto& fm = shards[sh];
                    kept[sh].reserve(fm.count / 4 + 1);
                    for (size_t i = 0; i <= fm.mask; ++i) {
                        if (fm.keys[i] == FlatMap<ValT>::EMPTY) continue;
                        bool ok = true;
                        if (hrows > 0 && r + 1 < R) {
                            ok = l1.feasible(fm.keys[i], 32);
                            if (ok && hrows >= 2) ok = lH.feasible(fm.keys[i], nlim);
                        }
                        if (ok) kept[sh].push_back({fm.keys[i], fm.vals[i]});
                    }
                    fm.shrink_and_clear();
                }
            };
            if (nt_p == 1) worker_prune(0);
            else {
                vector<thread> th;
                for (int t = 0; t < nt_p; ++t) th.emplace_back(worker_prune, t);
                for (auto& x : th) x.join();
            }
            size_t total_kept = 0;
            for (int sh = 0; sh < SHARDS; ++sh) total_kept += kept[sh].size();
            cur_list.reserve(total_kept);
            for (int sh = 0; sh < SHARDS; ++sh) {
                cur_list.insert(cur_list.end(), kept[sh].begin(), kept[sh].end());
                vector<pair<uint64_t, ValT>>().swap(kept[sh]);
            }
            auto tp1 = chrono::steady_clock::now();
            t_prune += chrono::duration<double>(tp1 - tp0).count();

            if (cur_list.size() > peak) { peak = cur_list.size(); peak_r = r + 1; }
            if (verbose) {
                cerr << "  [A] row " << r << "/" << R << " (w=" << (u1-u0) << "): raw=" << raw_cnt
                     << " kept=" << cur_list.size()
                     << " dt_exp=" << fixed << setprecision(2) << chrono::duration<double>(te1-te0).count()
                     << "s dt_prn=" << chrono::duration<double>(tp1-tp0).count() << "s\n" << flush;
            }
        }
        auto t1 = chrono::steady_clock::now();
        double sec = chrono::duration<double>(t1 - t0).count();
        ValT ans{};
        for (auto& [k, v] : cur_list) if (k == 0ULL) ans = v;
        cout << "PROG_A a=" << a << " b=" << b << " h=" << hrows << " nlim=" << nlim
             << " peak=" << peak << "@r=" << peak_r
             << " sec=" << fixed << setprecision(3) << sec
             << " ovf=" << overflow
             << " ans1=" << ans.str1() << " ans3=" << ans.str3() << "\n" << flush;
    }
};

int main(int argc, char** argv) {
    if (argc < 6) { cerr << "Usage: benzel_row_dp a b mode(u64|both) hrows nlim [threads=2] [verbose=0]\n"; return 1; }
    int a = atoi(argv[1]), b = atoi(argv[2]);
    string mode = argv[3];
    int hrows = atoi(argv[4]), nlim = atoi(argv[5]);
    int nt = (argc >= 7) ? atoi(argv[6]) : 2;
    bool verb = (argc >= 8) ? (atoi(argv[7]) != 0) : false;
    if (mode.rfind("modw", 0) == 0) {
        ModWVal::MOD = stoull(mode.substr(4));
        SolverA<ModWVal> s{a, b, hrows, nlim, nt};
        s.build(); s.run(verb);
    } else if (mode == "u64") {
        SolverA<U64Val> s{a, b, hrows, nlim, nt};
        s.build(); s.run(verb);
    } else {
        SolverA<BothVal> s{a, b, hrows, nlim, nt};
        s.build(); s.run(verb);
    }
    return 0;
}
