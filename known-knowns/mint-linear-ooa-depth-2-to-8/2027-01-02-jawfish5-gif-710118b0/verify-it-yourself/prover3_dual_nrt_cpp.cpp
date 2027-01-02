/*
 * Independent Skeptic Prover #3 (Dual NRT-Code Formulation)
 * Written from scratch without reading exact_ooa_f3.cpp or independent_prover.py.
 *
 * Searches directly for a linear [(s, 2), 2s-6, >= 6] NRT-metric code C over F_3
 * (dual of linear OOA(3^6, s, F_3, 2, 5)):
 *
 * Case A (some triple of blocks {0,1,2} supports NO nonzero codeword of C):
 *   C has a unique systematic generator matrix H = [Q | I_{2(s-3)}] where Q is 2(s-3) x 6.
 *   We maintain tw[p] = min tail RT-weight among codewords of C_j with head p in F_3^6
 *   (tw[0] = 0), and directly check w_RT(p + a*q0 + b*q1) + tw[p] + (b!=0 ? 2 : 1) >= 6
 *   for every reachable head p with tw[p] <= 4 and every nonzero (a, b) in F_3^2.
 *   Symmetry: Stab({0,1,2}) = B_2(F_3) wr S_3 (size 10,368) reduces block 3 to 11 orbits;
 *   NO further orbit reduction or orbit-index ordering on blocks 4..s-1.
 *
 * Case B (every triple of blocks supports a nonzero codeword of C):
 *   WLOG parity-check blocks 0,1,2 are (e0,e1), (e2,e3), (e4, e1+e3), so C contains
 *   h0 = (0, 2, 0, 2, 0, 1 | 0...0) of RT-weight 6. Every remaining block j >= 3
 *   adds 2 rows to H and must preserve d_RT(C) >= 6 while supporting nonzero codewords
 *   on {0,1,j}, {0,2,j}, {1,2,j}.
 */
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <mutex>
#include <set>
#include <thread>
#include <vector>

static constexpr int N6 = 729;
static uint8_t D[N6][6];
static uint8_t WRT6[N6];
static uint16_t VADD[N6][N6];
static uint16_t VNEG[N6];

static int enc6(const uint8_t d[6]) {
    int x = 0;
    for (int i = 5; i >= 0; --i) x = x * 3 + d[i];
    return x;
}

static void init_tables() {
    for (int x = 0; x < N6; ++x) {
        int y = x;
        for (int i = 0; i < 6; ++i) { D[x][i] = y % 3; y /= 3; }
        int w = 0;
        for (int b = 0; b < 3; ++b) {
            if (D[x][2*b + 1] != 0) w += 2;
            else if (D[x][2*b] != 0) w += 1;
        }
        WRT6[x] = (uint8_t)w;
    }
    for (int x = 0; x < N6; ++x) {
        uint8_t nd[6];
        for (int i = 0; i < 6; ++i) nd[i] = (3 - D[x][i]) % 3;
        VNEG[x] = (uint16_t)enc6(nd);
        for (int y = 0; y < N6; ++y) {
            uint8_t sd[6];
            for (int i = 0; i < 6; ++i) sd[i] = (D[x][i] + D[y][i]) % 3;
            VADD[x][y] = (uint16_t)enc6(sd);
        }
    }
}

struct RowBlock {
    uint16_t q0, q1;
    bool operator<(const RowBlock &o) const { return q0 != o.q0 ? q0 < o.q0 : q1 < o.q1; }
    bool operator==(const RowBlock &o) const { return q0 == o.q0 && q1 == o.q1; }
};

static RowBlock canon_rb(uint16_t q0, uint16_t q1) {
    for (int i = 0; i < 6; ++i) {
        if (D[q0][i] != 0) { if (D[q0][i] == 2) q0 = VNEG[q0]; break; }
    }
    uint16_t q0n = VNEG[q0];
    uint16_t best = N6;
    uint16_t cands[6] = {
        q1, VADD[q1][q0], VADD[q1][q0n],
        VNEG[q1], VADD[VNEG[q1]][q0], VADD[VNEG[q1]][q0n]
    };
    for (int i = 0; i < 6; ++i) if (cands[i] < best) best = cands[i];
    return {q0, best};
}

