#!/usr/bin/env python3
"""Verificador de testigos (biblioteca estándar).

Uso:
  verify_witness.py N L "0,1,4,6"      -> comprueba un testigo
  verify_witness.py --log fichero.log   -> comprueba todas las líneas SAT de un registro
                                           de gcover (formato '... witness=[...]')
Comprueba: (1) B es un conjunto de enteros ≥ 0 sin repeticiones,
           (2) todas las diferencias positivas b - a (a < b en B) son distintas (Golomb/Sidon),
           (3) {1, ..., N} ⊆ B − B,
           (4) max B − min B == L.
"""
import re
import sys
from itertools import combinations


def check(B, N, L):
    errs = []
    if any((not isinstance(b, int)) or b < 0 for b in B):
        errs.append("elementos no enteros o negativos")
    if len(set(B)) != len(B):
        errs.append("elementos repetidos")
    S = sorted(set(B))
    diffs = [b - a for a, b in combinations(S, 2)]
    if len(diffs) != len(set(diffs)):
        rep = sorted({d for d in diffs if diffs.count(d) > 1})
        errs.append("no es de Golomb: diferencias repetidas %s" % rep)
    ds = set(diffs)
    miss = [d for d in range(1, N + 1) if d not in ds]
    if miss:
        errs.append("faltan diferencias %s" % miss)
    length = S[-1] - S[0] if S else 0
    if length != L:
        errs.append("longitud %d != %d" % (length, L))
    cover = 0
    while cover + 1 in ds:
        cover += 1
    return errs, length, cover


def main():
    if len(sys.argv) >= 3 and sys.argv[1] == "--log":
        ok_all = True
        n = 0
        for path in sys.argv[2:]:
            for line in open(path):
                m = re.search(r"SAT\s+L=(\d+) N=(\d+).*witness=\[([0-9,]+)\]", line)
                if not m or line.startswith("UNSAT"):
                    continue
                L, N = int(m.group(1)), int(m.group(2))
                B = [int(x) for x in m.group(3).split(",")]
                # el registro declara cover=c: se verifica el testigo para N y para c
                mc = re.search(r"cover=(\d+)", line)
                Nmax = int(mc.group(1)) if mc else N
                errs, length, cover = check(B, Nmax, L)
                n += 1
                status = "OK " if not errs and cover == Nmax else "ERR"
                if status != "OK ":
                    ok_all = False
                print("%s L=%d N=%d..%d marcas=%d B=%s %s" % (status, L, N, Nmax, len(B), B,
                                                             "; ".join(errs)))
        print("testigos comprobados: %d, todos correctos: %s" % (n, ok_all))
        sys.exit(0 if ok_all else 1)
    if len(sys.argv) != 4:
        print(__doc__)
        sys.exit(2)
    N, L = int(sys.argv[1]), int(sys.argv[2])
    B = [int(x) for x in sys.argv[3].replace("[", "").replace("]", "").split(",")]
    errs, length, cover = check(B, N, L)
    if errs:
        print("RECHAZADO:", "; ".join(errs))
        sys.exit(1)
    print("OK: Golomb, cubre 1..%d (cobertura máxima %d), longitud %d, %d marcas"
          % (N, cover, length, len(B)))


if __name__ == "__main__":
    main()
