# Domino and Tromino Tiling (LeetCode 790)

A C++ Dynamic Programming implementation and study guide for the Domino and Tromino Tiling problem.

## Problem

Count the number of ways to completely tile a `2 x n` board using:
- Dominoes covering 2 adjacent cells.
- L-shaped trominoes covering 3 cells.

Return the answer modulo `1,000,000,007`.

## Repository structure

```text
Domino_Tromino_Tiling/
├── DominoTromino.cpp
├── notes.md
└── README.md
```

## Approach

Use bottom-up Dynamic Programming.

Define:

`dp[i] = number of ways to tile a 2 x i board`

Base cases:

```text
dp[0] = 1
dp[1] = 1
dp[2] = 2
```

Transition:

```text
dp[i] = (2 * dp[i - 1] + dp[i - 3]) % MOD
```

for `i >= 3`.

## Complexity

| Metric | Complexity |
|---|---|
| Time | `O(n)` |
| Space | `O(n)` |

The solution can be optimized to `O(1)` auxiliary space by keeping only the previous three required DP values.

## How to use

1. Open `DominoTromino.cpp`.
2. Copy the `Solution` class into LeetCode problem 790.
3. Submit using the C++ language.
4. For local testing, uncomment the optional `main()` function at the bottom and compile:

```bash
g++ -std=c++17 DominoTromino.cpp -o domino
./domino
```

## Sample values

| n | Number of tilings |
|---:|---:|
| 1 | 1 |
| 2 | 2 |
| 3 | 5 |
| 4 | 11 |
| 5 | 24 |

## Learning outcomes

- Understand bottom-up Dynamic Programming.
- Derive and apply recurrence relations.
- Work with combinatorial counting problems.
- Use modular arithmetic safely.
- Optimize DP space using rolling variables.

## Study material

See [`notes.md`](notes.md) for:
- Problem intuition and recurrence derivation.
- Pseudocode and dry run.
- Complexity analysis and common mistakes.
- Viva/oral interview questions with answers.
- Related LeetCode practice problems.

## Platform

[LeetCode 790 — Domino and Tromino Tiling](https://leetcode.com/problems/domino-and-tromino-tiling/)
