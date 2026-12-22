// gcover.cpp — solver exacto independiente para L_N (Erdős 1194).
//
// Pregunta de decisión  P(L, N):  ¿existe B ⊂ [0, L] con 0, L ∈ B, B de Golomb
// (todas las diferencias positivas distintas) y {1..N} ⊆ B − B ?
//
// MÉTODO: ramificación sobre las MARCAS de izquierda a derecha.
//   Nodo = prefijo 0 = a_0 < a_1 < ... < a_j  (todas las marcas de B que son ≤ a_j)
//          más la marca final L (fijada desde el principio).
//   Hijos = siguiente marca y ∈ (a_j, L) compatible (Golomb) con las ya puestas.
//   Éxito  = las marcas puestas ∪ {L} ya cubren 1..N  (se devuelve ese conjunto).
//
// PODAS (todas son condiciones NECESARIAS; ver el informe para la prueba):
//   (P1) Golomb: y sólo puede ponerse si las diferencias nuevas {y − a_i} ∪ {L − y}
//        son distintas entre sí y no estaban ya en D.  F = conjunto de tales y.
//   (P2) Cubribilidad: cada diferencia d ≤ N que falte debe poder realizarse por un
//        par con al menos una marca futura, y toda marca futura está en F:
//        d ∈ (F − a_i)  ∪  (L − F)  ∪  (F − F).  Si alguna d no lo está: poda.
//   (P3) Conteo: con k marcas futuras aparecen exactamente k(j+1) + C(k+1,2)
//        diferencias nuevas, distintas y fuera de D; las k+1 marcas (futuras + L)
//        forman un conjunto de Sidon dentro de [a_j+1, L], por lo que sus C(k+1,2)
//        diferencias son valores distintos de [1, L−a_j−1] \ D; y k ≤ |F|.
//        Si ningún k admisible da ≥ |faltan| diferencias nuevas: poda.
//   (S) Simetría por reflexión B -> L − B: se exige que el único par (p, p+1) que
//        realiza la diferencia 1 cumpla p ≤ pmax = floor((L−1)/2). (Si B no lo cumple,
//        su reflejada sí: p' = L−1−p.)
//
// Uso:
//   gcover L N            -> decide P(L,N); imprime SAT + testigo o UNSAT, nodos, tiempo.
//   gcover scan N0 L0 Lmax [ckpt]
//                         -> recorre longitudes ℓ = L0.. y valores N = N0..; para cada
//                            ℓ resuelve P(ℓ, Ncur); si SAT, registra L_Ncur = ℓ (y los N
//                            siguientes que el testigo ya cubra); si UNSAT, pasa a ℓ+1.
//   Opción de entorno NOSYM=1 desactiva la simetría (S); NOCOUNT=1 desactiva (P3);
//   NOCOVER=1 desactiva (P2) (para controles cruzados).
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <chrono>
#include <vector>
#include <string>

typedef unsigned __int128 u128;
static inline u128 bit(int k) { return ((u128)1) << k; }
static inline int popc(u128 x) {
    return __builtin_popcountll((uint64_t)x) + __builtin_popcountll((uint64_t)(x >> 64));
}
static inline int ctz128(u128 x) {
    uint64_t lo = (uint64_t)x;
    if (lo) return __builtin_ctzll(lo);
    return 64 + __builtin_ctzll((uint64_t)(x >> 64));
}

static int L, N, pmax;
static u128 MASKN;      // bits 1..N
static int marks[128];  // a_0..a_j
static int nmarks;
static uint64_t nodes;
static bool useSym = true, useCount = true, useCover = true;
static std::vector<int> witness;

// D   = diferencias realizadas por las marcas actuales (incluida L)
// Lst = { a_j − a_i : i ≤ j }  (contiene 0)
// P   = posiciones de las marcas izquierdas a_0..a_j
static bool dfs(u128 D, u128 Lst, u128 P, int aj) {
    nodes++;
    u128 M = MASKN & ~D;  // diferencias ≤ N que faltan
    if (M == 0) {
        witness.assign(marks, marks + nmarks);
        witness.push_back(L);
        return true;
    }
    const int j = nmarks - 1;
    // (S) la diferencia 1 aún no está: su par (p,p+1) tendrá p ≥ a_j, y debe ser p ≤ pmax
    if (useSym && !(D & bit(1)) && aj > pmax) return false;

    // (P1) posiciones futuras admisibles F ⊂ (a_j, L)
    u128 forb = 0;
    for (int i = 0; i <= j; i++) {
        int a = marks[i];
        forb |= D << a;                       // y − a ∈ D
        if (((L + a) & 1) == 0) forb |= bit((L + a) / 2);  // L − y = y − a
    }
    // y con L − y ∈ D
    {
        u128 t = D;
        while (t) { int d = ctz128(t); t &= t - 1; if (d <= L) forb |= bit(L - d); }
    }
    u128 window = 0;
    for (int y = aj + 1; y <= L - 1; y++) window |= bit(y);
    u128 F = window & ~forb;

    if (useCover) {
        // (P2) cubribilidad de las diferencias que faltan
        u128 cov = 0;
        for (int i = 0; i <= j; i++) cov |= F >> marks[i];
        u128 t = F;
        while (t) {
            int y = ctz128(t); t &= t - 1;
            cov |= bit(L - y);          // par (y, L)
            cov |= t >> y;              // pares (y, y') con y' > y, ambos futuros
        }
        if (M & ~cov) return false;
    }
    if (useCount) {
        // (P3) conteo
        int need = popc(M);
        int availAll = L - popc(D & ~(u128)1);        // valores de [1,L] fuera de D
        u128 w = 0; for (int d = 1; d <= L - aj - 1; d++) w |= bit(d);
        int availWin = popc(w & ~D);                  // valores de [1, L−a_j−1] fuera de D
        int fsz = popc(F);
        bool ok = false;
        for (int k = 1; k <= fsz; k++) {
            int c = k * (k + 1) / 2;
            if (c > availWin) break;
            int nw = k * (j + 1) + c;
            if (nw > availAll) break;
            if (nw >= need) { ok = true; break; }
        }
        if (!ok) return false;
    }

    // ramificar: siguiente marca y ∈ F, en orden creciente
    u128 t = F;
    while (t) {
        int y = ctz128(t); t &= t - 1;
        int g = y - aj;
        u128 nd = Lst << g;                   // {y − a_i}
        u128 newD = nd | bit(L - y);
        // (S) si y realiza la diferencia 1 con p > pmax, descartar
        if (useSym) {
            if (g == 1 && aj > pmax) continue;      // par (a_j, y)
            if (L - y == 1 && y > pmax) continue;   // par (y, L): p = y = L−1
        }
        marks[nmarks++] = y;
        bool r = dfs(D | newD, nd | 1, P | bit(y), y);
        nmarks--;
        if (r) return true;
    }
    return false;
}

