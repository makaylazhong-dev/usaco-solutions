# USACO Solutions

My solutions to the **USACO 2025 US Open Contest, Gold division** (March 2025).
I scored 1000/1000 on this contest and was promoted to the Platinum division.

| Problem | File | Approach |
|---|---|---|
| Moo Decomposition | [`moo-decomposition.cpp`](moo-decomposition.cpp) | Scan the string right to left, counting unused O's. At each M, multiply by C(available O's, K) and use K of them. The string repeats L times independently, so the answer is that product raised to the power L (fast exponentiation, mod 10^9+7). |
| Election Queries | [`election-queries.cpp`](election-queries.cpp) | After each vote update, find the largest gap between two candidates whose vote counts together reach the current maximum. Candidates with fewer than 333 votes are grouped by vote count in sets with prefix max/min; the few candidates with 333 or more are kept in a sorted list and checked with two pointers. |
| OohMoo Milk | [`oohmoo-milk.cpp`](oohmoo-milk.cpp) | Only the A largest buckets matter. Binary-search the highest level the net D×(A−B) additions can raise those buckets to (each bucket gains at most D), distribute the remainder, then output the sum of squares mod 10^9+7. |

Official results (certified, listed as Makayla Zhong, 1000): https://usaco.org/current/data/open25_gold_results.html

Contest page: https://usaco.org/index.php?page=open25results
