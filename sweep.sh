#!/bin/sh
# For N = N0..N1: find the least l >= previous value with a ruler of exact length l covering 1..N.
N0=$1; N1=$2; l=$3
N=$N0
while [ $N -le $N1 ]; do
  while :; do
    s=$(date +%s)
    out=$(./pairs $l $N)
    e=$(( $(date +%s) - s ))
    echo "$out t=${e}s"
    case "$out" in SAT*) break;; esac
    l=$((l+1))
  done
  echo "RESULT N=$N L_N=$l"
  N=$((N+1))
done