static inline bool dual_rb_ok(const uint8_t tw[N6], const RowBlock &rb, const uint8_t wrt_head[N6]) {
    uint16_t q0 = rb.q0, q0n = VNEG[q0];
    uint16_t q1 = rb.q1, q1n = VNEG[q1];
    uint16_t s2[6] = {q1, q1n, VADD[q1][q0], VADD[q1][q0n], VADD[q1n][q0], VADD[q1n][q0n]};
    for (int p = 0; p < N6; ++p) {
        uint8_t t = tw[p];
        if (t >= 5) continue;
        if (wrt_head[VADD[p][q0]] + t + 1 < 6) return false;
        if (wrt_head[VADD[p][q0n]] + t + 1 < 6) return false;
        if (t <= 3) {
            for (int j = 0; j < 6; ++j) {
                if (wrt_head[VADD[p][s2[j]]] + t + 2 < 6) return false;
            }
        }
    }
    return true;
}

static inline void dual_apply_rb(const uint8_t cur[N6], const RowBlock &rb, uint8_t nxt[N6]) {
    std::memcpy(nxt, cur, N6);
    uint16_t q0 = rb.q0, q0n = VNEG[q0];
    uint16_t q1 = rb.q1, q1n = VNEG[q1];
    uint16_t s2[6] = {q1, q1n, VADD[q1][q0], VADD[q1][q0n], VADD[q1n][q0], VADD[q1n][q0n]};
    for (int p = 0; p < N6; ++p) {
        uint8_t t = cur[p];
        if (t >= 5) continue;
        uint8_t t1 = t + 1;
        uint16_t y1 = VADD[p][q0]; if (t1 < nxt[y1]) nxt[y1] = t1;
        uint16_t y2 = VADD[p][q0n]; if (t1 < nxt[y2]) nxt[y2] = t1;
        if (t <= 3) {
            uint8_t t2 = t + 2;
            for (int j = 0; j < 6; ++j) {
                uint16_t z = VADD[p][s2[j]];
                if (t2 < nxt[z]) nxt[z] = t2;
            }
        }
    }
}

static int rank6(const std::vector<uint16_t> &cols) {
    int n = (int)cols.size();
    int A[6][8];
    for (int r = 0; r < 6; ++r)
        for (int c = 0; c < n; ++c) A[r][c] = D[cols[c]][r];
    int rk = 0;
    for (int c = 0; c < n && rk < 6; ++c) {
        int piv = -1;
        for (int r = rk; r < 6; ++r) if (A[r][c]) { piv = r; break; }
        if (piv < 0) continue;
        for (int j = c; j < n; ++j) std::swap(A[rk][j], A[piv][j]);
        int inv = (A[rk][c] == 1) ? 1 : 2;
        for (int j = c; j < n; ++j) A[rk][j] = (A[rk][j] * inv) % 3;
        for (int r = 0; r < 6; ++r) if (r != rk && A[r][c]) {
            int f = A[r][c];
            for (int j = c; j < n; ++j) A[r][j] = (A[r][j] + 3 - (f * A[rk][j]) % 3) % 3;
        }
        rk++;
    }
    return rk;
}

struct Sym { uint8_t perm[3]; uint8_t a[3], b[3], c[3]; };
static uint16_t apply_sym_vec(const Sym &g, uint16_t x) {
    uint8_t out[6];
    for (int i = 0; i < 3; ++i) {
        int pi = g.perm[i];
        out[2*pi]     = (uint8_t)((g.a[i]*D[x][2*i] + g.b[i]*D[x][2*i+1]) % 3);
        out[2*pi + 1] = (uint8_t)((g.c[i]*D[x][2*i+1]) % 3);
    }
    return (uint16_t)enc6(out);
}
static RowBlock apply_sym_rb(const Sym &g, const RowBlock &rb) {
    return canon_rb(apply_sym_vec(g, rb.q0), apply_sym_vec(g, rb.q1));
}

static std::atomic<bool> g_found{false};
static std::mutex g_mtx;
static std::vector<RowBlock> g_sol_rbs;
static std::atomic<uint64_t> g_nodes{0};
static int g_S = 8;

