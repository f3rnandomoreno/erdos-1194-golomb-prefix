#!/usr/bin/env python3
"""Fuerza bruta independiente (sin podas de cobertura ni simetría).

Para cada longitud L enumera TODAS las reglas de Golomb B ⊂ [0, L] con 0, L ∈ B
(recorrido de subconjuntos de [1, L-1] con la única restricción de Golomb) y calcula
M(L) = máx { n : {1..n} ⊆ B − B }.  Entonces L_N = min { L : M(L) ≥ N }.
Uso: brute.py Lmax
"""
import sys


def maxcover(L):
    best = 0
    best_B = None
    marks = [0, L]
    diffs = {L}

    def cover():
        n = 0
        while n + 1 in diffs:
            n += 1
        return n

    def rec(lo):
        nonlocal best, best_B
        c = cover()
        if c > best:
            best, best_B = c, sorted(marks)
        for y in range(lo, L):
            nd = [abs(y - m) for m in marks]
            if len(set(nd)) != len(nd) or any(d in diffs for d in nd):
                continue
            marks.append(y)
            diffs.update(nd)
            rec(y + 1)
            marks.pop()
            diffs.difference_update(nd)

    if L == 0:
        return 0, [0]
    rec(1)
    return best, best_B


def main():
    Lmax = int(sys.argv[1])
    LN = {}
    for L in range(1, Lmax + 1):
        c, B = maxcover(L)
        print("L=%d M(L)=%d ejemplo=%s" % (L, c, B), flush=True)
        for n in range(1, c + 1):
            if n not in LN:
                LN[n] = L
    top = max(LN) if LN else 0
    # sólo son definitivos los L_N con M(Lmax) < N... no: L_N es definitivo si N ≤ máx M(L) visto
    print("L_N (N=1..%d):" % top, ",".join(str(LN[n]) for n in range(1, top + 1)))


if __name__ == "__main__":
    main()
