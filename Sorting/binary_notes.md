# Binary Search — Complete Notes

## 1. Concept

Binary Search is an efficient searching algorithm that locates a target in a **sorted** collection. It repeatedly compares the target with the middle element and discards the half that cannot contain the target.

**Precondition:** The data must be sorted according to the comparison being used.

## 2. Dry run

Array: `[3, 7, 12, 18, 24, 31, 39, 45, 52]`, target = `31`.

| Step | left | right | mid | a[mid] | Action |
|---|---:|---:|---:|---:|---|
| 1 | 0 | 8 | 4 | 24 | Target is larger; go right |
| 2 | 5 | 8 | 6 | 39 | Target is smaller; go left |
| 3 | 5 | 5 | 5 | 31 | Found at index 5 |

## 3. Iterative algorithm

1. Set `left = 0`, `right = n - 1`.
2. While `left <= right`, calculate the middle index.
3. If the middle value equals target, return its index.
4. If the middle value is smaller, search the right half (`left = mid + 1`).
5. Otherwise search the left half (`right = mid - 1`).
6. If the interval becomes empty, return `-1`.

### Pseudocode

```text
BINARY_SEARCH(a, target):
    left = 0
    right = length(a) - 1
    while left <= right:
        mid = left + (right - left) / 2
        if a[mid] == target: return mid
        if a[mid] < target: left = mid + 1
        else: right = mid - 1
    return -1
```

## 4. Recursive algorithm

The recursive version performs the same comparison, then calls itself on only one half.

```text
BINARY_SEARCH_RECURSIVE(a, left, right, target):
    if left > right: return -1
    mid = left + (right - left) / 2
    if a[mid] == target: return mid
    if a[mid] < target:
        return BINARY_SEARCH_RECURSIVE(a, mid + 1, right, target)
    return BINARY_SEARCH_RECURSIVE(a, left, mid - 1, target)
```

The base case `left > right` means there are no candidate elements left.

## 5. C++ implementation

See [binary_search.cpp](binary_search.cpp). It contains both iterative and recursive implementations.

Compile:

```bash
g++ -std=c++17 binary_search.cpp -o binary_search
./binary_search
```

Windows PowerShell (MinGW):

```powershell
g++ -std=c++17 binary_search.cpp -o binary_search.exe
.\binary_search.exe
```

## 6. Complexity explained

Let `n` be the number of elements.

| Case | Time | Reason |
|---|---|---|
| Best | `O(1)` | Target is the first middle element checked. |
| Average | `O(log n)` | Search interval is repeatedly halved. |
| Worst | `O(log n)` | Continue halving until found or interval is empty. |

### Why logarithmic?

After each iteration, at most half the candidates remain:

`n → n/2 → n/4 → n/8 → ... → 1`

After `k` halvings:

\[
\frac{n}{2^k}=1
\]

Therefore:

\[
2^k=n \quad\Rightarrow\quad k=\log_2 n
\]

Thus the number of iterations is `O(log n)`. For 1,024 elements, only about 10 halvings reduce the interval to one candidate (the exact comparison count depends on target and interval boundaries).

| Version | Auxiliary space | Reason |
|---|---|---|
| Iterative | `O(1)` | Uses a fixed number of variables. |
| Recursive | `O(log n)` | Recursive call stack has logarithmic depth. |

Input array storage is not counted as auxiliary space.

## 7. Important implementation details

- `left <= right`: the interval is inclusive; the final single element must be checked.
- `mid = left + (right - left) / 2`: avoids possible overflow from `left + right`.
- `left = mid + 1` and `right = mid - 1`: exclude the already-checked middle and guarantee progress.
- Return `-1` if no match exists.
- The basic version may return any matching duplicate.

## 8. Common variations

1. First occurrence of a target.
2. Last occurrence of a target.
3. Lower bound: first position with value `>= target`.
4. Upper bound: first position with value `> target`.
5. Search insert position.
6. Search in a rotated sorted array.
7. Find a peak element.
8. Binary Search on answer: search a monotonic range of feasible answers.

