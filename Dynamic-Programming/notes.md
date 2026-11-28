# Domino and Tromino Tiling — Notes

## 1. Problem identification

- **Platform:** LeetCode
- **Problem:** 790. Domino and Tromino Tiling
- **Topic:** Dynamic Programming
- **Difficulty:** Medium
- **Language:** C++

Given a board of size `2 x n`, count the number of ways to completely cover it using:
- A **domino**, which covers 2 adjacent cells (vertical or horizontal).
- An **L-shaped tromino**, which covers 3 cells.

Every cell must be covered exactly once. Return the count modulo `1,000,000,007`.

## 2. Important terminology

| Term | Meaning |
|---|---|
| Tiling | Covering a board completely with allowed pieces, without overlap |
| Domino | A tile covering two adjacent cells |
| Tromino | A tile covering three connected cells |
| DP state | A smaller subproblem whose answer helps solve a larger one |
| Transition | A relation used to calculate one DP state from earlier states |
| Modulo | Keeps large values within a manageable range |

## 3. Intuition

Let:

`dp[i] = number of ways to completely tile a 2 x i board`

We build the answer for a wider board using answers for smaller widths.

The first few values are:

| Width `i` | `dp[i]` | Reason |
|---:|---:|---|
| 0 | 1 | One way to tile an empty board: do nothing |
| 1 | 1 | One vertical domino |
| 2 | 2 | Two vertical dominoes, or two horizontal dominoes |

For widths of at least 3, the recurrence is:

`dp[i] = 2 * dp[i - 1] + dp[i - 3]`

Take the result modulo `1,000,000,007`.

### Why does the recurrence work?

The rightmost part of a valid tiling can be grouped into configurations that extend:
1. A fully covered `2 x (i-1)` board, with the final column completed in the corresponding vertical-domino / paired partial-tromino patterns.
2. A `2 x (i-3)` board followed by the remaining three-column tromino pattern.

A more formal derivation tracks both fully covered and partially covered right boundaries. The partial-boundary states occur in symmetric top-gap and bottom-gap pairs; eliminating those auxiliary states gives:

`dp[i] = 2 * dp[i - 1] + dp[i - 3]`

This is the standard recurrence for LeetCode 790. Avoid trying to count only individual tile placements independently, because that can double-count arrangements.

## 4. Recurrence relation

**Base cases:**

- `dp[0] = 1`
- `dp[1] = 1`
- `dp[2] = 2`

**Transition:**

- For `i >= 3`:
- `dp[i] = (2 * dp[i - 1] + dp[i - 3]) % MOD`

Where `MOD = 1,000,000,007`.

## 5. Pseudocode

```text
FUNCTION numTilings(n):
    MOD = 1,000,000,007

    IF n == 0:
        RETURN 1
    IF n == 1:
        RETURN 1
    IF n == 2:
        RETURN 2

    CREATE array dp of size n + 1

    dp[0] = 1
    dp[1] = 1
    dp[2] = 2

    FOR i FROM 3 TO n:
        dp[i] = (2 * dp[i - 1] + dp[i - 3]) MOD MOD

    RETURN dp[n]
END FUNCTION
```

## 6. Dry run

For `n = 5`:

| `i` | Calculation | `dp[i]` |
|---:|---|---:|
| 0 | Base case | 1 |
| 1 | Base case | 1 |
| 2 | Base case | 2 |
| 3 | `2 × dp[2] + dp[0]` = `4 + 1` | 5 |
| 4 | `2 × dp[3] + dp[1]` = `10 + 1` | 11 |
| 5 | `2 × dp[4] + dp[2]` = `22 + 2` | 24 |

**Output:** `24`

## 7. C++ implementation

See `DominoTromino.cpp` in this folder. It contains the LeetCode-compatible `Solution` class using bottom-up tabulation.

## 8. Complexity analysis

For the array-based implementation:

- **Time Complexity:** `O(n)` — each DP state is computed once.
- **Space Complexity:** `O(n)` — the DP array stores `n + 1` values.

The recurrence only needs the previous three relevant values, so it can also be optimized to **O(1) auxiliary space**.

## 9. Common mistakes

1. Using an incorrect base case. Remember `dp[0] = 1`, `dp[1] = 1`, `dp[2] = 2`.
2. Forgetting modulo during calculations.
3. Using `int` for intermediate multiplication. Use `long long`.
4. Returning `dp[n - 1]` instead of `dp[n]`.
5. Counting tile placements without considering whether they overlap or leave uncovered cells.
6. Assuming the recurrence is simply `dp[i] = dp[i-1] + dp[i-2]`; that is not sufficient when L-shaped trominoes are allowed.

## 10. Space-optimized idea

Only `dp[i-1]`, `dp[i-2]`, and `dp[i-3]` are needed at each iteration. Keep a rolling set of previous values and update them after calculating the current state.

This reduces auxiliary space from `O(n)` to `O(1)` while keeping time complexity `O(n)`.

## 11. Applications and relevance

The problem is useful for learning:
- Counting combinatorial arrangements.
- Recurrence relations.
- State-based dynamic programming.
- Modular arithmetic.
- Space optimization using rolling variables.

