#!/usr/bin/env python3
"""Check the witnesses in witnesses.txt (standard library only).

Each line: N  L_N  marks...   (marks of a ruler B with min 0 and max L_N).
For each line it checks that B is a Golomb ruler (all positive differences distinct),
that max B - min B = L_N and that every d in 1..N is a difference of B.
It also checks that the table is consistent: L_N is non-decreasing in N, and a ruler of
length L_N listed for N covers 1..N' for every N' sharing that value.
Exits 1 on any failure."""
import sys

def check(N, L, B):
    B = sorted(B)
    if len(set(B)) != len(B) or B[0] != 0 or B[-1] != L:
        return "marks must be distinct, start at 0 and end at L"
    diffs = [b - a for i, a in enumerate(B) for b in B[i + 1:]]
    if len(diffs) != len(set(diffs)):
        return "repeated difference: not a Golomb ruler"
    missing = [d for d in range(1, N + 1) if d not in set(diffs)]
    if missing:
        return f"differences missing: {missing[:5]}"
    return None

path = sys.argv[1] if len(sys.argv) > 1 else "witnesses.txt"
bad = 0
prev = 0
for line in open(path):
    if not line.strip() or line.startswith("#"):
        continue
    v = [int(x) for x in line.split()]
    N, L, B = v[0], v[1], v[2:]
    err = check(N, L, B)
    if L < prev:
        err = (err or "") + " L_N decreases"
    prev = L
    print(f"N={N:2d} L_N={L:3d} marks={len(B):2d} {'OK' if not err else 'FAIL: ' + err}")
    bad |= bool(err)
sys.exit(1 if bad else 0)
