#!/usr/bin/env python
"""Comprobación cruzada independiente por SAT (pysat + CaDiCaL 1.9.5).

Modelo de P(L, N) — sin simetrías ni podas, sólo la definición:
  x_i (0 ≤ i ≤ L)        : i ∈ B.   Unidades x_0, x_L.
  y_{i,d} (i+d ≤ L)      : y ↔ (x_i ∧ x_{i+d})      [3 cláusulas]
  Golomb                 : para cada d, como mucho un y_{i,d}  [por pares: ¬y_{i,d} ∨ ¬y_{j,d}]
  Cobertura              : para cada d ≤ N, ∨_i y_{i,d}
Uso:
  sat_check.py L N [--dimacs f.cnf] [--proof f.drat] [--sym]
Con --proof se guarda la prueba DRAT binaria de CaDiCaL (para drat-trim).
"""
import os
import sys
import time
import shutil


def build(L, N):
    var = {}
    nv = 0

    def new():
        nonlocal nv
        nv += 1
        return nv
    X = [new() for _ in range(L + 1)]
    clauses = [[X[0]], [X[L]]]
    Y = {}
    for d in range(1, L + 1):
        for i in range(0, L - d + 1):
            y = new()
            Y[(i, d)] = y
            clauses.append([-y, X[i]])
            clauses.append([-y, X[i + d]])
            clauses.append([y, -X[i], -X[i + d]])
    for d in range(1, L + 1):
        ys = [Y[(i, d)] for i in range(0, L - d + 1)]
        for a in range(len(ys)):
            for b in range(a + 1, len(ys)):
                clauses.append([-ys[a], -ys[b]])
    for d in range(1, N + 1):
        clauses.append([Y[(i, d)] for i in range(0, L - d + 1)])
    return nv, X, clauses


def main():
    L, N = int(sys.argv[1]), int(sys.argv[2])
    dimacs = proof = None
    if "--dimacs" in sys.argv:
        dimacs = sys.argv[sys.argv.index("--dimacs") + 1]
    if "--proof" in sys.argv:
        proof = sys.argv[sys.argv.index("--proof") + 1]
    nv, X, clauses = build(L, N)
    if "--sym" in sys.argv:
        # ruptura de la simetría B -> L - B: el par (p, p+1) de la diferencia 1 tiene
        # p <= floor((L-1)/2).  Cláusulas unitarias ¬y_{p,1} para p > pmax.  y_{p,1} es la
        # variable (L+1) + p + 1 (las y de d = 1 se crean las primeras, tras las x).
        pmax = (L - 1) // 2
        for p_ in range(pmax + 1, L):
            clauses.append([-((L + 1) + p_ + 1)])
    if dimacs:
        with open(dimacs, "w") as f:
            f.write("p cnf %d %d\n" % (nv, len(clauses)))
            for c in clauses:
                f.write(" ".join(map(str, c)) + " 0\n")
    from pysat.solvers import Cadical195
    from pysat.solvers import pysolvers  # noqa
    t0 = time.time()
    s = Cadical195(bootstrap_with=clauses, with_proof=bool(proof))
    r = s.solve()
    t = time.time() - t0
    st = s.accum_stats() if hasattr(s, "accum_stats") else {}
    if r:
        m = set(l for l in s.get_model() if l > 0)
        B = [i for i in range(L + 1) if X[i] in m]
        print("SAT L=%d N=%d vars=%d clauses=%d time=%.2f witness=%s stats=%s"
              % (L, N, nv, len(clauses), t, ",".join(map(str, B)), st), flush=True)
    else:
        print("UNSAT L=%d N=%d vars=%d clauses=%d time=%.2f stats=%s"
              % (L, N, nv, len(clauses), t, st), flush=True)
        if proof:
            pysolvers.flushpr(s.prfp)
            s.prfile.seek(0)
            with open(proof, "wb") as f:
                shutil.copyfileobj(s.prfile, f)
            print("prueba DRAT binaria guardada en %s (%d bytes)" % (proof, os.path.getsize(proof)))
    s.delete()


if __name__ == "__main__":
    main()
