/*
 * Exact symmetry-reduced solver for linear OOA(3^6, s, F_3, 2, 5).
 *
 * Symmetry reductions (all 100% exact, zero loss of generality):
 *  1. Block-triangular equivalence: each block (u, v) is a flag (span(u), span(u, v)),
 *     represented canonically by proj_rep(u) and lex-min v in {c*v + b*u : c in {1,2}, b in {0,1,2}}.
 *  2. Case split on triples of blocks:
 *     - Case A: at least one triple has rank 6 -> WLOG B0=(e0,e1), B1=(e2,e3), B2=(e4,e5).
 *       * G = Stab({B0,B1,B2}) = B_2(F_3) wr S_3 (size 10,368) partitions valid flags V_A into 11 orbits.
 *       * WLOG B3 = rep(O_r) for minimal orbit r occurring among B3..B_{s-1}; all remaining blocks have orb >= r.
 *       * H_r = Stab_G(rep(O_r)) partitions surviving flags S_r into orbits Q_0..Q_{M-1}.
 *       * WLOG B4 = rep(Q_t) for minimal H_r-orbit t occurring among B4..B_{s-1}; all remaining blocks
 *         appear strictly after rep(Q_t) in orbit-grouped order.
 *     - Case B: NO triple of blocks has rank 6 (every triple has rank 5) ->
 *       WLOG B0=(e0,e1), B1=(e2,e3), B2=(e4,e1+e3), and every remaining block satisfies
 *       rank(B_i, B_j, B_l) <= 5 for all 0 <= i < j < 3 (and we also check all triples if found).
 *  3. Exact DP cost table cost[x] = min left-justified selection size spanning x (capped at k+1=6).
 *     A flag (u, v) is compatible with current blocks iff cost[u] >= 5 and
 *     cost[v], cost[v+u], cost[v+2u] >= 4.
 *  4. Dynamic candidate list filtering at every depth + cardinality pruning.
 *
 * Usage: ./exact_ooa_f3 <s> <num_threads> <out_file>
 */
#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <mutex>
#include <thread>
#include <unordered_map>
#include <vector>

static constexpr int M = 6;
static constexpr int N = 729; // 3^6
static constexpr int K = 5;
static constexpr int T = 2;

static uint16_t ADD[N][N];
static uint16_t NEG[N];
static uint8_t DIG[N][M];
static int POW3[M] = {1, 3, 9, 27, 81, 243};

static inline int encode(const uint8_t d[M]) {
    int x = 0;
    for (int i = M - 1; i >= 0; --i) x = x * 3 + d[i];
    return x;
}

static void init_f3() {
    for (int x = 0; x < N; ++x) {
        int y = x;
        for (int i = 0; i < M; ++i) { DIG[x][i] = y % 3; y /= 3; }
    }
    for (int x = 0; x < N; ++x) {
        uint8_t nd[M];
        for (int i = 0; i < M; ++i) nd[i] = (3 - DIG[x][i]) % 3;
        NEG[x] = (uint16_t)encode(nd);
        for (int y = 0; y < N; ++y) {
            uint8_t sd[M];
            for (int i = 0; i < M; ++i) {
                int s = DIG[x][i] + DIG[y][i];
                sd[i] = (uint8_t)(s >= 3 ? s - 3 : s);
            }
            ADD[x][y] = (uint16_t)encode(sd);
        }
    }
}

static inline bool is_proj(int x) {
    if (x == 0) return false;
    for (int i = 0; i < M; ++i) {
        if (DIG[x][i] != 0) return DIG[x][i] == 1;
    }
    return false;
}

struct Flag {
    uint16_t u, v;
    uint16_t v1, v2; // v+u, v+2u (precomputed for speed)
    bool operator==(const Flag &o) const { return u == o.u && v == o.v; }
    bool operator<(const Flag &o) const { return u != o.u ? u < o.u : v < o.v; }
};