static void setup(int L_, int N_) {
    L = L_; N = N_;
    pmax = (L - 1) / 2;
    MASKN = 0; for (int d = 1; d <= N; d++) MASKN |= bit(d);
}

// Resuelve P(L,N). Devuelve true si existe; rellena witness.
static bool solve(int L_, int N_, uint64_t &nd, double &secs) {
    setup(L_, N_);
    nodes = 0; witness.clear();
    auto t0 = std::chrono::steady_clock::now();
    bool r;
    if (N_ > L_) r = false;   // imposible: las diferencias son ≤ L
    else {
        marks[0] = 0; nmarks = 1;
        u128 D = bit(L_);  // par (0, L)
        if (L_ == 1) { // B = {0,1}
            r = (N_ <= 1);
            if (r) { witness = {0, 1}; }
        } else {
            r = dfs(D, (u128)1, (u128)1, 0);
        }
    }
    auto t1 = std::chrono::steady_clock::now();
    secs = std::chrono::duration<double>(t1 - t0).count();
    nd = nodes;
    return r;
}

static int coverage(const std::vector<int> &B) {  // mayor n con 1..n ⊆ B−B
    std::vector<int> seen(256, 0);
    for (size_t i = 0; i < B.size(); i++)
        for (size_t k = i + 1; k < B.size(); k++) seen[B[k] - B[i]]++;
    int n = 0; while (n + 1 < 256 && seen[n + 1]) n++;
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
    if (argc >= 3 && strcmp(argv[1], "scan") != 0 && strcmp(argv[1], "maxcov") != 0) {
        int l = atoi(argv[1]), n = atoi(argv[2]);
        if (l > 126) { fprintf(stderr, "L <= 126\n"); return 2; }
        uint64_t nd; double s;
        bool r = solve(l, n, nd, s);
        if (r) printf("SAT L=%d N=%d nodes=%llu time=%.3f witness=%s cover=%d\n", l, n,
                      (unsigned long long)nd, s, wstr(witness).c_str(), coverage(witness));
        else printf("UNSAT L=%d N=%d nodes=%llu time=%.3f\n", l, n, (unsigned long long)nd, s);
        fflush(stdout);
        return 0;
    }
    if (argc >= 5 && strcmp(argv[1], "scan") == 0) {
        int Ncur = atoi(argv[2]), l = atoi(argv[3]), lmax = atoi(argv[4]);
        const char *ck = argc >= 6 ? argv[5] : nullptr;
        // reanudación: el fichero de control guarda "Ncur l" del siguiente problema pendiente
        if (ck) {
            FILE *f = fopen(ck, "r");
            if (f) { int a, b; if (fscanf(f, "%d %d", &a, &b) == 2) { Ncur = a; l = b; } fclose(f); }
        }
        while (l <= lmax) {
            uint64_t nd; double s;
            bool r = solve(l, Ncur, nd, s);
            if (r) {
                int c = coverage(witness);
                printf("SAT   L=%d N=%d nodes=%llu time=%.3f cover=%d witness=%s\n", l, Ncur,
                       (unsigned long long)nd, s, c, wstr(witness).c_str());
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
    if (argc >= 4 && strcmp(argv[1], "maxcov") == 0) {
        // M(L) = máx N con P(L,N), para L = L0..L1 (N creciente hasta UNSAT)
        int l0 = atoi(argv[2]), l1 = atoi(argv[3]);
        for (int l = l0; l <= l1; l++) {
            int n = 1; uint64_t nd, tot = 0; double s, ts = 0; std::vector<int> w;
            while (true) {
                bool r = solve(l, n, nd, s); tot += nd; ts += s;
                if (!r) break;
                w = witness; n = coverage(witness) + 1;
            }
            printf("L=%d M(L)=%d nodes=%llu time=%.3f ejemplo=%s\n", l, n - 1,
                   (unsigned long long)tot, ts, wstr(w).c_str());
            fflush(stdout);
        }
        return 0;
    }
    fprintf(stderr, "uso: gcover L N | gcover scan N0 L0 Lmax [ckpt] | gcover maxcov L0 L1\n");
    return 2;
}
