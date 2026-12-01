# Linear Search in C++

## Files
- `linear_search.cpp`: runnable C++ program for finding the first occurrence and all occurrences.
- `notes.md`: concept explanation, algorithm, dry run, complexity analysis, interview Q&A, and LeetCode implementations.

## What is linear search?
Linear search checks each element sequentially until the target is found or the collection ends. It works on sorted and unsorted data.

## Compile and run

Windows:
```bash
g++ -std=c++11 -Wall -Wextra linear_search.cpp -o linear_search.exe
linear_search.exe
```

Linux/macOS:
```bash
g++ -std=c++11 -Wall -Wextra linear_search.cpp -o linear_search
./linear_search
```

## Example
```text
Enter number of elements: 6
Enter 6 elements:
12 5 8 5 20 3
Enter value to search: 5
5 found at index 1 (position 2).
All matching indices: 1, 3
```

Array indices are zero-based; displayed positions are one-based. The program expects valid integer input.
