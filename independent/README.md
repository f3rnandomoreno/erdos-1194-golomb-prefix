# Independent solver and checks

Written by a second AI agent that did not see `../pairs.cpp`. Comments and log messages are in Spanish; this note summarises them.

## Programs

- `gcover3.cpp` (and its first version `gcover.cpp`, 128-bit only): decides P(ℓ, N), "some Golomb ruler with marks 0 and ℓ measures 1..N". It places marks from left to right with ℓ fixed. Pruning: (P1) only positions compatible with the Golomb property; (P2) every unmeasured d ≤ N must be realisable by a prefix–new, new–ℓ or new–new pair; (P3, P3′) counting of the new differences; (S) reflection: the pair measuring 1 starts at most at ⌊(ℓ−1)/2⌋. Usage: `gcover3 L N`, `gcover3 scan N0 L0 Lmax [checkpoint]`, `gcover3 maxcov L0 L1`. Environment variables `NOSYM`, `NOCOUNT`, `NOCOVER`, `NOCOUNT2` switch the rules off.
- `verify_witness.py`: checks a ruler (standard library).
- `sat_check.py L N [--dimacs f.cnf] [--proof f.drat]`: SAT encoding taken from the definition (no symmetry breaking), solved with CaDiCaL through python-sat; it can write a DRAT proof.
- `run_sat_chain.sh`: runs `sat_check.py` and drat-trim for every ℓ = 35..84 (N = 22, 28, 36, 38 as the chain requires).
- `brute.py`: brute force without pruning; it computes, for each ℓ ≤ 56, the largest N measured by a ruler of length ℓ.
- `planted_test.py`: plants 270 random Golomb rulers with ℓ ≤ 126 and checks that `gcover3` finds a valid ruler for their coverage.

## Logs (`logs/`)

| Log | Content |
|---|---|
| `scan_1_1_35.log`, `scan_22_35_56.log`, `scan_36_55_95.log`, `scan_48_96_126.log`, `scan_48_127_160.log` | the sweep for N = 1..61 (L_61 ≥ 140 at the last checkpoint) |
| `sat_chain.log`, `drat/` | 50 UNSAT answers for ℓ = 35..84 and 50 drat-trim results, all `s VERIFIED` |
| `sat_key.log` | the four key UNSAT instances (44,22), (54,28), (72,36), (84,38) with their drat-trim checks |
| `sat_126_48_sym.log` | the SAT check of (126,48), with symmetry breaking, did not finish in 480 s |
| `brute_1_56.log`, `maxcov_1_56.log` | brute force and solver agree for every ℓ ≤ 56 |
| `v_base.log`, `v_nosym.log`, `v_nocount.log`, `v_256.log` | variants of the solver agree for ℓ ≤ 85 |
