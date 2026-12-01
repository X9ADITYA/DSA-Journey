# Linear Search — Notes

## 1. Definition
Linear search (sequential search) checks elements one by one from the beginning. It stops when the target is found or when all elements have been checked. The input does not need to be sorted.

## 2. Example / dry run
Array: `[12, 5, 8, 20, 3]`, target: `20`

| Index | Value | Comparison | Result |
|---:|---:|---|---|
| 0 | 12 | 12 == 20? | No |
| 1 | 5 | 5 == 20? | No |
| 2 | 8 | 8 == 20? | No |
| 3 | 20 | 20 == 20? | Found; stop |

The target is at index `3`, which is position `4`.

## 3. Algorithm
1. Start at index 0.
2. Compare the current element with the target.
3. If equal, return the current index.
4. Otherwise, move to the next element.
5. If the loop finishes, return `-1`.

## 4. Pseudocode
```text
LINEAR_SEARCH(array, target):
    for i = 0 to length(array) - 1:
        if array[i] == target:
            return i
    return -1
```

## 5. Main C++ function
See `linear_search.cpp` for the complete runnable program.

```cpp
int linearSearch(const vector<int>& arr, int target) {
    for (int i = 0; i < static_cast<int>(arr.size()); ++i) {
        if (arr[i] == target) return i;
    }
    return -1;
}
```

`const vector<int>&` avoids copying the vector and prevents modification. The function returns the first matching zero-based index, or `-1` if absent. `findAllOccurrences()` in the main file scans the complete vector and returns every matching index.

## 6. Time and space complexity
Let `n` be the number of elements.

| Case | Situation | Time |
|---|---|---:|
| Best | Target is first | `O(1)` |
| Average | Target is at an arbitrary position | `O(n)` |
| Worst | Target is last or absent | `O(n)` |

**Space complexity**
- Basic iterative search: `O(1)` auxiliary space.
- Finding all occurrences: `O(k)` extra space for `k` matching indices; worst case `O(n)`.
- The input array is not counted as auxiliary space.

## 7. Advantages
- Easy to understand and implement.
- Works on sorted and unsorted data.
- No preprocessing or sorting is needed.
- Useful for small collections and sequential data structures.

## 8. Disadvantages
- May inspect every element.
- Can be inefficient for very large collections.
- Binary search is faster on sorted data with random access: `O(log n)` rather than `O(n)`.

## 9. Linear search vs binary search

| Feature | Linear search | Binary search |
|---|---|---|
| Sorted input required | No | Yes |
| Method | Checks one by one | Halves the search range |
| Worst-case time | `O(n)` | `O(log n)` |
| Best suited for | Small/unsorted data | Large/sorted data |

## 10. Common mistakes
1. Returning `i + 1` when a zero-based index is expected.
2. Forgetting to return `-1` if the target is absent.
3. Returning immediately when asked to find all occurrences.
4. Accessing an index outside the array bounds.
5. Assuming linear search requires sorted input.
6. Confusing index (starts at 0) with position (usually starts at 1).

---

# 11. LeetCode implementations using linear traversal

The following are selected LeetCode problems solved with a linear scan. Use the relevant `Solution` class on LeetCode; do not add `main()`. Include standard headers such as `<vector>` and `<string>` where needed.

## 1295. Find Numbers with Even Number of Digits
Scan each number, count its digits, and count numbers with an even digit count.

```cpp
class Solution {
public:
    int findNumbers(vector<int>& nums) {
        int answer = 0;
        for (int num : nums) {
            int digits = 0;
            do {
                ++digits;
                num /= 10;
            } while (num != 0);
            if (digits % 2 == 0) ++answer;
        }
        return answer;
    }
};
```
Time: `O(n * d)`, where `d` is the maximum number of digits; effectively `O(n)` for bounded integers. Extra space: `O(1)`.

## 1773. Count Items Matching a Rule
Determine which field to inspect, then scan every item.

```cpp
class Solution {
public:
    int countMatches(vector<vector<string>>& items,
                     string ruleKey, string ruleValue) {
        int index = 2;
        if (ruleKey == "type") index = 0;
        else if (ruleKey == "color") index = 1;

        int answer = 0;
        for (const auto& item : items) {
            if (item[index] == ruleValue) ++answer;
        }
        return answer;
    }
};
```
Time: `O(n)` assuming bounded string comparisons. Extra space: `O(1)`.

## 2089. Find Target Indices After Sorting Array
Count values smaller than the target and equal to it. In the sorted result, the target's indices start at the count of smaller values.

```cpp
class Solution {
public:
    vector<int> targetIndices(vector<int>& nums, int target) {
        int smaller = 0, equal = 0;
        for (int x : nums) {
            if (x < target) ++smaller;
            else if (x == target) ++equal;
        }

        vector<int> answer;
        for (int i = 0; i < equal; ++i)
            answer.push_back(smaller + i);
        return answer;
    }
};
```
Time: `O(n + k)` including output construction, where `k` is the number of matches. Extra space: `O(k)` for the returned vector.

## 1431. Kids With the Greatest Number of Candies
Find the maximum, then linearly check each child after adding the extra candies.

```cpp
class Solution {
public:
    vector<bool> kidsWithCandies(vector<int>& candies, int extraCandies) {
        int maximum = 0;
        for (int x : candies) maximum = max(maximum, x);

        vector<bool> answer;
        for (int x : candies)
            answer.push_back(x + extraCandies >= maximum);
        return answer;
    }
};
```
Time: `O(n)` (two passes). Extra space: `O(n)` for the returned vector; `O(1)` auxiliary space excluding output.

## 1920. Build Array from Permutation
For each index, append the element at `nums[i]`.

```cpp
class Solution {
public:
    vector<int> buildArray(vector<int>& nums) {
        vector<int> answer;
        for (int i = 0; i < static_cast<int>(nums.size()); ++i)
            answer.push_back(nums[nums[i]]);
        return answer;
    }
};
```
Time: `O(n)`. Extra space: `O(n)` for the returned vector.

---

# 12. Interview questions and answers

**Q1. What is linear search?**  
A: A method that checks elements sequentially until the target is found or the collection ends.

**Q2. Does it require sorted data?**  
A: No.

**Q3. Best-case time complexity?**  
A: `O(1)`, when the first element matches.

**Q4. Worst-case time complexity?**  
A: `O(n)`, when the target is last or absent.

**Q5. Auxiliary space complexity of iterative linear search?**  
A: `O(1)`.

**Q6. Can it find duplicate values?**  
A: Yes. Continue scanning and collect every matching index.

**Q7. Why return `-1`?**  
A: It indicates that no valid index was found.

**Q8. When is linear search useful?**  
A: For small or unsorted collections, and data structures without efficient random access.

**Q9. Why is binary search faster on sorted arrays?**  
A: It halves the remaining search range at each step.

**Q10. Maximum number of comparisons?**  
A: `n` for `n` elements.

**Q11. Difference between index and position?**  
A: Index is zero-based; position is usually one-based. Position = index + 1.

**Q12. How do you find all occurrences?**  
A: Do not return on the first match; append each matching index and return after the loop.

## 13. Practice tasks
1. Return the first occurrence of a target.
2. Return the last occurrence.
3. Count target occurrences.
4. Return all matching indices.
5. Search for a character in a string.
6. Find minimum and maximum in one traversal.
7. Search every element of a 2D matrix.
8. Implement linear search for `vector<string>`.

## 14. Quick revision
- Checks elements one by one.
- Works with unsorted data.
- Best time: `O(1)`.
- Average/worst time: `O(n)`.
- Basic iterative auxiliary space: `O(1)`.
- Return `-1` when not found.
