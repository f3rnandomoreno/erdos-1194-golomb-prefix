#!/bin/bash
# Cadena completa de refutaciones por SAT + DRAT (drat-trim) para ℓ = 35..84:
#   ℓ ∈ [35,44]: N=22 ; [45,54]: N=28 ; [55,72]: N=36 ; [73,84]: N=38
# Punto de guardado: se salta cada ℓ ya registrado en sat_chain.log.
# Run from this folder. PY: a Python with python-sat installed; drat-trim compiled in ./bin.
cd "$(dirname "$0")"
mkdir -p tmp cnf bin
export TMPDIR=$PWD/tmp
PY=${PY:-python3}
for l in $(seq 35 84); do
  if   [ $l -le 44 ]; then n=22; elif [ $l -le 54 ]; then n=28; elif [ $l -le 72 ]; then n=36; else n=38; fi
  if grep -q "^DRAT L=$l N=$n " sat_chain.log 2>/dev/null; then continue; fi
  out=$(timeout 300 $PY -I sat_check.py $l $n --dimacs cnf/c$l.cnf --proof cnf/c$l.drat 2>&1 | head -1)
  echo "$out" >> sat_chain.log
  if [ -f cnf/c$l.drat ]; then
    sz=$(stat -f %z cnf/c$l.drat)
    ./bin/drat-trim cnf/c$l.cnf cnf/c$l.drat -t 900 > cnf/c$l.dt.log 2>&1
    v=$(grep -o "s VERIFIED\|s NOT VERIFIED" cnf/c$l.dt.log | head -1)
    t=$(grep -o "verification time: [0-9.]* seconds" cnf/c$l.dt.log)
    echo "DRAT L=$l N=$n proof_bytes=$sz result=[$v] $t" >> sat_chain.log
    rm -f cnf/c$l.drat cnf/c$l.cnf
  fi
done
echo FIN >> sat_chain.log
