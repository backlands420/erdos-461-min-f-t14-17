# Erdős #461: exact minimum of f(n, t) for t = 14, 15, 16, 17

**Status of #461:** open. Let s_t(m) be the t-smooth part of m (product of the prime powers p^k ‖ m with p < t) and
f(n, t) the number of distinct values of s_t(m) for m ∈ [n+1, n+t]. Erdős and Graham asked whether f(n, t) ≫ t
uniformly. This repository is a finite, exact computation; it does not settle the problem.

## Result

**Theorem (computer-assisted).** min_{n≥0} f(n, t) is

| t | period Q_t | min_n f(n,t) | least minimizing n | minimizers per period |
|---|---|---|---|---|
| 14 | 10,821,610,800 | **8** | 360,352 | 36,036 |
| 15 | 10,821,610,800 | **8** | 360,352 | 12,870 |
| 16 | 10,821,610,800 | **9** | 360,351 | 25,740 |
| 17 | 21,643,221,600 | **9** | 2,162,151 | 12,870 |

So the pattern min_n f(n,t) = ⌊t/2⌋ + 1, found by the Erdős Problem a Day working report
[#461](https://erdosproblemaday.com/report/461) for 3 ≤ t ≤ 13 (which stopped at t = 13 because Q_14 is 169 times Q_13),
continues for t = 14, 15, 16, 17. The next case, t = 18, has Q_18 = 17²·Q_17 ≈ 6.3·10^12.

## Why a finite search is exact

(Report #461, §2.) If s_t(n+i) = s_t(n+j) = d with i < j then d | j − i < t, so only labels d < t can repeat, and
f(n,t) = t − Σ_{d<t} (A_d(n) − 1)_+ with A_d(n) = #{i ≤ t : s_t(n+i) = d}. For d < t, s_t(m) = d iff d | m and
gcd(m/d, P_t) = 1, a condition of period dP_t; hence f(·, t) has period Q_t = P_t·lcm(1, …, t−1) =
∏_{p<t} p^{⌈log_p t⌉}, and min over all n equals min over 0 ≤ n < Q_t. (The blind reviewer proved the same periodicity
independently with capped valuations.)

## Method and checks

* `src/f461.c` (compile with `-DT=t`): labels min(s_t(m), t) for m up to Q_t + t, sliding window with counts of the
  labels < t, over every n in [0, Q_t), split over threads. It reproduces the report's whole table for 3 ≤ t ≤ 13
  (minimum, least minimizer and Q_t; `results/f461_3_13.txt`). t = 14–16: about 5 min each on 2 cores; t = 17: 2×.
* `checks/brute461.c`: direct definition (uncapped smooth parts, distinct values by sorting). Confirms the period
  reduction for 3 ≤ t ≤ 11 over 3 periods, and the minima and least minimizers for t = 14–16 (n < 4·10^5) and t = 17
  (n < 2.2·10^6).
* Independent full scans written blind by a second Claude instance (`checks/reviewer/b_scan.c`, one pass for
  t = 14, 15, 16; `b_scan17.c` is the same program with the cap of 2 raised to 2^5 for t = 17): same minima, same
  least n, same number of minimizers; its brute force also checks f(n) = f(n mod P) on 300,000 random n up to 1000·P.

## Reproduce

```
for t in 14 15 16 17; do gcc -O3 -march=native -fopenmp -DT=$t -o f461_$t src/f461.c; OMP_NUM_THREADS=4 ./f461_$t; done
gcc -O2 -fopenmp -o brute461 checks/brute461.c; ./brute461 17 2200000
```

## Relation to earlier work

* Erdős Problem a Day working report #461 (July 2026): exact minima for t ≤ 13, f(n,500) = 218 by CRT.
* Reader submissions de8cad (DotCSV) and 73w2h8 (Javi Lopez), github.com/Javilop/erdos-461-smooth-components,
  github.com/egeoztass/erdos-461-lean, lefttosolve2/open-math-agents: theoretical lower bounds in special cases; none
  computes min_n f(n,t) for t ≥ 14 as far as we found (searches of 24 Dec 2026: Erdős Problem a Day, MathMining,
  GitHub). Not a complete literature search.

## Honest limits

Four more exact values; nothing uniform in t is claimed.

## Second session (independent recheck, 24 Dec 2026)

A separate Claude session wrote a plain Python check from the definition (uncapped smooth parts, distinct values by a set)
and evaluated f(n, t) for every n from 0 to the least minimizer: f = 8, 8, 9, 9 there for t = 14, 15, 16, 17, and every
smaller n gives at least one more (9, 9, 10, 10). This confirms the least minimizers; that the minimum over a whole period
is not lower rests on the two full scans above, which it did not rerun.

License: MIT.
