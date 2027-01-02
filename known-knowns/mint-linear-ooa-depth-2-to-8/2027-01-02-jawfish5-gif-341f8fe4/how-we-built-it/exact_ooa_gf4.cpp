/*
 * Exact symmetry-reduced solver for linear OOA(4^5, s, F_4, 2, 4) (s >= 6).
 *
 * Field model: F_4 = {0, 1, 2, 3} with 2 = w, 3 = w^2 = w + 1;
 * addition is bitwise XOR; multiplication has 2*2=3, 2*3=1, 3*3=2.
 *
 * Exact mathematical reduction (zero loss of generality for all s >= 6):
 *  1. Every linear OOA(4^5, s, F_4, 2, 4) has first columns U = (u_0, ..., u_{s-1})
 *     in (F_4^5)^s such that every 4 of them are linearly independent (selection (1,1,1,1)).
 *  2. For s >= 6, rank(U) = 5: if rank(U) <= 4, take u_0..u_3 as a basis of F_4^4
 *     and rescale so u_4 = (1,1,1,1); then u_5 has 4 nonzero coordinates in F_4* (size 3),
 *     so two coordinates match, say c, and u_5 - c*u_4 has weight <= 2, giving a 4-column
 *     dependence with u_4 and two of {u_0..u_3}, contradiction.
 *  3. By GL(5, F_4) x S_s, WLOG u_0=e_0, u_1=e_1, u_2=e_2, u_3=e_3, u_4=e_4.
 *     Every u_j (j >= 5) must be independent of any 3 basis vectors, so wt(u_j) >= 4.
 *  4. Exhaustive case split on u_5..u_{s-1}:
 *     - Case U2: no column among u_5..u_{s-1} has weight 5 (all have weight 4).
 *       By S_5 (permuting e_0..e_4) and diagonal scaling (F_4*)^5, WLOG u_5 = (1,1,1,1,0).
 *     - Case U1: at least one column among u_5..u_{s-1} has weight 5.
 *       By reordering and diagonal scaling, WLOG u_5 = (1,1,1,1,1).
 *       Stab_{GammaL(5,F_4)}({<e_0>,...,<e_4>,<u_5>}) contains S_5 x Gal(F_4/F_2) (order 240).
 *       Partition valid projective candidates for u_6 into orbits O_0..O_{L-1}; WLOG u_6 is
 *       the canonical rep of the minimal orbit index occurring among u_6..u_{s-1}, and all
 *       u_7..u_{s-1} lie in orbits >= that index.
 *  5. For each valid U = (u_0..u_{s-1}), a choice of second columns V = (v_0..v_{s-1})
 *     yields strength 4 iff:
 *     - (2,1,1): for every i and every j < l (j,l != i), v_i not in span(u_i, u_j, u_l),
 *     - (2,2): for every i < j, rank(u_i, v_i, u_j, v_j) = 4.
 *     (Every partition of k=4 into parts <= T=2 is (1,1,1,1), (2,1,1), or (2,2).)
 *     We filter canonical flags (u_i, v_i) by (2,1,1) first, then backtrack with (2,2).
 *
 * Usage: ./exact_ooa_gf4 <s> <out_file>
 * Exit code: 0 if FOUND, 1 if PROVEN INFEASIBLE, 2 on usage error.
 */
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <numeric>
#include <string>
#include <vector>

static constexpr int M = 5;
static constexpr int N = 1024; // 4^5
static constexpr int K = 4;

static constexpr uint8_t MUL[4][4] = {
    {0, 0, 0, 0},
    {0, 1, 2, 3},
    {0, 2, 3, 1},
    {0, 3, 1, 2},
};
static constexpr uint8_t INV[4] = {0, 1, 3, 2};
static constexpr uint8_t FROB[4] = {0, 1, 3, 2};

static uint8_t DIG[N][M];
static uint16_t SCAL[4][N];
static uint16_t PROJ_REP[N];
static uint8_t WEIGHT[N];
static std::vector<uint16_t> PROJ;

static inline uint16_t encode(const uint8_t d[M]) {
    return (uint16_t)(d[0] | (d[1] << 2) | (d[2] << 4) | (d[3] << 6) | (d[4] << 8));
}

