// gcover3.cpp — misma búsqueda que gcover.cpp (ramificación en las marcas de izquierda
// a derecha, L fijado), generalizada a conjuntos de bits de 128 o 256 bits y con una poda
// de conteo más fina (P3'), opcional.  Ver gcover.cpp para (P1), (P2), (P3), (S).
//
// (P3') Conteo de diferencias pequeñas: con F, M (faltan, ⊂ [1,N]) y k marcas futuras Y ⊂ F,
//   toda d ∈ M se realiza por un par nuevo distinto, de uno de estos tipos:
//   (i)  (a_i, y), y ∈ Y:  cada y aporta como mucho c(y) = #{i : a_i ≥ y − N} diferencias ≤ N;
//        c es no creciente en y, así que Σ_{y∈Y} c(y) ≤ suma de c sobre los k menores de F;
//   (ii) pares dentro de Y ∪ {L}: como mucho min(C(k+1,2), |M ∩ [1, L−a_j−1]|)
//        (son diferencias distintas, ≤ L−a_j−1, y han de estar en M para contar).
//   Si para todo k admisible (k ≤ |F|, C(k+1,2) ≤ huecos libres en [1,L−a_j−1],
//   k(j+1)+C(k+1,2) ≤ valores libres en [1,L]) la cota es < |M|: poda.
//
// Uso: gcover3 L N | gcover3 scan N0 L0 Lmax [ckpt] | gcover3 maxcov L0 L1
// Entorno: NOSYM, NOCOUNT, NOCOVER, NOCOUNT2 desactivan (S), (P3), (P2), (P3').
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <chrono>
#include <vector>
#include <string>

typedef unsigned __int128 u128;
static inline int popc128(u128 x) {
    return __builtin_popcountll((uint64_t)x) + __builtin_popcountll((uint64_t)(x >> 64));
}
static inline int ctz128(u128 x) {
    uint64_t lo = (uint64_t)x;
    if (lo) return __builtin_ctzll(lo);
    return 64 + __builtin_ctzll((uint64_t)(x >> 64));
}

struct B256 {
    u128 lo, hi;
    B256() : lo(0), hi(0) {}
    B256(u128 l, u128 h) : lo(l), hi(h) {}
    static B256 bit(int k) { return k < 128 ? B256((u128)1 << k, 0) : B256(0, (u128)1 << (k - 128)); }
    B256 operator|(const B256 &o) const { return B256(lo | o.lo, hi | o.hi); }
    B256 operator&(const B256 &o) const { return B256(lo & o.lo, hi & o.hi); }
    B256 operator~() const { return B256(~lo, ~hi); }
    B256 &operator|=(const B256 &o) { lo |= o.lo; hi |= o.hi; return *this; }
    B256 operator<<(int k) const {
        if (k == 0) return *this;
        if (k >= 256) return B256();
        if (k >= 128) return B256(0, lo << (k - 128));
        return B256(lo << k, (hi << k) | (lo >> (128 - k)));
    }
    B256 operator>>(int k) const {
        if (k == 0) return *this;
        if (k >= 256) return B256();
        if (k >= 128) return B256(hi >> (k - 128), 0);
        return B256((lo >> k) | (hi << (128 - k)), hi >> k);
    }
    bool any() const { return (lo | hi) != 0; }
    int popc() const { return popc128(lo) + popc128(hi); }
    int ctz() const { return lo ? ctz128(lo) : 128 + ctz128(hi); }
    void clear_lowest() { if (lo) lo &= lo - 1; else hi &= hi - 1; }
    bool test(int k) const { return k < 128 ? ((lo >> k) & 1) : ((hi >> (k - 128)) & 1); }
};

struct W128 {
    u128 v;
    W128() : v(0) {}
    W128(u128 x) : v(x) {}
    static W128 bit(int k) { return W128((u128)1 << k); }
    W128 operator|(const W128 &o) const { return W128(v | o.v); }
    W128 operator&(const W128 &o) const { return W128(v & o.v); }
    W128 operator~() const { return W128(~v); }
    W128 &operator|=(const W128 &o) { v |= o.v; return *this; }
    W128 operator<<(int k) const { return k >= 128 ? W128() : W128(v << k); }
    W128 operator>>(int k) const { return k >= 128 ? W128() : W128(v >> k); }
    bool any() const { return v != 0; }
    int popc() const { return popc128(v); }
    int ctz() const { return ctz128(v); }
    void clear_lowest() { v &= v - 1; }
    bool test(int k) const { return (v >> k) & 1; }
};