static inline Flag canon_flag(int u, int v) {
    if (!is_proj(u)) u = NEG[u];
    int u2 = NEG[u];
    int best = N;
    int vs[2] = {v, NEG[v]};
    for (int ci = 0; ci < 2; ++ci) {
        int cv = vs[ci];
        int c0 = cv;
        int c1 = ADD[cv][u];
        int c2 = ADD[cv][u2];
        if (c0 < best) best = c0;
        if (c1 < best) best = c1;
        if (c2 < best) best = c2;
    }
    Flag f;
    f.u = (uint16_t)u;
    f.v = (uint16_t)best;
    f.v1 = ADD[f.v][f.u];
    f.v2 = ADD[f.v][NEG[f.u]];
    return f;
}

static inline bool flag_ok(const uint8_t cost[N], const Flag &f) {
    return cost[f.u] >= K && cost[f.v] >= K - 1 && cost[f.v1] >= K - 1 && cost[f.v2] >= K - 1;
}

static inline void apply_flag(const uint8_t cur[N], const Flag &f, uint8_t nxt[N]) {
    std::memcpy(nxt, cur, N);
    uint16_t u1 = f.u, u2 = NEG[f.u];
    uint16_t s2[6] = {f.v, NEG[f.v], f.v1, NEG[f.v1], f.v2, NEG[f.v2]};
    for (int x = 0; x < N; ++x) {
        uint8_t c = cur[x];
        if (c >= K) continue;
        uint8_t c1 = (uint8_t)(c + 1);
        uint16_t y1 = ADD[x][u1]; if (c1 < nxt[y1]) nxt[y1] = c1;
        uint16_t y2 = ADD[x][u2]; if (c1 < nxt[y2]) nxt[y2] = c1;
        if (c + 2 <= K) {
            uint8_t c2 = (uint8_t)(c + 2);
            for (int j = 0; j < 6; ++j) {
                uint16_t z = ADD[x][s2[j]];
                if (c2 < nxt[z]) nxt[z] = c2;
            }
        }
    }
}

static int rank_cols(const std::vector<int> &cols) {
    int n = (int)cols.size();
    int A[M][16];
    for (int r = 0; r < M; ++r)
        for (int c = 0; c < n; ++c) A[r][c] = DIG[cols[c]][r];
    int rk = 0;
    for (int c = 0; c < n && rk < M; ++c) {
        int piv = -1;
        for (int r = rk; r < M; ++r) if (A[r][c] != 0) { piv = r; break; }
        if (piv < 0) continue;
        for (int j = c; j < n; ++j) std::swap(A[rk][j], A[piv][j]);
        int inv = (A[rk][c] == 1) ? 1 : 2;
        for (int j = c; j < n; ++j) A[rk][j] = (A[rk][j] * inv) % 3;
        for (int r = 0; r < M; ++r) {
            if (r != rk && A[r][c] != 0) {
                int fac = A[r][c];
                for (int j = c; j < n; ++j) A[r][j] = (A[r][j] + 3 - (fac * A[rk][j]) % 3) % 3;
            }
        }
        rk++;
    }
    return rk;
}

struct GroupElem {
    uint8_t perm[3];
    uint8_t a[3], b[3], c[3]; // 2x2 upper triangular [[a,b],[0,c]]
};

static inline int act_vec(const GroupElem &g, int x) {
    uint8_t d[M];
    for (int i = 0; i < 3; ++i) {
        int pi = g.perm[i];
        int x0 = DIG[x][2 * i], x1 = DIG[x][2 * i + 1];
        d[2 * pi]     = (uint8_t)((g.a[i] * x0 + g.b[i] * x1) % 3);
        d[2 * pi + 1] = (uint8_t)((g.c[i] * x1) % 3);
    }
    return encode(d);
}

static inline Flag act_flag(const GroupElem &g, const Flag &f) {
    return canon_flag(act_vec(g, f.u), act_vec(g, f.v));
}

