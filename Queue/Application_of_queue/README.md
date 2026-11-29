# Applications of Queues in C++

This project demonstrates four practical applications of the queue data structure using C++ and the Standard Template Library (STL).

## Applications included

1. **Data categorization** — routes records into separate category queues.
2. **Job scheduling** — processes submitted jobs in FIFO order.
3. **Process scheduling** — simulates Round Robin CPU scheduling.
4. **Simulation** — models customers waiting at a single bank counter.

## Requirements

- A C++ compiler supporting C++11 or newer (G++, Clang, or Visual C++).
- No external libraries are required.

## Project files

| File | Description |
|---|---|
| `queue_applications.cpp` | Complete C++ program with all four examples |
| `notes.md` | Queue concepts, interview questions and answers, practice problems |
| `README.md` | Setup and execution instructions |

## Compile

Open a terminal in the project folder and run:

```bash
g++ -std=c++11 -Wall -Wextra queue_applications.cpp -o queue_applications
```

On Windows, this creates `queue_applications.exe`.

## Run

Linux/macOS:

```bash
./queue_applications
```

Windows:

```bash
queue_applications.exe
```

## Menu

```text
========== QUEUE APPLICATIONS ==========
1. Data categorization
2. Job scheduling
3. Process scheduling
4. Queue simulation
5. Run all examples
0. Exit
```

Choose `5` to execute all four demonstrations.

## C++ concepts demonstrated

- `std::queue` and FIFO ordering
- `push()`, `front()`, `pop()`, `empty()`, and `size()`
- Structures (`struct`)
- `map` containing multiple queues
- FIFO job scheduling
- Round Robin CPU scheduling
- Sorting customer arrivals
- Calculating waiting and average waiting time

## Sample data

- Categorization: five records across sports, technology, and education.
- Job scheduling: three jobs submitted in order.
- Process scheduling: P1=5, P2=3, P3=7 with time quantum 2.
- Bank simulation: four customers with different arrival and service times.

The program uses fixed sample data to make the output repeatable. Edit the vectors in the source file to test other cases.

## Learning notes and limitations

- The job scheduler is an educational FIFO example, not a production job-processing service.
- The Round Robin example assumes all processes are ready at time zero.
- The bank simulation uses one counter and serves customers in arrival order.
- See `notes.md` for interview preparation, complexity discussion, and additional coding problems.
