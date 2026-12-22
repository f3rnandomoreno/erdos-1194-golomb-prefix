# Referee's programs

Written by a separate AI agent acting as referee, before it opened `../pairs.cpp` or `../independent/`. Comments are in Spanish.

- `dec.c`: its own decider. `dec Q W N` asks whether some Golomb ruler inside [0, W] containing 0 measures 1..N (right end free, no symmetry rule); `dec P l N [sym]` fixes the length l. It branches on the unmeasured difference with the fewest compatible pairs.
- `brute.c`: enumerates every Golomb ruler of length ≤ 85 with no pruning beyond the Golomb property (606 686 779 rulers; the counts per length are in `brute85.log`).
- `unit.c`, `chkw.py`, `planted.py`, `planted2.py`: unit tests, a witness checker and planted-ruler tests.

| Log | Content |
|---|---|
| `runA.log` | Q(126,48) UNSAT without symmetry; Q(127,55) and Q(127,48) SAT with rulers |
| `runB.log` | Q(132,56) UNSAT without symmetry; Q(133,60) and Q(133,56) SAT with rulers |
| `runD.log` | the referee's rerun of the two solvers of this repository on (126,48) |
| `runC.log` | P(126,48) and P(132,56) UNSAT without symmetry |
| `perN_22_47.log` | for every N = 22..47, Q(L_N − 1, N) UNSAT and Q(L_N, N) SAT |
| `brute85.log`, `brute60.log` | brute force: the longest prefix 1..N measured by a ruler of each length |
