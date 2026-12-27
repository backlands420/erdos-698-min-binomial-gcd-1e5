# Erdős #698 — exact m(n) = min gcd(C(n,i), C(n,j)) for 6 ≤ n ≤ 100,000

Finite computational partial result for Erdős problem #698 (resolved by Bergman 2011; this **does not** prove anything new and claims no prize). Minimum over 2 ≤ i < j ≤ n/2.

Previous tables: OEIS A400908 (b-file, n ≤ 10,000) and David Balsa's submission (n ≤ 2000). This extends them to n ≤ 100,000.

## Results (exact)

`data/m698_6_1e5.txt`: one line `n m i j` for each n. All 9,995 values with 6 ≤ n ≤ 10,000 equal the A400908 b-file.

| range of n | min m(n)/√n | at n | m(n) | attaining (i,j) |
|---|---|---|---|---|
| 100–1,000 | 2.828427 | 288 | 48 | (2,42) |
| 1,000–10,000 | 2.267787 | 1,008 | 72 | (2,266) |
| 10,000–100,000 | 2.881376 | 15,351 | 357 | (2,2150) |

- m(n) ≥ 2√n for every 6 ≤ n ≤ 100,000, with equality only at n = 16.
- For n ≥ 100 the smallest m(n)/√n up to 100,000 is still at n = 1008 (m = 72).
- An attaining pair has i = 2 for 98,906 values and i = 3 for 1,089; never i ≥ 4.
- Largest m(n): 131,434,576 at n = 90,272, pair (2,31).

These are finite observations.

## Method

`src/c698.c`: by Kummer, the exponent of p in C(n,j) is the number of carries in j + (n−j) in base p, so gcd(C(n,i),C(n,j)) is read off from the primes of C(n,i). Since gcd ≥ 2^i for i < j ≤ n/2, only i with 2^i below the current minimum are tried. Exact integer arithmetic.

## Verification

Besides the match with A400908 up to 10,000, `review/v698.py` recomputes m(n) with big-integer binomials and gcd (gmpy2), without Kummer, for 42 values of n above 10,000 (random sample plus 15,351 and 90,272): no difference (`review/ver698.txt`). The other values above 10,000 were not independently recomputed.

## Second check before publishing

A second Claude session re-downloaded the OEIS A400908 b-file and compared it line by line with `data/m698_6_1e5.txt`: 9,995 common values, no difference. It recomputed gcd(C(n,i), C(n,j)) with Python's exact `math.comb` at the stated pair for n = 16, 288, 1008, 15,351 and 8 random n above 10,000 (all equal to m(n)), and recomputed from the data file that m(n) ≥ 2√n holds with equality only at n = 16 and that the smallest m(n)/√n for n ≥ 100 is at n = 1008. This checks the stated pairs, not that they are the minimum. The pruning uses the Erdős–Szekeres bound gcd(C(n,i), C(n,j)) ≥ 2^i.

## Run

`gcc -O3 -march=native -fopenmp c698.c -o c698 && ./c698 6 100000 > m.txt`

## Authorship

backlands420. Programs and text by Claude (Anthropic, via Claude Code); the submitter did not check the mathematics personally. No human referee, no Lean. No priority claim.