static void init_gf4() {
    for (int x = 0; x < N; ++x) {
        int w = 0;
        for (int i = 0; i < M; ++i) {
            DIG[x][i] = (uint8_t)((x >> (2 * i)) & 3);
            if (DIG[x][i] != 0) w++;
        }
        WEIGHT[x] = (uint8_t)w;
    }
    for (int c = 0; c < 4; ++c) {
        for (int x = 0; x < N; ++x) {
            uint8_t d[M];
            for (int i = 0; i < M; ++i) d[i] = MUL[c][DIG[x][i]];
            SCAL[c][x] = encode(d);
        }
    }
    PROJ_REP[0] = 0;
    for (int x = 1; x < N; ++x) {
        for (int i = 0; i < M; ++i) {
            if (DIG[x][i] != 0) {
                uint16_t r = SCAL[INV[DIG[x][i]]][x];
                PROJ_REP[x] = r;
                if (r == (uint16_t)x) PROJ.push_back(r);
                break;
            }
        }
    }
}

static inline void apply_u(const uint8_t cur[N], uint16_t u, uint8_t nxt[N]) {
    std::memcpy(nxt, cur, N);
    uint16_t u1 = u, u2 = SCAL[2][u], u3 = SCAL[3][u];
    for (int x = 0; x < N; ++x) {
        uint8_t c = cur[x];
        if (c >= K - 1) continue;
        uint8_t c1 = (uint8_t)(c + 1);
        uint16_t y1 = x ^ u1; if (c1 < nxt[y1]) nxt[y1] = c1;
        uint16_t y2 = x ^ u2; if (c1 < nxt[y2]) nxt[y2] = c1;
        uint16_t y3 = x ^ u3; if (c1 < nxt[y3]) nxt[y3] = c1;
    }
}

static inline uint16_t canon_v(uint16_t u, uint16_t v) {
    uint16_t u2 = SCAL[2][u], u3 = SCAL[3][u];
    uint16_t best = N;
    for (int c = 1; c <= 3; ++c) {
        uint16_t cv = SCAL[c][v];
        uint16_t a0 = cv;
        uint16_t a1 = cv ^ u;
        uint16_t a2 = cv ^ u2;
        uint16_t a3 = cv ^ u3;
        if (a0 < best) best = a0;
        if (a1 < best) best = a1;
        if (a2 < best) best = a2;
        if (a3 < best) best = a3;
    }
    return best;
}

static bool pair_indep4(uint16_t a, uint16_t b, uint16_t c, uint16_t d) {
    // Check if 4 vectors in F_4^5 are linearly independent via Gaussian elimination
    uint8_t mat[4][M];
    uint16_t vs[4] = {a, b, c, d};
    for (int r = 0; r < 4; ++r)
        for (int col = 0; col < M; ++col) mat[r][col] = DIG[vs[r]][col];
    int rk = 0;
    for (int col = 0; col < M && rk < 4; ++col) {
        int piv = -1;
        for (int r = rk; r < 4; ++r) if (mat[r][col] != 0) { piv = r; break; }
        if (piv < 0) continue;
        if (piv != rk) {
            for (int j = col; j < M; ++j) std::swap(mat[rk][j], mat[piv][j]);
        }
        uint8_t inv = INV[mat[rk][col]];
        for (int j = col; j < M; ++j) mat[rk][j] = MUL[mat[rk][j]][inv];
        for (int r = rk + 1; r < 4; ++r) {
            uint8_t fac = mat[r][col];
            if (fac != 0) {
                for (int j = col; j < M; ++j) mat[r][j] ^= MUL[fac][mat[rk][j]];
            }
        }
        rk++;
    }
    return rk == 4;
}

static int g_S = 11;
static bool g_found = false;
static std::vector<uint16_t> g_sol_u, g_sol_v;
static uint64_t g_u_nodes = 0;
static uint64_t g_u_sols = 0;
static uint64_t g_u_with_all_v_nonempty = 0;
static int g_max_v_count_seen = 0;

static bool solve_v_dfs(int idx, const std::vector<uint16_t> &U,
                        const std::vector<std::vector<uint16_t>> &vcands,
                        std::vector<uint16_t> &chosen_v) {
    if (idx == g_S) {
        g_found = true;
        g_sol_u = U;
        g_sol_v = chosen_v;
        return true;
    }
    uint16_t ui = U[idx];
    for (uint16_t vi : vcands[idx]) {
        bool ok = true;
        for (int j = 0; j < idx; ++j) {
            if (!pair_indep4(U[j], chosen_v[j], ui, vi)) { ok = false; break; }
        }
        if (ok) {
            chosen_v[idx] = vi;
            if (solve_v_dfs(idx + 1, U, vcands, chosen_v)) return true;
        }
    }
    return false;
}

