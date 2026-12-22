// Exact test: is there a Golomb ruler B with min B = 0, max B = L, and {1..N} subset of B-B?
// Method: branch on the least missing difference d; some pair (x, x+d) must be in B.
// Prune: every missing difference d' <= N must be realisable by a pair with at least one new mark
// among the currently admissible positions F (positions compatible with the current ruler).
// Symmetry: B and L-B are both solutions; at the root (d = 1) we require x <= (L-1)/2.
// Usage: pairs L N   -> prints "SAT marks..." or "UNSAT nodes=..."
#include <cstdio>
#include <cstdlib>
#include <bitset>
#include <vector>
#include <algorithm>
typedef std::bitset<256> BS;
int L, N; long long nodes = 0; std::vector<int> sol;
static bool addmark(BS &M, BS &D, std::vector<int> &mk, int y) {
  if (M[y]) return true;
  BS nd;
  for (int m : mk) { int e = m > y ? m - y : y - m; if (D[e] || nd[e]) return false; nd[e] = 1; }
  D |= nd; M[y] = 1; mk.push_back(y); return true;
}
static bool rec(const BS &M, const BS &D, const std::vector<int> &mk, bool root) {
  nodes++;
  int d = 1; while (d <= N && D[d]) d++;
  if (d > N) { sol = mk; return true; }
  // admissible new positions
  BS F; for (int y = 1; y < L; y++) if (!M[y]) {
    BS nd; bool ok = true;
    for (int m : mk) { int e = m > y ? m - y : y - m; if (D[e] || nd[e]) { ok = false; break; } nd[e] = 1; }
    if (ok) F[y] = 1; }
  // coverability of every missing difference
  for (int e = d; e <= N; e++) if (!D[e]) {
    bool can = false;
    for (int y = 1; y < L && !can; y++) if (F[y]) {
      if (y + e <= L && (M[y + e] || F[y + e])) can = true;
      else if (y - e >= 0 && M[y - e]) can = true;
    }
    if (!can) return false;
  }
  int xmax = L - d; if (root) xmax = (L - 1) / 2;
  for (int x = 0; x <= xmax; x++) {
    int z = x + d;
    if (M[x] && M[z]) continue; // would mean d already present
    if (!(M[x] || F[x]) || !(M[z] || F[z])) continue;
    BS M2 = M, D2 = D; std::vector<int> mk2 = mk;
    if (!addmark(M2, D2, mk2, x)) continue;
    if (!addmark(M2, D2, mk2, z)) continue;
    if (!D2[d]) continue;
    if (rec(M2, D2, mk2, false)) return true;
  }
  return false;
}
int main(int argc, char **argv) {
  if (argc != 3) { fprintf(stderr, "usage: pairs L N\n"); return 2; }
  L = atoi(argv[1]); N = atoi(argv[2]);
  if (L < 1 || L > 250) return 2;
  BS M, D; std::vector<int> mk; M[0] = 1; mk.push_back(0);
  addmark(M, D, mk, L);
  bool r = rec(M, D, mk, L >= 2);
  if (r) { printf("SAT L=%d N=%d nodes=%lld marks:", L, N, nodes); std::vector<int> s = sol; std::sort(s.begin(), s.end()); for (int v : s) printf(" %d", v); printf("\n"); }
  else printf("UNSAT L=%d N=%d nodes=%lld\n", L, N, nodes);
  return 0;
}