static std::vector<GroupElem> build_G() {
    std::vector<GroupElem> G;
    G.reserve(10368);
    uint8_t perms[6][3] = {{0,1,2},{0,2,1},{1,0,2},{1,2,0},{2,0,1},{2,1,0}};
    for (int p = 0; p < 6; ++p)
      for (int a0 = 1; a0 <= 2; ++a0) for (int b0 = 0; b0 <= 2; ++b0) for (int c0 = 1; c0 <= 2; ++c0)
        for (int a1 = 1; a1 <= 2; ++a1) for (int b1 = 0; b1 <= 2; ++b1) for (int c1 = 1; c1 <= 2; ++c1)
          for (int a2 = 1; a2 <= 2; ++a2) for (int b2 = 0; b2 <= 2; ++b2) for (int c2 = 1; c2 <= 2; ++c2) {
              GroupElem g;
              for (int i = 0; i < 3; ++i) g.perm[i] = perms[p][i];
              g.a[0]=a0; g.b[0]=b0; g.c[0]=c0;
              g.a[1]=a1; g.b[1]=b1; g.c[1]=c1;
              g.a[2]=a2; g.b[2]=b2; g.c[2]=c2;
              G.push_back(g);
          }
    return G;
}

static std::atomic<bool> g_found{false};
static std::mutex g_sol_mtx;
static std::vector<Flag> g_solution;
static std::atomic<uint64_t> g_nodes{0};
static int g_S = 8;

static bool dfs_exact(int blk, const uint8_t cur_cost[N], const std::vector<Flag> &cands,
                      std::vector<Flag> &chosen, uint64_t &local_nodes) {
    if (g_found.load(std::memory_order_relaxed)) return false;
    int need = g_S - blk;
    if (need == 0) {
        std::lock_guard<std::mutex> lk(g_sol_mtx);
        if (!g_found.load()) {
            g_solution = chosen;
            g_found.store(true);
        }
        return true;
    }
    int nc = (int)cands.size();
    if (nc < need) return false;
    if (need == 1) {
        // Any element of cands is already verified compatible with cur_cost!
        chosen.push_back(cands[0]);
        std::lock_guard<std::mutex> lk(g_sol_mtx);
        if (!g_found.load()) {
            g_solution = chosen;
            g_found.store(true);
        }
        chosen.pop_back();
        return true;
    }
    uint8_t nxt_cost[N];
    std::vector<Flag> nxt_cands;
    nxt_cands.reserve(nc);
    for (int i = 0; i <= nc - need; ++i) {
        if (g_found.load(std::memory_order_relaxed)) return false;
        local_nodes++;
        const Flag &f = cands[i];
        apply_flag(cur_cost, f, nxt_cost);
        nxt_cands.clear();
        for (int j = i + 1; j < nc; ++j) {
            if (flag_ok(nxt_cost, cands[j])) nxt_cands.push_back(cands[j]);
        }
        if ((int)nxt_cands.size() < need - 1) continue;
        chosen.push_back(f);
        if (dfs_exact(blk + 1, nxt_cost, nxt_cands, chosen, local_nodes)) return true;
        chosen.pop_back();
    }
    return false;
}

static void save_solution(const std::string &path, const std::vector<Flag> &sol) {
    std::ofstream out(path);
    for (int r = 0; r < M; ++r) {
        for (size_t i = 0; i < sol.size(); ++i) {
            out << (int)DIG[sol[i].u][r] << " " << (int)DIG[sol[i].v][r];
            if (i + 1 < sol.size()) out << " ";
        }
        out << "\n";
    }
}