static void check_u_matrix(const std::vector<uint16_t> &U) {
    g_u_sols++;
    std::vector<std::vector<uint16_t>> vcands(g_S);
    bool all_nonempty = true;
    for (int i = 0; i < g_S; ++i) {
        uint16_t ui = U[i];
        bool forb[N];
        std::memset(forb, 0, sizeof(forb));
        uint16_t ui_sp[4] = {0, ui, SCAL[2][ui], SCAL[3][ui]};
        for (int x = 0; x < 4; ++x) forb[ui_sp[x]] = true;
        for (int a = 0; a < g_S; ++a) {
            if (a == i) continue;
            uint16_t ua = U[a];
            uint16_t ua_sp[4] = {0, ua, SCAL[2][ua], SCAL[3][ua]};
            for (int b = a + 1; b < g_S; ++b) {
                if (b == i) continue;
                uint16_t ub = U[b];
                uint16_t ub_sp[4] = {0, ub, SCAL[2][ub], SCAL[3][ub]};
                for (int x = 0; x < 4; ++x) {
                    for (int y = 0; y < 4; ++y) {
                        uint16_t xy = ui_sp[x] ^ ua_sp[y];
                        for (int z = 0; z < 4; ++z) {
                            forb[xy ^ ub_sp[z]] = true;
                        }
                    }
                }
            }
        }
        for (uint16_t v = 1; v < N; ++v) {
            if (forb[v]) continue;
            if (canon_v(ui, v) == v) vcands[i].push_back(v);
        }
        if ((int)vcands[i].size() > g_max_v_count_seen) g_max_v_count_seen = (int)vcands[i].size();
        if (vcands[i].empty()) {
            all_nonempty = false;
            // Continue checking remaining blocks only if we want exact max_v_count_seen
        }
    }
    if (!all_nonempty) return;
    g_u_with_all_v_nonempty++;
    std::vector<uint16_t> chosen_v(g_S, 0);
    solve_v_dfs(0, U, vcands, chosen_v);
}

static void dfs_u(int placed, const uint8_t cost[N], const std::vector<uint16_t> &cands,
                  std::vector<uint16_t> &chosen) {
    if (g_found) return;
    int need = g_S - placed;
    if (need == 0) {
        check_u_matrix(chosen);
        return;
    }
    int nc = (int)cands.size();
    if (nc < need) return;
    uint8_t nxt_cost[N];
    std::vector<uint16_t> nxt_cands;
    nxt_cands.reserve(nc);
    for (int i = 0; i <= nc - need; ++i) {
        if (g_found) return;
        g_u_nodes++;
        uint16_t u = cands[i];
        apply_u(cost, u, nxt_cost);
        nxt_cands.clear();
        for (int j = i + 1; j < nc; ++j) {
            if (nxt_cost[cands[j]] >= K) nxt_cands.push_back(cands[j]);
        }
        if ((int)nxt_cands.size() < need - 1) continue;
        chosen.push_back(u);
        dfs_u(placed + 1, nxt_cost, nxt_cands, chosen);
        chosen.pop_back();
    }
}

static void save_G(const std::string &path, const std::vector<uint16_t> &U, const std::vector<uint16_t> &V) {
    std::ofstream out(path);
    for (int r = 0; r < M; ++r) {
        for (size_t i = 0; i < U.size(); ++i) {
            out << (int)DIG[U[i]][r] << " " << (int)DIG[V[i]][r];
            if (i + 1 < U.size()) out << " ";
        }
        out << "\n";
    }
}

