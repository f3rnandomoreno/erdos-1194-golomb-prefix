/* Decisor propio (árbitro) de:
 *   modo P:  P(l,N)  = existe regla de Golomb B con min B = 0, max B = l, {1..N} ⊆ B-B
 *   modo Q:  Q(W,N)  = existe regla de Golomb B ⊆ [0,W], 0 ∈ B, {1..N} ⊆ B-B
 *            (Q(W,N) <=> L_N <= W; Q es monótona en W y antimonótona en N)
 * Búsqueda: en cada nodo, para cada d<=N no medida se cuentan TODAS las parejas (x,x+d)
 * compatibles con las marcas actuales (comprobación hacia delante exacta) y se ramifica
 * sobre la d con menos opciones (MRV). Si alguna d tiene 0 opciones se poda.
 * Única simetría (opcional, solo modo P): reflexión x -> l-x, aplicada en la raíz al par
 * que mide 1: x <= floor((l-1)/2).
 * Uso: dec P l N [sym]   |  dec Q W N
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define NW 3          /* 192 bits */
typedef struct { uint64_t w[NW]; } bs;

static int W, N, MODE, SYM;
static long long nodes = 0;
static bs M, R, D;          /* marcas, marcas reflejadas (bit W-p), diferencias usadas */
static int marks[200], nmarks;

static inline int tst(const bs *a, int i) { return (a->w[i >> 6] >> (i & 63)) & 1; }
static inline void setb(bs *a, int i) { a->w[i >> 6] |= 1ULL << (i & 63); }
static inline bs shr(const bs *a, int s) {
    bs r; int q = s >> 6, b = s & 63;
    for (int i = 0; i < NW; i++) {
        uint64_t lo = (i + q < NW) ? a->w[i + q] : 0;
        uint64_t hi = (i + q + 1 < NW) ? a->w[i + q + 1] : 0;
        r.w[i] = b ? ((lo >> b) | (hi << (64 - b))) : lo;
    }
    return r;
}
static inline int anyand(const bs *a, const bs *b) {
    uint64_t t = 0; for (int i = 0; i < NW; i++) t |= a->w[i] & b->w[i]; return t != 0;
}
static inline void orin(bs *a, const bs *b) { for (int i = 0; i < NW; i++) a->w[i] |= b->w[i]; }

/* añade p (se supone admisible) */
static void addmark(int p) {
    bs a = shr(&M, p), b = shr(&R, W - p);
    orin(&a, &b);
    a.w[0] &= ~1ULL;
    orin(&D, &a);
    setb(&M, p); setb(&R, W - p);
    marks[nmarks++] = p;
}

static int okp[200]; static bs ndp[200];

static int search(int depth) {
    nodes++;
    /* admisibilidad de cada posición libre */
    for (int p = 0; p <= W; p++) {
        if (tst(&M, p)) { okp[p] = 0; continue; }
        bs a = shr(&M, p), b = shr(&R, W - p);
        if (anyand(&a, &b)) { okp[p] = 0; continue; }
        orin(&a, &b); a.w[0] &= ~1ULL;
        if (anyand(&a, &D)) { okp[p] = 0; continue; }
        okp[p] = 1; ndp[p] = a;
    }
    int bestd = -1, bestc = 1 << 30;
    if (depth == 0 && MODE == 'P' && SYM && !tst(&D, 1)) { bestd = 1; }
    else {
        for (int d = 1; d <= N; d++) {
            if (tst(&D, d)) continue;
            int c = 0;
            for (int x = 0; x + d <= W; x++) {
                int a = tst(&M, x), b = tst(&M, x + d);
                if (a && b) { fprintf(stderr, "inconsistencia\n"); exit(2); }
                if (a) { c += okp[x + d]; }
                else if (b) { c += okp[x]; }
                else if (okp[x] && okp[x + d] && !anyand(&ndp[x], &ndp[x + d])
                         && !tst(&ndp[x], d) && !tst(&ndp[x + d], d)) c++;
                if (c >= bestc) break;
            }
            if (c < bestc) { bestc = c; bestd = d; if (c == 0) return 0; }
        }
        if (bestd < 0) return 1; /* todas medidas */
    }
    int d = bestd;
    /* copia local de la admisibilidad (las tablas globales se reescriben en la recursión) */
    int ok2[200]; bs nd2[200];
    memcpy(ok2, okp, sizeof(int) * (W + 1));
    for (int p = 0; p <= W; p++) if (ok2[p]) nd2[p] = ndp[p];
    int xmax = W - d;
    if (depth == 0 && MODE == 'P' && SYM && d == 1) xmax = (W - 1) / 2;
    for (int x = 0; x <= xmax; x++) {
        int a = tst(&M, x), b = tst(&M, x + d);
        int feas;
        if (a) feas = ok2[x + d];
        else if (b) feas = ok2[x];
        else feas = ok2[x] && ok2[x + d] && !anyand(&nd2[x], &nd2[x + d])
                    && !tst(&nd2[x], d) && !tst(&nd2[x + d], d);
        if (!feas) continue;
        bs sM = M, sR = R, sD = D; int sn = nmarks;
        if (!a) addmark(x);
        if (!b) addmark(x + d);
        if (search(depth + 1)) return 1;
        M = sM; R = sR; D = sD; nmarks = sn;
    }
    return 0;
}

static int cmpi(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }

int main(int argc, char **argv) {
    if (argc < 4) { fprintf(stderr, "uso: dec P|Q W N [sym]\n"); return 1; }
    MODE = argv[1][0]; W = atoi(argv[2]); N = atoi(argv[3]); SYM = (argc > 4) ? atoi(argv[4]) : 0;
    if (W > 190) { fprintf(stderr, "W demasiado grande\n"); return 1; }
    memset(&M, 0, sizeof M); memset(&R, 0, sizeof R); memset(&D, 0, sizeof D); nmarks = 0;
    addmark(0);
    if (MODE == 'P') addmark(W);
    int r = search(0);
    if (r) {
        qsort(marks, nmarks, sizeof(int), cmpi);
        /* verificación independiente del testigo */
        int cnt[400] = {0}, bad = 0;
        for (int i = 0; i < nmarks; i++) for (int j = i + 1; j < nmarks; j++) cnt[marks[j] - marks[i]]++;
        for (int d = 1; d < 400; d++) if (cnt[d] > 1) bad = 1;
        for (int d = 1; d <= N; d++) if (cnt[d] != 1) bad = 1;
        if (marks[0] != 0 || marks[nmarks - 1] > W || (MODE == 'P' && marks[nmarks - 1] != W)) bad = 1;
        printf("SAT %c W=%d N=%d nodes=%lld %s marks:", MODE, W, N, nodes, bad ? "TESTIGO_MALO" : "ok");
        for (int i = 0; i < nmarks; i++) printf(" %d", marks[i]);
        printf("\n");
    } else printf("UNSAT %c W=%d N=%d nodes=%lld sym=%d\n", MODE, W, N, nodes, SYM);
    return 0;
}