static bool search_dual(int placed, const uint8_t tw[N6], const std::vector<RowBlock> &cands,
                        const uint8_t wrt_head[N6], std::vector<RowBlock> &cur_sol, uint64_t &loc_nodes) {
    if (g_found.load(std::memory_order_relaxed)) return false;
    int need = (g_S - 3) - placed;
    if (need == 0) {
        std::lock_guard<std::mutex> lk(g_mtx);
        if (!g_found.load()) { g_sol_rbs = cur_sol; g_found.store(true); }
        return true;
    }
    int nc = (int)cands.size();
    if (nc < need) return false;
    if (need == 1) {
        cur_sol.push_back(cands[0]);
        std::lock_guard<std::mutex> lk(g_mtx);
        if (!g_found.load()) { g_sol_rbs = cur_sol; g_found.store(true); }
        cur_sol.pop_back();
        return true;
    }
    uint8_t nxt[N6];
    std::vector<RowBlock> sub;
    sub.reserve(nc);
    for (int i = 0; i <= nc - need; ++i) {
        if (g_found.load(std::memory_order_relaxed)) return false;
        loc_nodes++;
        dual_apply_rb(tw, cands[i], nxt);
        sub.clear();
        for (int j = i + 1; j < nc; ++j) {
            if (dual_rb_ok(nxt, cands[j], wrt_head)) sub.push_back(cands[j]);
        }
        if ((int)sub.size() < need - 1) continue;
        cur_sol.push_back(cands[i]);
        if (search_dual(placed + 1, nxt, sub, wrt_head, cur_sol, loc_nodes)) return true;
        cur_sol.pop_back();
    }
    return false;
}