## 9. Binary Search vs Linear Search

| Binary Search | Linear Search |
|---|---|
| Standard version needs sorted data | Works on sorted or unsorted data |
| `O(log n)` time | `O(n)` time |
| Discards half each step | Checks one by one |
| Best for large sorted random-access collections | Useful for small or unsorted collections |

## 10. Applications

- Searching sorted arrays and collections.
- Finding insertion positions and boundaries.
- Searching rotated sorted arrays.
- Finding integer square roots.
- Optimisation problems with monotonic feasibility.
- Finding minimum feasible or maximum feasible answers.

## 11. Common mistakes

- Searching an unsorted array with standard Binary Search.
- Using incorrect loop condition or boundary updates.
- Forgetting `+1` or `-1`, causing an infinite loop.
- Calculating midpoint with overflow-prone `(left + right) / 2`.
- Assuming basic Binary Search returns the first duplicate.
- Confusing lower bound with exact search.
- Returning the value when the problem asks for the index.
- Forgetting that recursive Binary Search uses call-stack space.

---

# 12. Viva and interview questions with answers

## Basic

**Q1. What is Binary Search?**  
A search algorithm that repeatedly halves a sorted search interval to find a target.

**Q2. What is its main requirement?**  
The data must be sorted according to the comparison order.

**Q3. What is its time complexity?**  
Best `O(1)`; average and worst `O(log n)`.

**Q4. Iterative Binary Search space complexity?**  
`O(1)` auxiliary space.

**Q5. Recursive Binary Search space complexity?**  
`O(log n)` due to the recursive call stack.

**Q6. Why is it faster than Linear Search on large sorted arrays?**  
It discards about half the remaining candidates in every iteration.

**Q7. What is the best case?**  
The first middle element checked equals the target.

**Q8. Does it work on an unsorted array?**  
Not in its standard form, because we cannot safely discard a half.

**Q9. What does `mid` represent?**  
The index of the middle element in the current search interval.

**Q10. What does returning `-1` mean?**  
The target is absent.

## Intermediate

**Q11. Iterative vs recursive Binary Search?**  
Iterative uses a loop and `O(1)` auxiliary space; recursive uses function calls and `O(log n)` stack space.

**Q12. Why use `left <= right`?**  
The inclusive interval may contain one last element when `left == right`.

**Q13. Why set `left = mid + 1`?**  
The middle value and all earlier values have been ruled out when the middle is smaller than the target.

**Q14. Why set `right = mid - 1`?**  
The middle value and all later values have been ruled out when the middle is larger.

**Q15. Why use `left + (right-left)/2`?**  
It avoids possible integer overflow from adding the two indices directly.

**Q16. What if the array has duplicates?**  
Basic Binary Search may return any occurrence. Modified versions find first or last occurrence.

**Q17. Define lower bound.**  
The first position whose value is greater than or equal to the target.

**Q18. Define upper bound.**  
The first position whose value is strictly greater than the target.

**Q19. Is Binary Search efficient on a linked list?**  
Usually not. Finding the middle node requires sequential traversal, losing the random-access advantage.

**Q20. What is Binary Search on answer?**  
A technique that searches a range of candidate answers using a monotonic feasibility check.

## Advanced

**Q21. Why is the complexity logarithmic?**  
After `k` halvings, the remaining interval is about `n/2^k`. Setting this to 1 gives `k = log₂ n`.

**Q22. What is a monotonic predicate?**  
A condition whose results change in one direction across an ordered domain, such as `false, false, true, true`.

**Q23. Lower bound vs exact search?**  
Exact search seeks an equal value. Lower bound finds the first position with value at least the target, even if no equal value exists.

**Q24. How do you find the first occurrence?**  
When equal, save the index and continue searching the left half.

