#!/usr/bin/env python3
"""Control 'plantado': genera reglas de Golomb aleatorias B (0 ∈ B, max B = L ≤ 126),
calcula su cobertura c = máx{n : 1..n ⊆ B−B} y exige que gcover3 diga SAT para (L, c)
(existe al menos B) y devuelva un testigo válido. Además, para (L, c+1) compara la
respuesta con la de una fuerza bruta en Python cuando L ≤ 40.
Uso: planted_test.py NUM SEMILLA
"""
import random
import subprocess
import sys
from itertools import combinations

import os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from verify_witness import check  # noqa: E402
from brute import maxcover  # noqa: E402

EXE = os.path.join(os.path.dirname(os.path.abspath(__file__)), "gcover3")


def rand_golomb(rng):
    L = rng.randint(2, 126)
    B = [0, L]
    diffs = {L}
    cand = list(range(1, L))
    rng.shuffle(cand)
    target = rng.randint(1, 14)
    for y in cand:
        if len(B) >= target:
            break
        nd = [abs(y - b) for b in B]
        if len(set(nd)) == len(nd) and not any(d in diffs for d in nd):
            B.append(y)
            diffs.update(nd)
    B.sort()
    c = 0
    while c + 1 in diffs:
        c += 1
    return L, B, c


def run(L, N):
    out = subprocess.run([EXE, str(L), str(N)], capture_output=True, text=True).stdout
    if out.startswith("SAT"):
        w = out.split("witness=[")[1].split("]")[0]
        return True, [int(x) for x in w.split(",")]
    return False, None


def main():
    num, seed = int(sys.argv[1]), int(sys.argv[2])
    rng = random.Random(seed)
    bad = 0
    tested = 0
    bf_cache = {}
    for _ in range(num):
        L, B, c = rand_golomb(rng)
        if c == 0:
            continue
        tested += 1
        ok, W = run(L, c)
        if not ok:
            print("FALLO: gcover3 dice UNSAT para (L=%d,N=%d) pero existe %s" % (L, c, B))
            bad += 1
            continue
        errs, length, cov = check(W, c, L)
        if errs:
            print("FALLO: testigo inválido", L, c, W, errs)
            bad += 1
        if L <= 40:
            if L not in bf_cache:
                bf_cache[L] = maxcover(L)[0]
            ok2, _ = run(L, c + 1)
            if ok2 != (bf_cache[L] >= c + 1):
                print("FALLO: (L=%d,N=%d) gcover3=%s fuerza bruta M(L)=%d" % (L, c + 1, ok2, bf_cache[L]))
                bad += 1
    print("casos plantados probados: %d, fallos: %d" % (tested, bad))


if __name__ == "__main__":
    main()
