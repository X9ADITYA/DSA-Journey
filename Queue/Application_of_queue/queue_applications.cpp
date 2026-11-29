#include <algorithm>
#include <iomanip>
#include <iostream>
#include <map>
#include <queue>
#include <string>
#include <vector>
using namespace std;

// ------------------------------------------------------------
// 1. DATA CATEGORIZATION
// Route records into separate queues according to category.
// ------------------------------------------------------------
struct Record {
    int id;
    string category;
    string title;
};

void dataCategorizationDemo() {
    vector<Record> records = {
        {101, "sports", "Football match"},
        {102, "technology", "C++ tutorial"},
        {103, "education", "Data structures notes"},
        {104, "sports", "Cricket score"},
        {105, "technology", "Artificial intelligence article"}
    };

    map<string, queue<Record>> categoryQueues;

    for (const Record& record : records) {
        categoryQueues[record.category].push(record);
    }

    cout << "\nDATA CATEGORIZATION\n";
    for (auto& entry : categoryQueues) {
        cout << "\n" << entry.first << " queue:\n";
        queue<Record>& q = entry.second;

        while (!q.empty()) {
            Record current = q.front();
            q.pop();
            cout << "  ID " << current.id << ": " << current.title << '\n';
        }
    }
}

// ------------------------------------------------------------
// 2. JOB SCHEDULING
// Execute jobs in First-In, First-Out (FIFO) order.
// ------------------------------------------------------------
struct Job {
    int jobId;
    string description;
};

void jobSchedulingDemo() {
    queue<Job> jobQueue;

    vector<Job> jobs = {
        {1, "Generate report"},
        {2, "Send email"},
        {3, "Create backup"}
    };

    cout << "\nJOB SCHEDULING\n";
    for (const Job& job : jobs) {
        jobQueue.push(job);
        cout << "Submitted job " << job.jobId
             << ": " << job.description << '\n';
    }

    cout << "\nExecuting jobs:\n";
    while (!jobQueue.empty()) {
        Job current = jobQueue.front();
        jobQueue.pop();
        cout << "Running job " << current.jobId
             << ": " << current.description << '\n';
    }
    cout << "All jobs completed.\n";
}

// ------------------------------------------------------------
// 3. PROCESS SCHEDULING - ROUND ROBIN
// Each process receives at most one time quantum per turn.
// Unfinished processes return to the rear of the ready queue.
// ------------------------------------------------------------
struct Process {
    string processId;
    int burstTime;
    int remainingTime;
};

void roundRobin(const vector<pair<string, int>>& processData,
                int timeQuantum) {
    if (timeQuantum <= 0) {
        cout << "Error: time quantum must be greater than zero.\n";
        return;
    }

    queue<Process> readyQueue;
    for (const auto& item : processData) {
        if (item.second <= 0) {
            cout << "Error: burst times must be positive.\n";
            return;
        }
        readyQueue.push({item.first, item.second, item.second});
    }

    int currentTime = 0;
    map<string, int> completionTimes;

    cout << "\nPROCESS SCHEDULING - ROUND ROBIN\n";
    cout << "Time quantum: " << timeQuantum << '\n';
    cout << "Execution timeline:\n";

    while (!readyQueue.empty()) {
        Process current = readyQueue.front();
        readyQueue.pop();

        int executionTime = min(timeQuantum, current.remainingTime);
        int startTime = currentTime;
        currentTime += executionTime;
        current.remainingTime -= executionTime;

        cout << "  " << current.processId << ": "
             << startTime << " -> " << currentTime
             << " (ran for " << executionTime << ")\n";

        if (current.remainingTime > 0) {
            readyQueue.push(current);
        } else {
            completionTimes[current.processId] = currentTime;
        }
    }

    cout << "\nCompletion times:\n";
    for (const auto& entry : completionTimes) {
        cout << "  " << entry.first << ": " << entry.second << '\n';
    }
}