The same reasoning style appears in board tiling, staircase counting, sequence counting, and combinatorial DP problems.

## 12. Viva / oral interview questions and answers

### Basic

**Q1. What is Domino and Tromino Tiling?**  
It is a counting problem in which a `2 x n` board must be completely covered using dominoes and L-shaped trominoes.

**Q2. Which algorithmic technique is used?**  
Dynamic Programming.

**Q3. What does `dp[i]` represent?**  
The number of valid tilings of a `2 x i` board.

**Q4. What is the recurrence relation?**  
`dp[i] = 2 * dp[i-1] + dp[i-3]`, for `i >= 3`.

**Q5. What are the base cases?**  
`dp[0] = 1`, `dp[1] = 1`, and `dp[2] = 2`.

**Q6. Why is `dp[0] = 1` and not 0?**  
There is exactly one way to tile an empty board: place no tiles. This also makes recurrence-based counting consistent.

**Q7. What is the time complexity?**  
`O(n)`.

**Q8. What is the space complexity of the array solution?**  
`O(n)`.

**Q9. Why do we use modulo `1,000,000,007`?**  
The number of arrangements grows quickly. Modulo keeps values bounded and is a commonly used prime modulus in programming problems.

**Q10. Why use `long long`?**  
To avoid overflow in intermediate multiplication and addition before taking modulo.

### Intermediate

**Q11. What is tabulation?**  
A bottom-up DP method that calculates smaller states first and stores their results.

**Q12. What is memoization?**  
A top-down method that uses recursion and caches already computed states.

**Q13. Can this problem be solved using recursion alone?**  
Yes, but naive recursion repeats subproblems and is inefficient. Memoization or tabulation avoids repeated work.

**Q14. Can the space complexity be reduced to O(1)?**  
Yes. Only the previous three required DP values need to be retained.

**Q15. Why is Fibonacci DP not directly applicable?**  
The L-shaped tromino introduces additional boundary configurations, resulting in a different recurrence.

**Q16. What is a state transition?**  
A formula that derives the current DP state from previously computed states.

**Q17. What is overlapping subproblem behavior?**  
The same smaller board widths are needed by multiple recursive branches.

**Q18. What is optimal substructure in this counting problem?**  
The count for a larger board can be derived from counts of smaller board configurations using the recurrence.

### Advanced / interview-level

**Q19. How can the recurrence be derived more rigorously?**  
Track fully covered prefixes and two symmetric partially covered boundary states. Write transitions for these states, then eliminate the partial states to obtain `dp[n] = 2dp[n-1] + dp[n-3]`.

**Q20. Why can direct placement counting cause duplicate counts?**  
Different placement orders may describe the same final tiling. Count canonical boundary configurations or use well-defined DP states.

**Q21. What changes if the board height is not 2?**  
The state must represent the occupancy pattern of a column boundary. For fixed height, bitmask DP is a common technique.

**Q22. What is bitmask DP?**  
A DP technique that represents occupied/unoccupied positions using bits in an integer mask.

**Q23. Why is modulo applied at every iteration?**  
It prevents stored values from growing unnecessarily and keeps intermediate values manageable.

**Q24. Can matrix exponentiation improve the time complexity for very large n?**  
Yes. A fixed-order linear recurrence can be represented with a transition matrix and evaluated in `O(log n)` matrix multiplications (for a fixed matrix size).

**Q25. What is the difference between counting and optimization DP?**  
Counting DP calculates the number of valid solutions; optimization DP finds a minimum or maximum value.

**Q26. What would you test before submitting?**  
Boundary values such as `n = 1`, `n = 2`, `n = 3`, and a larger input; also verify modulo handling.

## 13. Related LeetCode practice questions

### Beginner to intermediate

| LeetCode | Problem | Main concept |
|---:|---|---|
| 70 | Climbing Stairs | 1D DP |
| 746 | Min Cost Climbing Stairs | 1D DP |
| 509 | Fibonacci Number | Recurrence |
| 1137 | N-th Tribonacci Number | Multiple previous states |
| 790 | Domino and Tromino Tiling | Tiling DP |

### Intermediate to advanced

| LeetCode | Problem | Main concept |
|---:|---|---|
| 91 | Decode Ways | Counting DP |
| 96 | Unique Binary Search Trees | Catalan-style DP |
| 377 | Combination Sum IV | Counting combinations |
| 935 | Knight Dialer | State transition DP |
| 1220 | Count Vowels Permutation | Multi-state DP |
| 1411 | Number of Ways to Paint N × 3 Grid | State-based DP |
| 1349 | Maximum Students Taking Exam | Bitmask DP |
| 1000 | Minimum Cost to Merge Stones | Interval DP |

## 14. Interview tips

- Clearly define the DP state before writing code.
- Explain the base cases and why the empty board has one arrangement.
- Derive the recurrence rather than memorizing it.
- Mention modulo and integer overflow.
- State both the original and optimized space complexities.
- Be ready to explain how partial boundary states lead to the recurrence.
