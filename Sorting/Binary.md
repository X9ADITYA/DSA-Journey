# Binary Search — DSA (C++)

A practical learning project covering Binary Search, an important searching technique in Data Structures and Algorithms.

## Project structure

```text
Binary-Search-DSA-Project/
├── binary_search.cpp   # Iterative and recursive implementations
├── binary_notes.md     # Concepts, dry run, complexity, viva and interview Q&A
└── README.md           # Project documentation
```

## What is Binary Search?

Binary Search finds a target in a sorted collection by repeatedly dividing the current search interval in half.

## Implementations

### Iterative
- Uses a `while` loop.
- Uses `left`, `right`, and `mid`.
- Auxiliary space: `O(1)`.

### Recursive
- Recursively searches the remaining half.
- Uses `left > right` as its base case.
- Auxiliary space: `O(log n)` call-stack space.

Both return the target index or `-1` if not found.

## Requirement

The sample uses a sorted array. Standard Binary Search requires sorted input.

## Compile and run

Linux / macOS:

```bash
g++ -std=c++17 binary_search.cpp -o binary_search
./binary_search
```

Windows PowerShell (MinGW):

```powershell
g++ -std=c++17 binary_search.cpp -o binary_search.exe
.\binary_search.exe
```

Enter a target value when prompted.

## Complexity

| Case | Time |
|---|---:|
| Best | `O(1)` |
| Average | `O(log n)` |
| Worst | `O(log n)` |

| Implementation | Auxiliary space |
|---|---:|
| Iterative | `O(1)` |
| Recursive | `O(log n)` |

See [binary_notes.md](binary_notes.md) for the derivation, dry run, variations, 30 viva/interview questions with answers, and practice problems.

## Learning order

1. Standard Binary Search.
2. First and last occurrence.
3. Lower bound and upper bound.
4. Search in rotated sorted arrays.
5. Binary Search on answer.
6. Advanced partition-based Binary Search.

---

Happy learning and happy coding!
