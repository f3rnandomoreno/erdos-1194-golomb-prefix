/* Fuerza bruta del árbitro: enumera TODAS las reglas de Golomb {0 < m1 < ... < mk} con mk <= WMAX
 * (DFS en orden creciente, sólo se comprueba la propiedad de Golomb, sin otra poda).
 * Para cada longitud l = mk: número de reglas (para cotejar con OEIS A169942) y
 * best[l] = mayor n tal que la regla mide 1..n.  De ahí L_N = min{ l : best[l] >= N }.
 */
#include <stdio.h>
#include <stdlib.h>
static int WMAX;
static int marks[64], k;
static unsigned char used[512];
static long long cnt[256]; static int best[256];
static void rec(void) {
    int last = marks[k - 1];
    /* registrar la regla actual (k >= 2) */
    if (k >= 2) {
        cnt[last]++;
        int n = 0; while (n + 1 <= last && used[n + 1]) n++;
        if (n > best[last]) best[last] = n;
    }
    for (int p = last + 1; p <= WMAX; p++) {
        int ok = 1, i;
        for (i = 0; i < k; i++) { int d = p - marks[i]; if (used[d]) { ok = 0; break; } used[d] = 2; }
        /* deshacer marcas temporales y comprobar duplicados internos (imposible: p-marks[i] distintos) */
        for (int j = 0; j < i; j++) used[p - marks[j]] = 0;
        if (!ok) continue;
        for (i = 0; i < k; i++) used[p - marks[i]] = 1;
        marks[k++] = p;
        rec();
        k--;
        for (i = 0; i < k; i++) used[p - marks[i]] = 0;
    }
}
int main(int argc, char **argv) {
    WMAX = atoi(argv[1]);
    marks[0] = 0; k = 1;
    rec();
    for (int l = 1; l <= WMAX; l++) printf("len %d rulers %lld bestprefix %d\n", l, cnt[l], best[l]);
    int N = 1, l = 1;
    for (N = 1; ; N++) {
        int L = -1; for (l = 1; l <= WMAX; l++) if (best[l] >= N) { L = l; break; }
        if (L < 0) { printf("L_%d > %d\n", N, WMAX); break; }
        printf("L_%d = %d\n", N, L);
    }
    return 0;
}