int main(int argc, char **argv) {
    if (argc < 4) { std::fprintf(stderr, "Usage: %s <s> <threads> <out_G>\n", argv[0]); return 2; }
    g_S = std::atoi(argv[1]);
    int nthreads = std::atoi(argv[2]);
    std::string out_G = argv[3];
    auto t0 = std::chrono::steady_clock::now();
    init_tables();

    // =========================================================================
    // CASE B (dual): Every triple of blocks supports a nonzero dual codeword.
    // Head blocks are B0=(e0,e1), B1=(e2,e3), B2=(e4, e1+e3).
    // For any vector x in F_3^6, wrt_headB[x] = min NRT weight of a vector c on
    // blocks 0,1,2 such that G_{0,1,2} * c^T = x (99 if x not in span(e0..e4)).
    // =========================================================================
    {
        uint8_t wrt_headB[N6];
        std::memset(wrt_headB, 99, N6);
        uint16_t e0=1, e1=3, e2=9, e3=27, e4=81, v2=VADD[e1][e3];
        for (int c0=0;c0<3;++c0) for (int c1=0;c1<3;++c1)
        for (int c2=0;c2<3;++c2) for (int c3=0;c3<3;++c3)
        for (int c4=0;c4<3;++c4) for (int c5=0;c5<3;++c5) {
            int w = (c1?2:(c0?1:0)) + (c3?2:(c2?1:0)) + (c5?2:(c4?1:0));
            uint8_t d[6] = {
                (uint8_t)c0,
                (uint8_t)((c1 + c5) % 3),
                (uint8_t)c2,
                (uint8_t)((c3 + c5) % 3),
                (uint8_t)c4,
                0
            };
            int x = enc6(d);
            if (w < wrt_headB[x]) wrt_headB[x] = (uint8_t)w;
        }
        uint8_t twB[N6]; std::memset(twB, 99, N6); twB[0] = 0;
        std::vector<RowBlock> candsB;
        for (uint16_t q0 = 1; q0 < N6; ++q0) {
            bool proj = false;
            for (int i = 0; i < 6; ++i) if (D[q0][i]) { proj = (D[q0][i] == 1); break; }
            if (!proj) continue;
            for (uint16_t q1 = 1; q1 < N6; ++q1) {
                if (q1 == q0 || q1 == VNEG[q0]) continue;
                RowBlock rb = canon_rb(q0, q1);
                if (rb.q1 != q1) continue;
                if (!dual_rb_ok(twB, rb, wrt_headB)) continue;
                // Must support nonzero codeword on {0,1,j}, {0,2,j}, {1,2,j} <=> rank <= 5
                if (rank6({e0,e1,e2,e3,rb.q0,rb.q1}) <= 5 &&
                    rank6({e0,e1,e4,v2,rb.q0,rb.q1}) <= 5 &&
                    rank6({e2,e3,e4,v2,rb.q0,rb.q1}) <= 5) {
                    candsB.push_back(rb);
                }
            }
        }
        std::sort(candsB.begin(), candsB.end());
        uint64_t locB = 0;
        std::vector<RowBlock> solB;
        search_dual(0, twB, candsB, wrt_headB, solB, locB);
        g_nodes += locB;
        double dtB = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
        std::printf("[Dual Case B] s=%d: cands=%zu, done in %.3fs, nodes=%llu, found=%d\n",
                    g_S, candsB.size(), dtB, (unsigned long long)locB, (int)g_found.load());
        std::fflush(stdout);
        if (g_found.load()) return 0;
    }

    // =========================================================================
    // CASE A (dual): Systematic dual generator H = [Q | I_{2(s-3)}].
    // =========================================================================
    uint8_t tw0[N6];
    std::memset(tw0, 99, N6);
    tw0[0] = 0;

    std::vector<RowBlock> all_rb;
    for (uint16_t q0 = 1; q0 < N6; ++q0) {
        bool proj = false;
        for (int i = 0; i < 6; ++i) if (D[q0][i]) { proj = (D[q0][i] == 1); break; }
        if (!proj || WRT6[q0] < 5) continue;
        for (uint16_t q1 = 1; q1 < N6; ++q1) {
            if (q1 == q0 || q1 == VNEG[q0]) continue;
            RowBlock rb = canon_rb(q0, q1);
            if (rb.q1 != q1) continue;
            if (dual_rb_ok(tw0, rb, WRT6)) all_rb.push_back(rb);
        }
    }
    std::sort(all_rb.begin(), all_rb.end());

    std::vector<Sym> gens;
    {
        Sym g;
        auto id = [&]() { for (int i=0;i<3;++i){g.perm[i]=i; g.a[i]=1; g.b[i]=0; g.c[i]=1;} };
        id(); g.perm[0]=1; g.perm[1]=0; gens.push_back(g);
        id(); g.perm[0]=1; g.perm[1]=2; g.perm[2]=0; gens.push_back(g);
        id(); g.a[0]=2; gens.push_back(g);
        id(); g.b[0]=1; gens.push_back(g);
        id(); g.c[0]=2; gens.push_back(g);
    }
    std::set<RowBlock> unvis(all_rb.begin(), all_rb.end());
    std::vector<RowBlock> reps;
    size_t tot_orb = 0;
    while (!unvis.empty()) {
        RowBlock st = *unvis.begin();
        std::set<RowBlock> orb = {st};
        std::vector<RowBlock> q = {st};
        while (!q.empty()) {
            RowBlock cur = q.back(); q.pop_back();
            for (const auto &g : gens) {
                RowBlock nf = apply_sym_rb(g, cur);
                if (orb.insert(nf).second) q.push_back(nf);
            }
        }
        for (const auto &x : orb) unvis.erase(x);
        tot_orb += orb.size();
        reps.push_back(*orb.begin());
    }
    std::printf("[Dual Case A] valid row-blocks=%zu, %zu orbits covering %zu\n",
                all_rb.size(), reps.size(), tot_orb);
    std::fflush(stdout);

    std::atomic<size_t> next_orb{0};
    auto worker = [&]() {
        uint64_t loc = 0;
        while (!g_found.load(std::memory_order_relaxed)) {
            size_t oi = next_orb.fetch_add(1);
            if (oi >= reps.size()) break;
            uint8_t tw1[N6];
            dual_apply_rb(tw0, reps[oi], tw1);
            std::vector<RowBlock> surv;
            for (const auto &rb : all_rb) {
                if (dual_rb_ok(tw1, rb, WRT6)) surv.push_back(rb);
            }
            std::vector<RowBlock> sol = {reps[oi]};
            search_dual(1, tw1, surv, WRT6, sol, loc);
        }
        g_nodes += loc;
    };
    std::vector<std::thread> pool;
    for (int i = 0; i < nthreads; ++i) pool.emplace_back(worker);
    for (auto &th : pool) th.join();

    double dt = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
    if (g_found.load()) {
        std::ofstream out(out_G);
        for (int r = 0; r < 6; ++r) {
            for (int c = 0; c < 6; ++c) out << (r == c ? 1 : 0) << " ";
            for (size_t i = 0; i < g_sol_rbs.size(); ++i) {
                out << (int)D[VNEG[g_sol_rbs[i].q0]][r] << " " << (int)D[VNEG[g_sol_rbs[i].q1]][r];
                if (i + 1 < g_sol_rbs.size()) out << " ";
            }
            out << "\n";
        }
        std::printf("FOUND DUAL [(%d, 2), %d, >=6]_3 code in %.2fs, nodes=%llu, G saved to %s\n",
                    g_S, 2*g_S - 6, dt, (unsigned long long)g_nodes.load(), out_G.c_str());
        return 0;
    } else {
        std::printf("PROVEN INFEASIBLE (Dual Prover #3): no [(%d, 2), %d, >=6]_3 code exists! elapsed=%.2fs, nodes=%llu\n",
                    g_S, 2*g_S - 6, dt, (unsigned long long)g_nodes.load());
        return 1;
    }
}