**Q25. How do you find the last occurrence?**  
When equal, save the index and continue searching the right half.

**Q26. How do you search a rotated sorted array?**  
Identify which half is sorted, check whether the target falls in that half's range, and discard the other half.

**Q27. Binary Search in an array vs on answer?**  
Array search compares actual elements; answer-space search checks whether a candidate solution is feasible.

**Q28. Can Binary Search find a peak element?**  
Yes. A suitable neighbour comparison lets us move toward a side that must contain a peak.

**Q29. What causes an infinite loop?**  
Bounds fail to shrink, often due to incorrect midpoint or boundary updates.

**Q30. Is Binary Search always best?**  
No. It needs sorted data or a monotonic condition; Linear Search may be simpler for small or unsorted input.

---

# 13. Intermediate-to-advanced coding practice

Difficulty labels are approximate.

## Intermediate

| Problem | Pattern |
|---|---|
| [704 — Binary Search](https://leetcode.com/problems/binary-search/) | Standard template |
| [35 — Search Insert Position](https://leetcode.com/problems/search-insert-position/) | Lower bound |
| [34 — Find First and Last Position](https://leetcode.com/problems/find-first-and-last-position-of-element-in-sorted-array/) | Boundary search |
| [33 — Search in Rotated Sorted Array](https://leetcode.com/problems/search-in-rotated-sorted-array/) | Rotated array |
| [69 — Sqrt(x)](https://leetcode.com/problems/sqrtx/) | Search on answer |
| [74 — Search a 2D Matrix](https://leetcode.com/problems/search-a-2d-matrix/) | Matrix search |

## Upper-intermediate

| Problem | Pattern |
|---|---|
| [153 — Find Minimum in Rotated Sorted Array](https://leetcode.com/problems/find-minimum-in-rotated-sorted-array/) | Rotated array |
| [162 — Find Peak Element](https://leetcode.com/problems/find-peak-element/) | Search on slope |
| [875 — Koko Eating Bananas](https://leetcode.com/problems/koko-eating-bananas/) | Minimum feasible answer |
| [1011 — Capacity To Ship Packages Within D Days](https://leetcode.com/problems/capacity-to-ship-packages-within-d-days/) | Monotonic feasibility |
| [1283 — Find the Smallest Divisor Given a Threshold](https://leetcode.com/problems/find-the-smallest-divisor-given-a-threshold/) | Answer-space search |

## Advanced

| Problem | Pattern |
|---|---|
| [4 — Median of Two Sorted Arrays](https://leetcode.com/problems/median-of-two-sorted-arrays/) | Partition-based search |
| [410 — Split Array Largest Sum](https://leetcode.com/problems/split-array-largest-sum/) | Binary Search on answer |
| [154 — Find Minimum in Rotated Sorted Array II](https://leetcode.com/problems/find-minimum-in-rotated-sorted-array-ii/) | Duplicates + rotation |
| [778 — Swim in Rising Water](https://leetcode.com/problems/swim-in-rising-water/) | Threshold search / graph search |
| [1231 — Divide Chocolate](https://leetcode.com/problems/divide-chocolate/) | Maximise minimum |

### Suggested order

1. 704 — master the standard template.
2. 35 and 34 — learn boundaries and duplicates.
3. 33 and 153 — practise rotated arrays.
4. 875 and 1011 — learn Binary Search on answer.
5. 4 and 410 — attempt advanced problems.

## 14. Quick revision

- Binary Search repeatedly halves a search interval.
- Standard Binary Search requires sorted data.
- Best time: `O(1)`.
- Average/worst time: `O(log n)`.
- Iterative auxiliary space: `O(1)`.
- Recursive auxiliary space: `O(log n)`.
- Lower bound: first value `>= target`.
- Upper bound: first value `> target`.
- Answer-space Binary Search needs a monotonic feasibility condition.
- Safer midpoint: `left + (right-left)/2`.
