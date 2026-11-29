# LeetCode 232 — Implement Queue using Stacks

## 1. Problem statement

Implement a First-In-First-Out (FIFO) queue using only two stacks. The queue must support:

- `push(x)`: Insert `x` at the back of the queue.
- `pop()`: Remove and return the element at the front.
- `peek()`: Return the front element without removing it.
- `empty()`: Return `true` if the queue contains no elements; otherwise return `false`.

Problem link: https://leetcode.com/problems/implement-queue-using-stacks/

## 2. Understand the difference between a stack and a queue

### Stack — LIFO

LIFO means **Last In, First Out**. The last element inserted is the first element removed.

Example:

```text
Push: 10, 20, 30

Top
  30  <- removed first
  20
  10
```

### Queue — FIFO

FIFO means **First In, First Out**. The first element inserted is the first element removed.

Example:

```text
Insert: 10, 20, 30

Front                 Rear
  10  ->  20  ->  30
  ^ removed first
```

The challenge is that stacks naturally reverse the order in which elements are removed. We use two stacks to make that reversal work in favor of a queue.

## 3. Main idea: use two stacks

We create:

- `inputStack`: receives all newly inserted elements.
- `outputStack`: provides the front element for `pop()` and `peek()`.

### How it works

**Push operation**

Always insert a new value into `inputStack`.

For example, after:

```text
push(10)
push(20)
push(30)
```

The stacks look like:

```text
inputStack (top = 30)     outputStack
       30
       20
       10
```

**Transfer operation**

When `outputStack` is empty and we need the front element, move every element from `inputStack` to `outputStack`.

Each move uses:

1. Read `inputStack.top()`.
2. Push that value into `outputStack`.
3. Pop it from `inputStack`.

After transferring:

```text
inputStack              outputStack (top = 10)
                              10
                              20
                              30
```

The order is reversed. The oldest inserted element, `10`, is now on top of `outputStack`, so it can be removed first.

**Pop operation**

- If `outputStack` is empty, transfer elements from `inputStack`.
- Read the top of `outputStack`.
- Pop it and return the saved value.

**Peek operation**

- If `outputStack` is empty, transfer elements from `inputStack`.
- Return `outputStack.top()` without removing it.

**Empty operation**

The queue is empty only if both stacks are empty:

```cpp
inputStack.empty() && outputStack.empty()
```

## 4. Step-by-step dry run

Consider these operations:

```text
push(10)
push(20)
push(30)
peek()
pop()
peek()
empty()
```

| Step | Operation | inputStack (top at right) | outputStack (top at right) | Result |
|---|---|---|---|---|
| 1 | `push(10)` | `[10]` | `[]` | — |
| 2 | `push(20)` | `[10, 20]` | `[]` | — |
| 3 | `push(30)` | `[10, 20, 30]` | `[]` | — |
| 4 | `peek()` | `[]` | `[30, 20, 10]` | `10` |
| 5 | `pop()` | `[]` | `[30, 20]` | `10` |
| 6 | `peek()` | `[]` | `[30, 20]` | `20` |
| 7 | `empty()` | `[]` | `[30, 20]` | `false` |

The rightmost value in each stack representation is its top.

## 5. Time complexity analysis

Let `n` be the number of elements moved during a transfer.

| Operation | Time complexity | Explanation |
|---|---|---|
| `push(x)` | O(1) | One push into `inputStack`. |
| `pop()` | Amortized O(1); worst-case O(n) | It may transfer n elements once, then removes one. |
| `peek()` | Amortized O(1); worst-case O(n) | It may transfer n elements once, then reads the top. |
| `empty()` | O(1) | Checks whether two stacks are empty. |

### Why is pop/peek amortized O(1)?

At first glance, `pop()` and `peek()` can take O(n) because transferring n elements requires n pops and n pushes.

However, each element:

1. Is pushed into `inputStack` exactly once.
2. Is transferred to `outputStack` at most once.
3. Is removed from `outputStack` at most once.

An element is never transferred back to `inputStack`.

Therefore, across a sequence of many queue operations, the total number of stack operations is proportional to the number of inserted elements. The average cost per operation is O(1), called **amortized O(1)**.

For example, if 100 elements are pushed and then all 100 are popped, the transfer happens once for those elements, not once per pop.

### Space complexity: O(n)

In the worst case, all n queue elements are stored across the two stacks. Therefore, auxiliary space is O(n).

## 6. C++ STL functions used

| Function | Meaning |
|---|---|
| `stack<int> s;` | Creates a stack of integers. |
| `s.push(x)` | Inserts x at the top. |
| `s.pop()` | Removes the top element. Does not return it. |
| `s.top()` | Returns the top element. |
| `s.empty()` | Checks whether the stack is empty. |

**Important C++ detail:** `stack::pop()` returns `void`. Save `top()` before calling `pop()` if you need the removed value.

## 7. Common mistakes

1. Transferring elements on every `push()`. This is unnecessary and can make operations inefficient.
2. Transferring elements when `outputStack` is not empty. This can break the correct FIFO order.
3. Calling `top()` on an empty stack.
4. Assuming `pop()` returns the removed value in C++. It does not.
5. Checking only one stack in `empty()`. Both stacks must be empty.

## 8. Interview questions

**Q1. Why are two stacks sufficient to implement a queue?**  
Because transferring elements from one stack to another reverses their order. This makes the oldest inserted element available at the top of the second stack.

**Q2. Why do we transfer only when `outputStack` is empty?**  
Because `outputStack` already contains older elements that must be removed before newer elements in `inputStack`.

**Q3. What is the worst-case time complexity of one `pop()`?**  
O(n), when it has to transfer n elements.

**Q4. What is the amortized time complexity of `pop()`?**  
O(1), because each element is transferred at most once and removed once.

**Q5. What is the space complexity?**  
O(n), for n elements stored across both stacks.

**Q6. What does FIFO stand for?**  
First In, First Out.

**Q7. What does LIFO stand for?**  
Last In, First Out.

## 9. Practice extensions

1. Implement the same queue using one stack and recursion.
2. Implement a stack using two queues (LeetCode 225).
3. Design a circular queue (LeetCode 622).
4. Implement a moving average from a data stream (LeetCode 346).
5. Implement a first unique number data structure (LeetCode 1429).

## 10. Final takeaway

The key technique is **lazy transfer**:

- Insert new elements into `inputStack`.
- Use `outputStack` for front access and removal.
- Transfer only when `outputStack` is empty.

This preserves FIFO order while giving O(1) amortized time for `push`, `pop`, and `peek`, with O(n) space.