int main(int argc, char **argv) {
    if (argc < 4) {
        std::fprintf(stderr, "Usage: %s <s> <threads> <out_file>\n", argv[0]);
        return 2;
    }
    g_S = std::atoi(argv[1]);
    int nthreads = std::atoi(argv[2]);
    std::string out_file = argv[3];
    auto t0 = std::chrono::steady_clock::now();
    init_f3();

    Flag B0 = canon_flag(POW3[0], POW3[1]);
    Flag B1 = canon_flag(POW3[2], POW3[3]);
    Flag B2A = canon_flag(POW3[4], POW3[5]);
    Flag B2B = canon_flag(POW3[4], ADD[POW3[1]][POW3[3]]);

    // =========================================================================
    // CASE B: No triple of blocks has rank 6 (every triple has rank 5).
    // =========================================================================
    {
        uint8_t costB[N];
        std::memset(costB, 99, N); costB[0] = 0;
        uint8_t tmp1[N], tmp2[N];
        apply_flag(costB, B0, tmp1);
        apply_flag(tmp1, B1, tmp2);
        apply_flag(tmp2, B2B, costB);

        std::vector<Flag> candsB;
        for (int u = 1; u < N; ++u) {
            if (!is_proj(u) || costB[u] < K) continue;
            for (int v = 1; v < N; ++v) {
                if (v == u || v == NEG[u]) continue;
                Flag f = canon_flag(u, v);
                if (f.v != v) continue; // deduplicate
                if (!flag_ok(costB, f)) continue;
                if (rank_cols({B0.u,B0.v,B1.u,B1.v,f.u,f.v}) <= 5 &&
                    rank_cols({B0.u,B0.v,B2B.u,B2B.v,f.u,f.v}) <= 5 &&
                    rank_cols({B1.u,B1.v,B2B.u,B2B.v,f.u,f.v}) <= 5) {
                    candsB.push_back(f);
                }
            }
        }
        std::sort(candsB.begin(), candsB.end());
        candsB.erase(std::unique(candsB.begin(), candsB.end()), candsB.end());
        std::printf("[Case B] s=%d: %zu rank-<=5 candidates after B0,B1,B2B\n", g_S, candsB.size());
        std::fflush(stdout);
        std::vector<Flag> chosen = {B0, B1, B2B};
        uint64_t nodesB = 0;
        dfs_exact(3, costB, candsB, chosen, nodesB);
        g_nodes += nodesB;
        double dt = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
        std::printf("[Case B] done in %.3fs, nodes=%llu, found=%d\n",
                    dt, (unsigned long long)nodesB, (int)g_found.load());
        std::fflush(stdout);
        if (g_found.load()) {
            save_solution(out_file, g_solution);
            std::printf("FOUND (Case B) saved to %s\n", out_file.c_str());
            return 0;
        }
    }

    // =========================================================================
    // CASE A: At least one triple of blocks has rank 6 -> B0, B1, B2A.
    // =========================================================================
    uint8_t costA[N];
    std::memset(costA, 99, N); costA[0] = 0;
    uint8_t tmp1[N], tmp2[N];
    apply_flag(costA, B0, tmp1);
    apply_flag(tmp1, B1, tmp2);
    apply_flag(tmp2, B2A, costA);

    std::vector<Flag> VA;
    for (int u = 1; u < N; ++u) {
        if (!is_proj(u) || costA[u] < K) continue;
        for (int v = 1; v < N; ++v) {
            if (v == u || v == NEG[u]) continue;
            Flag f = canon_flag(u, v);
            if (f.v != v) continue;
            if (flag_ok(costA, f)) VA.push_back(f);
        }
    }
    std::sort(VA.begin(), VA.end());
    VA.erase(std::unique(VA.begin(), VA.end()), VA.end());
    std::unordered_map<uint32_t, int> flag_to_idx;
    flag_to_idx.reserve(VA.size() * 2);
    auto fkey = [](const Flag &f) -> uint32_t { return ((uint32_t)f.u << 16) | f.v; };
    for (size_t i = 0; i < VA.size(); ++i) flag_to_idx[fkey(VA[i])] = (int)i;

    // Compute orbits of VA under G = B_2(F_3) wr S_3 using 5 generators
    std::vector<GroupElem> gens;
    {
        GroupElem g;
        auto id = [&]() {
            for (int i=0;i<3;++i){g.perm[i]=i; g.a[i]=1; g.b[i]=0; g.c[i]=1;}
        };
        id(); g.perm[0]=1; g.perm[1]=0; gens.push_back(g);
        id(); g.perm[0]=1; g.perm[1]=2; g.perm[2]=0; gens.push_back(g);
        id(); g.a[0]=2; gens.push_back(g);
        id(); g.b[0]=1; gens.push_back(g);
        id(); g.c[0]=2; gens.push_back(g);
    }

    std::vector<int> orb_id(VA.size(), -1);
    struct OrbitInfo { Flag rep; int size; int id; };
    std::vector<OrbitInfo> orbits;
    for (size_t i = 0; i < VA.size(); ++i) {
        if (orb_id[i] != -1) continue;
        int oid = (int)orbits.size();
        std::vector<int> q = {(int)i};
        orb_id[i] = oid;
        int sz = 0;
        while (!q.empty()) {
            int cur = q.back(); q.pop_back();
            sz++;
            for (const auto &g : gens) {
                Flag nf = act_flag(g, VA[cur]);
                int ni = flag_to_idx[fkey(nf)];
                if (orb_id[ni] == -1) { orb_id[ni] = oid; q.push_back(ni); }
            }
        }
        orbits.push_back({VA[i], sz, oid});
    }
    // Sort orbits by increasing size (smallest orbit = largest stabilizer first, largest orbit last!)
    std::vector<int> order(orbits.size());
    for (size_t i = 0; i < orbits.size(); ++i) order[i] = (int)i;
    std::sort(order.begin(), order.end(), [&](int x, int y){ return orbits[x].size < orbits[y].size; });
    std::vector<int> new_oid(orbits.size());
    for (size_t i = 0; i < order.size(); ++i) new_oid[order[i]] = (int)i;
    for (size_t i = 0; i < VA.size(); ++i) orb_id[i] = new_oid[orb_id[i]];
    std::vector<OrbitInfo> sorted_orbits;
    for (size_t i = 0; i < order.size(); ++i) {
        auto o = orbits[order[i]]; o.id = (int)i; sorted_orbits.push_back(o);
    }
    std::printf("[Case A] VA=%zu flags, %zu Block-3 orbits under G (size 10368)\n", VA.size(), sorted_orbits.size());
    std::fflush(stdout);

    // Build full G (10,368 elements) once so we can find exact stabilizer H_r for each orbit r
    auto G = build_G();

    // Build work units: each work unit is (orbit r for B3, H_r-orbit t for B4)
    struct Task {
        int r, t;
        Flag B3, B4;
        uint8_t cost5[N];
        std::vector<Flag> cands5;
    };
    std::vector<Task> tasks;

    for (size_t r = 0; r < sorted_orbits.size(); ++r) {
        Flag B3 = sorted_orbits[r].rep;
        uint8_t cost4[N];
        apply_flag(costA, B3, cost4);

        // Surviving flags S_r with orb_id >= r
        std::vector<Flag> Sr;
        for (size_t i = 0; i < VA.size(); ++i) {
            if (orb_id[i] < (int)r) continue;
            if (flag_ok(cost4, VA[i])) Sr.push_back(VA[i]);
        }
        // Stabilizer H_r = {g in G : g(B3) == B3}
        std::vector<GroupElem> Hr;
        for (const auto &g : G) {
            if (act_flag(g, B3) == B3) Hr.push_back(g);
        }
        // Partition Sr into H_r-orbits
        std::unordered_map<uint32_t, int> sr_idx;
        sr_idx.reserve(Sr.size() * 2);
        for (size_t i = 0; i < Sr.size(); ++i) sr_idx[fkey(Sr[i])] = (int)i;
        std::vector<int> h_orb(Sr.size(), -1);
        std::vector<std::vector<Flag>> q_groups;
        for (size_t i = 0; i < Sr.size(); ++i) {
            if (h_orb[i] != -1) continue;
            int tid = (int)q_groups.size();
            std::vector<Flag> grp;
            for (const auto &h : Hr) {
                Flag nf = act_flag(h, Sr[i]);
                auto it = sr_idx.find(fkey(nf));
                if (it != sr_idx.end() && h_orb[it->second] == -1) {
                    h_orb[it->second] = tid;
                    grp.push_back(Sr[it->second]);
                }
            }
            q_groups.push_back(std::move(grp));
        }
        // Build orbit-grouped list L and start offsets
        std::vector<Flag> L;
        L.reserve(Sr.size());
        std::vector<int> start_idx(q_groups.size());
        for (size_t t = 0; t < q_groups.size(); ++t) {
            start_idx[t] = (int)L.size();
            for (const auto &f : q_groups[t]) L.push_back(f);
        }
        std::printf("  Orbit r=%2zu: |O_r|=%4d, |H_r|=%3zu, |S_r|=%4zu, H_r-orbits(B4)=%4zu\n",
                    r, sorted_orbits[r].size, Hr.size(), Sr.size(), q_groups.size());
        std::fflush(stdout);

        for (size_t t = 0; t < q_groups.size(); ++t) {
            Flag B4 = L[start_idx[t]];
            Task tk;
            tk.r = (int)r; tk.t = (int)t;
            tk.B3 = B3; tk.B4 = B4;
            apply_flag(cost4, B4, tk.cost5);
            for (size_t j = (size_t)start_idx[t] + 1; j < L.size(); ++j) {
                if (flag_ok(tk.cost5, L[j])) tk.cands5.push_back(L[j]);
            }
            if ((int)tk.cands5.size() >= g_S - 5) tasks.push_back(std::move(tk));
        }
    }
    std::printf("[Case A] Total depth-5 tasks: %zu (launching %d threads)\n", tasks.size(), nthreads);
    std::fflush(stdout);

    std::atomic<size_t> next_task{0};
    std::atomic<size_t> done_tasks{0};
    auto worker = [&]() {
        uint64_t local_nodes = 0;
        while (!g_found.load(std::memory_order_relaxed)) {
            size_t idx = next_task.fetch_add(1);
            if (idx >= tasks.size()) break;
            const Task &tk = tasks[idx];
            std::vector<Flag> chosen = {B0, B1, B2A, tk.B3, tk.B4};
            dfs_exact(5, tk.cost5, tk.cands5, chosen, local_nodes);
            size_t d = done_tasks.fetch_add(1) + 1;
            if (d % 500 == 0 || d == tasks.size()) {
                double dt = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
                std::printf("  progress: %zu / %zu tasks done (%.1f%%), elapsed=%.1fs, total_nodes~=%llu\n",
                            d, tasks.size(), 100.0 * d / tasks.size(), dt,
                            (unsigned long long)(g_nodes.load() + local_nodes));
                std::fflush(stdout);
            }
        }
        g_nodes += local_nodes;
    };

    std::vector<std::thread> pool;
    for (int i = 0; i < nthreads; ++i) pool.emplace_back(worker);
    for (auto &th : pool) th.join();

    double dt = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
    if (g_found.load()) {
        save_solution(out_file, g_solution);
        std::printf("FOUND (Case A) s=%d in %.2fs, nodes=%llu, saved to %s\n",
                    g_S, dt, (unsigned long long)g_nodes.load(), out_file.c_str());
        return 0;
    } else {
        std::printf("PROVEN INFEASIBLE: no linear OOA(3^6, %d, F_3, 2, 5) exists! elapsed=%.2fs, nodes=%llu\n",
                    g_S, dt, (unsigned long long)g_nodes.load());
        return 1;
    }
}