void processSchedulingDemo() {
    vector<pair<string, int>> processes = {
        {"P1", 5}, {"P2", 3}, {"P3", 7}
    };
    roundRobin(processes, 2);
}

// ------------------------------------------------------------
// 4. QUEUE-BASED SIMULATION - BANK COUNTER
// Customers arrive at different times and are served FIFO.
// Time is measured in minutes.
// ------------------------------------------------------------
struct Customer {
    int customerId;
    int arrivalTime;
    int serviceTime;
};

void bankQueueSimulation(vector<Customer> customers) {
    sort(customers.begin(), customers.end(),
         [](const Customer& a, const Customer& b) {
             return a.arrivalTime < b.arrivalTime;
         });

    queue<Customer> waitingQueue;
    int nextCustomer = 0;
    int currentTime = 0;
    int totalWaitingTime = 0;
    int completed = 0;

    cout << "\nBANK COUNTER QUEUE SIMULATION\n";

    while (nextCustomer < static_cast<int>(customers.size())
           || !waitingQueue.empty()) {

        // If no one is waiting, move time to the next arrival.
        if (waitingQueue.empty() &&
            nextCustomer < static_cast<int>(customers.size())) {
            currentTime = max(currentTime,
                              customers[nextCustomer].arrivalTime);
        }

        // Add every customer who has arrived by currentTime.
        while (nextCustomer < static_cast<int>(customers.size()) &&
               customers[nextCustomer].arrivalTime <= currentTime) {
            Customer c = customers[nextCustomer];
            waitingQueue.push(c);
            cout << "Minute " << currentTime << ": Customer "
                 << c.customerId << " joins the queue\n";
            ++nextCustomer;
        }

        if (waitingQueue.empty()) {
            continue;
        }

        Customer current = waitingQueue.front();
        waitingQueue.pop();

        int startTime = currentTime;
        int waitingTime = startTime - current.arrivalTime;
        totalWaitingTime += waitingTime;

        cout << "Minute " << startTime << ": Serving customer "
             << current.customerId << " for "
             << current.serviceTime << " minute(s)\n";

        currentTime += current.serviceTime;
        ++completed;

        cout << "Minute " << currentTime << ": Customer "
             << current.customerId << " finishes (waited "
             << waitingTime << " minute(s))\n";
    }

    double averageWait = completed == 0
        ? 0.0
        : static_cast<double>(totalWaitingTime) / completed;

    cout << "\nCustomers served: " << completed << '\n';
    cout << "Total waiting time: " << totalWaitingTime << " minute(s)\n";
    cout << fixed << setprecision(2);
    cout << "Average waiting time: " << averageWait << " minute(s)\n";
}

void simulationDemo() {
    vector<Customer> customers = {
        {1, 0, 3},
        {2, 1, 2},
        {3, 2, 4},
        {4, 6, 1}
    };
    bankQueueSimulation(customers);
}

// ------------------------------------------------------------
// MAIN MENU
// ------------------------------------------------------------
int main() {
    int choice;

    do {
        cout << "\n========== QUEUE APPLICATIONS ==========\n";
        cout << "1. Data categorization\n";
        cout << "2. Job scheduling\n";
        cout << "3. Process scheduling\n";
        cout << "4. Queue simulation\n";
        cout << "5. Run all examples\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number.\n";
            return 1;
        }

        switch (choice) {
            case 1:
                dataCategorizationDemo();
                break;
            case 2:
                jobSchedulingDemo();
                break;
            case 3:
                processSchedulingDemo();
                break;
            case 4:
                simulationDemo();
                break;
            case 5:
                dataCategorizationDemo();
                jobSchedulingDemo();
                processSchedulingDemo();
                simulationDemo();
                break;
            case 0:
                cout << "Program ended.\n";
                break;
            default:
                cout << "Invalid choice. Please select 0 to 5.\n";
        }
    } while (choice != 0);

    return 0;
}
