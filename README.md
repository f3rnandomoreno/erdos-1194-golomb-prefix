# Erdős Problem 1194: shortest Golomb rulers measuring 1, …, N, for N ≤ 60

A perfect difference set is a set A of positive integers in which every nonzero integer is a − b for exactly one pair a, b ∈ A; a_n is the larger element of the pair for n. Erdős Problem 1194 asks how fast a_n must grow. The Erdős Problem a Day working report on #1194 shows that the least possible value of max_{d≤N} a_d (over such sets with least element 1) is L_N + 1, where

L_N = least length max B − min B of a Golomb ruler B whose differences include 1, 2, …, N.

The report computes L_N for N ≤ 21. The repository memoatwit/erdos_1194 computes the same quantity (as M*(N) = L_N + 1) for N = 20, 25, …, 45, which determines L_25, L_30..L_35 and L_40..L_45. This repository extends the exact table to every N ≤ 60; the values for N = 22–24, 26–29, 36–39 and 46–60 are new. The note is [`paper.pdf`](paper.pdf), with its source in [`paper.tex`](paper.tex).

| N | L_N | a ruler of length L_N measuring 1..N |
|---|---|---|
| 22–27 | 45 | 0 3 9 16 20 21 35 43 45 |
| 28–35 | 55 | 0 1 6 10 23 26 34 41 53 55 |
| 36–37 | 73 | 0 16 17 28 36 42 46 49 51 73 |
| 38–47 | 85 | 0 9 10 17 30 42 45 56 61 79 83 85 |
| 48–55 | 127 | 0 5 28 38 41 49 50 68 75 92 107 121 123 127 |
| 56–60 | 133 | 0 35 36 44 54 59 66 87 91 93 104 107 133 |

[`witnesses.txt`](witnesses.txt) gives a ruler for every N ≤ 60. The table is exact and finite; it does not decide the growth of a_n.

## Check

```sh
python3 check_witnesses.py witnesses.txt      # every ruler is Golomb, has length L_N and measures 1..N (standard library)
c++ -O3 -std=c++17 -o pairs pairs.cpp
./sweep.sh 1 60 1 > out.txt                   # exact search, about 10–15 minutes; compare the RESULT lines with logs/ (the run in logs/ was stopped during N = 61)
```

`pairs.cpp` branches on the least unmeasured difference. The folder [`independent/`](independent/) holds a second exact solver, `gcover3.cpp`, written by another agent with a different branching rule (marks from left to right), a SAT encoding whose unsatisfiability proofs for every length up to 84 were checked with drat-trim, a brute force for lengths up to 56, and their logs. The two solvers agree on every N ≤ 60. See `independent/README.md`. The folder [`referee/`](referee/) holds the referee's own decider and brute force (all rulers of length ≤ 85), with their logs; its decider confirms the two key cases without any symmetry rule: no ruler of length ≤ 126 measures 1..48, and none of length ≤ 132 measures 1..56.

## How this was produced

All the code, computations and text were produced by AI agents (Claude Opus, Anthropic, in Claude Code). A separate referee agent re-derived the table with its own decider and brute force and found no error. The human author, Fernando Moreno Ruiz, chose to publish and submit the work and did not check it by hand.

License: CC BY 4.0 for the text, MIT for the code.