int main(int argc, char **argv) {
    if (argc < 3) {
        std::fprintf(stderr, "Usage: %s <s> <out_file>\n", argv[0]);
        return 2;
    }
    g_S = std::atoi(argv[1]);
    std::string out_file = argv[2];
    if (g_S < 6) {
        std::fprintf(stderr, "Requires s >= 6\n");
        return 2;
    }
    auto t0 = std::chrono::steady_clock::now();
    init_gf4();

    uint16_t E[M];
    for (int i = 0; i < M; ++i) E[i] = (uint16_t)(1 << (2 * i));

    uint8_t cost5[N], tmp[N];
    std::memset(cost5, 99, N);
    cost5[0] = 0;
    for (int i = 0; i < M; ++i) {
        apply_u(cost5, E[i], tmp);
        std::memcpy(cost5, tmp, N);
    }

    std::vector<uint16_t> cands_all, cands_w4;
    for (uint16_t p : PROJ) {
        if (cost5[p] >= K) {
            cands_all.push_back(p);
            if (WEIGHT[p] == 4) cands_w4.push_back(p);
        }
    }

    // =========================================================================
    // CASE U2: No column among u_5..u_{s-1} has weight 5 (all have weight 4).
    // WLOG u_5 = (1, 1, 1, 1, 0) via S_5 and diagonal scaling.
    // =========================================================================
    {
        uint8_t d5[M] = {1, 1, 1, 1, 0};
        uint16_t u5 = encode(d5);
        uint8_t cost6[N];
        apply_u(cost5, u5, cost6);
        std::vector<uint16_t> rem_w4;
        for (uint16_t p : cands_w4) if (cost6[p] >= K) rem_w4.push_back(p);
        std::vector<uint16_t> chosen = {E[0], E[1], E[2], E[3], E[4], u5};
        uint64_t nodes_before = g_u_nodes, sols_before = g_u_sols;
        dfs_u(6, cost6, rem_w4, chosen);
        double dt = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
        std::printf("[Case U2] s=%d: rem_w4=%zu, u_nodes=%llu, u_sols=%llu, found=%d, elapsed=%.4fs\n",
                    g_S, rem_w4.size(),
                    (unsigned long long)(g_u_nodes - nodes_before),
                    (unsigned long long)(g_u_sols - sols_before),
                    (int)g_found, dt);
        if (g_found) {
            save_G(out_file, g_sol_u, g_sol_v);
            std::printf("FOUND (Case U2) linear OOA(4^5, %d, F_4, 2, 4) saved to %s\n", g_S, out_file.c_str());
            return 0;
        }
    }

    // =========================================================================
    // CASE U1: At least one column among u_5..u_{s-1} has weight 5.
    // WLOG u_5 = (1, 1, 1, 1, 1). Reduce u_6 modulo S_5 x Gal(F_4/F_2).
    // =========================================================================
    {
        uint8_t d5[M] = {1, 1, 1, 1, 1};
        uint16_t u5 = encode(d5);
        uint8_t cost6[N];
        apply_u(cost5, u5, cost6);
        std::vector<uint16_t> cands6;
        for (uint16_t p : cands_all) if (cost6[p] >= K) cands6.push_back(p);

        // Compute orbits of cands6 under S_5 x Frobenius
        std::vector<int> orb_id(N, -1);
        std::vector<uint16_t> orb_reps;
        std::vector<int> orb_sizes;
        int perm[5] = {0, 1, 2, 3, 4};
        std::vector<std::array<int, 5>> perms;
        do {
            perms.push_back({perm[0], perm[1], perm[2], perm[3], perm[4]});
        } while (std::next_permutation(perm, perm + 5));

        for (uint16_t p : cands6) {
            if (orb_id[p] != -1) continue;
            int oid = (int)orb_reps.size();
            orb_reps.push_back(p);
            int sz = 0;
            for (const auto &pr : perms) {
                for (int fr = 0; fr < 2; ++fr) {
                    uint8_t nd[M];
                    for (int i = 0; i < M; ++i) {
                        uint8_t val = DIG[p][pr[i]];
                        nd[i] = fr ? FROB[val] : val;
                    }
                    uint16_t q = PROJ_REP[encode(nd)];
                    if (orb_id[q] == -1) { orb_id[q] = oid; sz++; }
                }
            }
            orb_sizes.push_back(sz);
        }

        std::printf("[Case U1] s=%d: cands6=%zu, orbits=%zu\n", g_S, cands6.size(), orb_reps.size());
        for (size_t oi = 0; oi < orb_reps.size(); ++oi) {
            uint16_t u6 = orb_reps[oi];
            uint8_t cost7[N];
            apply_u(cost6, u6, cost7);
            std::vector<uint16_t> rem;
            for (uint16_t p : cands6) {
                if (orb_id[p] >= (int)oi && cost7[p] >= K) rem.push_back(p);
            }
            std::vector<uint16_t> chosen = {E[0], E[1], E[2], E[3], E[4], u5, u6};
            uint64_t sols_before = g_u_sols;
            dfs_u(7, cost7, rem, chosen);
            if (g_found) {
                double dt = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
                save_G(out_file, g_sol_u, g_sol_v);
                std::printf("FOUND (Case U1, orbit %zu) linear OOA(4^5, %d, F_4, 2, 4) in %.4fs saved to %s\n",
                            oi, g_S, dt, out_file.c_str());
                return 0;
            }
            std::printf("  orbit %zu (size=%d, rem=%zu): u_sols=%llu\n",
                        oi, orb_sizes[oi], rem.size(), (unsigned long long)(g_u_sols - sols_before));
        }
    }

    double dt = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
    std::printf("PROVEN INFEASIBLE (C++ primal): no linear OOA(4^5, %d, F_4, 2, 4) exists!\n", g_S);
    std::printf("  total_u_nodes=%llu, total_u_sols=%llu, u_sols_with_all_v_nonempty=%llu, max_v_per_block=%d, elapsed=%.4fs\n",
                (unsigned long long)g_u_nodes, (unsigned long long)g_u_sols,
                (unsigned long long)g_u_with_all_v_nonempty, g_max_v_count_seen, dt);
    return 1;
}