static bool useSym = true, useCount = true, useCover = true, useCount2 = true;

template <class BS>
struct Solver {
    int L, N, pmax;
    BS MASKN, WINL;     // bits 1..N ; bits 0..L-1
    BS lowmask[260];    // lowmask[t] = bits 0..t-1
    int marks[260];
    int nmarks;
    uint64_t nodes;
    std::vector<int> witness;

    void setup(int L_, int N_) {
        L = L_; N = N_; pmax = (L - 1) / 2;
        lowmask[0] = BS();
        for (int t = 1; t < 260 && t <= L + 1; t++) lowmask[t] = lowmask[t - 1] | BS::bit(t - 1);
        MASKN = lowmask[N + 1] & ~BS::bit(0);
        WINL = lowmask[L];
    }

    // D: diferencias realizadas; Drev = {L − d : d ∈ D}; Lst = {a_j − a_i}; P = marcas izq.
    bool dfs(const BS &D, const BS &Drev, const BS &Lst, const BS &P, int aj) {
        nodes++;
        BS M = MASKN & ~D;
        if (!M.any()) {
            witness.assign(marks, marks + nmarks);
            witness.push_back(L);
            return true;
        }
        const int j = nmarks - 1;
        if (useSym && !D.test(1) && aj > pmax) return false;

        // (P1) F
        BS forb = Drev;   // y con L − y ∈ D
        for (int i = 0; i <= j; i++) {
            int a = marks[i];
            forb |= D << a;
            if (((L + a) & 1) == 0) forb |= BS::bit((L + a) / 2);
        }
        BS F = WINL & ~lowmask[aj + 1] & ~forb;

        if (useCover) {
            BS cov;
            for (int i = 0; i <= j; i++) cov |= F >> marks[i];
            BS t = F;
            while (t.any()) {
                int y = t.ctz(); t.clear_lowest();
                cov |= BS::bit(L - y);
                cov |= t >> y;
            }
            if ((M & ~cov).any()) return false;
        }
        if (useCount || useCount2) {
            int need = M.popc();
            int availAll = L - D.popc();
            int availWin = (lowmask[L - aj] & ~D).popc() - 1;  // [1, L−a_j−1] \ D (bit 0 excluido)
            int fsz = F.popc();
            int kmax = 0;
            bool ok = false;
            for (int k = 1; k <= fsz; k++) {
                int c = k * (k + 1) / 2;
                if (c > availWin) break;
                int nw = k * (j + 1) + c;
                if (nw > availAll) break;
                kmax = k;
                if (nw >= need) ok = true;
            }
            if (useCount && !ok) return false;
            if (useCount2) {
                // (P3') con k = kmax (la cota es creciente en k)
                int mw = (M & lowmask[L - aj]).popc();
                int c2 = kmax * (kmax + 1) / 2;
                int bound = c2 < mw ? c2 : mw;
                BS t = F;
                for (int k = 0; k < kmax && t.any(); k++) {
                    int y = t.ctz(); t.clear_lowest();
                    int cy = (y - N <= 0) ? (j + 1) : (P >> (y - N)).popc();
                    bound += cy;
                    if (bound >= need) break;
                }
                if (bound < need) return false;
            }
        }

        BS t = F;
        while (t.any()) {
            int y = t.ctz(); t.clear_lowest();
            int g = y - aj;
            BS nd = Lst << g;
            if (useSym) {
                if (g == 1 && aj > pmax) continue;
                if (L - y == 1 && y > pmax) continue;
            }
            BS nD = D | nd | BS::bit(L - y);
            BS nDrev = Drev | (P << (L - y)) | BS::bit(y);
            marks[nmarks++] = y;
            bool r = dfs(nD, nDrev, nd | BS::bit(0), P | BS::bit(y), y);
            nmarks--;
            if (r) return true;
        }
        return false;
    }

    bool solve(int L_, int N_, uint64_t &nd, double &secs) {
        setup(L_, N_);
        nodes = 0; witness.clear();
        auto t0 = std::chrono::steady_clock::now();
        bool r;
        if (N_ > L_) r = false;
        else if (L_ == 1) { r = (N_ <= 1); if (r) witness = {0, 1}; }
        else {
            marks[0] = 0; nmarks = 1;
            BS D = BS::bit(L_);
            BS Drev = BS::bit(0);
            r = dfs(D, Drev, BS::bit(0), BS::bit(0), 0);
        }
        secs = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
        nd = nodes;
        return r;
    }
};

