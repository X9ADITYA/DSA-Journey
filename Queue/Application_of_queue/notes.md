# Queue Applications in C++ — Notes, Interview Questions and Problems

## 1. Queue Basics

A **queue** is a linear data structure that follows **FIFO (First In, First Out)**. The first element inserted is the first element removed.

In C++, the Standard Template Library (STL) provides `std::queue` in the `<queue>` header.

### Main queue operations

| Operation | Meaning | C++ syntax |
|---|---|---|
| Enqueue | Insert at the rear | `q.push(value)` |
| Dequeue | Remove the front element | `q.pop()` |
| Front | Access the first element | `q.front()` |
| Back | Access the last element | `q.back()` |
| isEmpty | Check if queue is empty | `q.empty()` |
| Size | Number of elements | `q.size()` |

**Important:** `q.pop()` removes the front element but does not return it. Use `q.front()` first if you need its value.

## 2. Applications

### A. Data categorization
Incoming records are placed into separate queues according to a category, such as sports, education, or technology.

**Example:** A learning platform receives notes and routes each note into a subject-specific queue.

**Data structures used:** `map<string, queue<Record>>`.

**Complexity:** For `n` records, insertion is O(n log k) with an ordered map, where `k` is the number of categories. Queue insertion is O(1).

### B. Job scheduling
Tasks submitted to a system wait in a queue until a worker is available. A simple FIFO scheduler executes the earliest submitted job first.

**Example:** A printer stores print requests and processes them in arrival order.

**Complexity:** Queue insertion and removal are O(1); processing `n` jobs is O(n), excluding each job's actual work.

### C. Process scheduling — Round Robin
Round Robin gives each ready process a fixed CPU time called a **time quantum**. If the process is not complete after its time slice, it is inserted at the rear of the ready queue.

**Example:** P1 has 5 units, P2 has 3 units, P3 has 7 units, and the time quantum is 2.

**Complexity:** Each queue operation is O(1). The number of turns depends on process burst times and the quantum.

### D. Queue simulation
Queues can model waiting lines in banks, hospitals, ticket counters, and call centers. A simulation can calculate waiting time and average waiting time.

**Example:** Customers arrive at a bank and are served by one counter in FIFO order.

**Complexity:** The provided simulation sorts customers in O(n log n), then processes each customer in O(1) queue operations.

## 3. Interview Questions with Answers

1. **What is a queue?**  
   A linear data structure that follows FIFO.

2. **What does FIFO stand for?**  
   First In, First Out.

3. **What are enqueue and dequeue?**  
   Enqueue inserts an element at the rear; dequeue removes the front element.

4. **Which header file is used for queue in C++?**  
   `#include <queue>`.

5. **How do you declare an integer queue?**  
   `queue<int> q;`.

6. **What is the difference between `front()` and `back()`?**  
   `front()` accesses the first element; `back()` accesses the last element.

7. **Does `queue::pop()` return the removed value?**  
   No. It only removes the front element. Read `front()` before calling `pop()`.

8. **What is the difference between stack and queue?**  
   A stack follows LIFO; a queue follows FIFO.

9. **What is a circular queue?**  
   A queue in which the last position logically connects to the first, allowing array space to be reused.

10. **What is a priority queue?**  
    A structure that removes elements according to priority rather than insertion order. C++ provides `priority_queue` in `<queue>`.

11. **What is Round Robin scheduling?**  
    A preemptive CPU scheduling method that gives each ready process a fixed time quantum in rotation.

12. **What happens if a process is unfinished after its time quantum?**  
    It goes to the rear of the ready queue.

13. **What is queue overflow?**  
    Trying to insert into a full bounded queue.

14. **What is queue underflow?**  
    Trying to remove an element from an empty queue.

15. **Where are queues used?**  
    CPU scheduling, print spooling, network packet handling, breadth-first search, and customer-service simulations.

16. **What is the time complexity of `push()` and `pop()` in `std::queue`?**  
    They are constant-time operations, O(1).

17. **What is starvation?**  
    A process waits indefinitely because other processes keep receiving service. It can occur in some priority-based schedulers.

18. **How do you calculate average waiting time?**  
    Total waiting time divided by the number of customers or processes served.

## 4. Practice Problems

### Beginner
1. Implement a queue using an array.
2. Implement a queue using a linked list.
3. Reverse a queue using a stack.
4. Generate binary numbers from 1 to `n` using a queue.
5. Find the first non-repeating character in a character stream.

### Intermediate
6. Implement a circular queue with fixed capacity.
7. Implement a queue using two stacks.
8. Implement a stack using two queues.
9. Given customer arrival and service times, calculate each customer's waiting time.
10. Categorize support tickets into separate queues by issue type.

### Advanced
11. Implement a priority-based job scheduler and compare it with FIFO.
12. Simulate multiple service counters and calculate average waiting time.
13. Extend Round Robin to include arrival times, completion time, turnaround time, and waiting time.
14. Simulate a printer queue using document page counts and printer speed.
15. Implement a producer-consumer system using a bounded queue and synchronization.

## 5. Suggested Improvements

- Take categories, jobs, processes, and customers as user input.
- Add queue capacity and overflow handling.
- Compare FIFO with priority scheduling.
- Calculate turnaround and waiting times for CPU scheduling.
- Simulate multiple bank counters.
- Track the maximum queue length.
- Save simulation output to a file.