static Solver<W128> S128;
static Solver<B256> S256;
static std::vector<int> lastWitness;
static bool solveAny(int L, int N, uint64_t &nd, double &s) {
    bool r;
    if (L <= 126) { r = S128.solve(L, N, nd, s); lastWitness = S128.witness; }
    else if (L <= 254) { r = S256.solve(L, N, nd, s); lastWitness = S256.witness; }
    else { fprintf(stderr, "L <= 254\n"); exit(2); }
    return r;
}

static int coverage(const std::vector<int> &B) {
    std::vector<int> seen(600, 0);
    for (size_t i = 0; i < B.size(); i++)
        for (size_t k = i + 1; k < B.size(); k++) seen[B[k] - B[i]]++;
    int n = 0; while (n + 1 < 600 && seen[n + 1]) n++;
    return n;
}
static std::string wstr(const std::vector<int> &B) {
    std::string s = "[";
    for (size_t i = 0; i < B.size(); i++) { if (i) s += ","; s += std::to_string(B[i]); }
    return s + "]";
}

int main(int argc, char **argv) {
    if (getenv("NOSYM")) useSym = false;
    if (getenv("NOCOUNT")) useCount = false;
    if (getenv("NOCOVER")) useCover = false;
    if (getenv("NOCOUNT2")) useCount2 = false;
    if (getenv("FORCE256")) {}  // ver abajo
    bool force256 = getenv("FORCE256") != nullptr;
    auto solveX = [&](int L, int N, uint64_t &nd, double &s) {
        if (force256) { bool r = S256.solve(L, N, nd, s); lastWitness = S256.witness; return r; }
        return solveAny(L, N, nd, s);
    };
    if (argc >= 4 && strcmp(argv[1], "maxcov") == 0) {
        int l0 = atoi(argv[2]), l1 = atoi(argv[3]);
        for (int l = l0; l <= l1; l++) {
            int n = 1; uint64_t nd, tot = 0; double s, ts = 0; std::vector<int> w;
            while (true) {
                bool r = solveX(l, n, nd, s); tot += nd; ts += s;
                if (!r) break;
                w = lastWitness; n = coverage(lastWitness) + 1;
            }
            printf("L=%d M(L)=%d nodes=%llu time=%.3f ejemplo=%s\n", l, n - 1,
                   (unsigned long long)tot, ts, wstr(w).c_str());
            fflush(stdout);
        }
        return 0;
    }
    if (argc >= 5 && strcmp(argv[1], "scan") == 0) {
        int Ncur = atoi(argv[2]), l = atoi(argv[3]), lmax = atoi(argv[4]);
        const char *ck = argc >= 6 ? argv[5] : nullptr;
        if (ck) {
            FILE *f = fopen(ck, "r");
            if (f) { int a, b; if (fscanf(f, "%d %d", &a, &b) == 2) { Ncur = a; l = b; } fclose(f); }
        }
        while (l <= lmax) {
            uint64_t nd; double s;
            bool r = solveX(l, Ncur, nd, s);
            if (r) {
                int c = coverage(lastWitness);
                printf("SAT   L=%d N=%d nodes=%llu time=%.3f cover=%d witness=%s\n", l, Ncur,
                       (unsigned long long)nd, s, c, wstr(lastWitness).c_str());
                for (int n = Ncur; n <= c; n++) printf("RESULT L_%d = %d\n", n, l);
                Ncur = c + 1;
            } else {
                printf("UNSAT L=%d N=%d nodes=%llu time=%.3f\n", l, Ncur, (unsigned long long)nd, s);
                l++;
            }
            fflush(stdout);
            if (ck) { FILE *f = fopen(ck, "w"); if (f) { fprintf(f, "%d %d\n", Ncur, l); fclose(f); } }
        }
        return 0;
    }
    if (argc >= 3) {
        int l = atoi(argv[1]), n = atoi(argv[2]);
        uint64_t nd; double s;
        bool r = solveX(l, n, nd, s);
        if (r) printf("SAT L=%d N=%d nodes=%llu time=%.3f witness=%s cover=%d\n", l, n,
                      (unsigned long long)nd, s, wstr(lastWitness).c_str(), coverage(lastWitness));
        else printf("UNSAT L=%d N=%d nodes=%llu time=%.3f\n", l, n, (unsigned long long)nd, s);
        return 0;
    }
    fprintf(stderr, "uso: gcover3 L N | gcover3 scan N0 L0 Lmax [ckpt] | gcover3 maxcov L0 L1\n");
    return 2;
}
