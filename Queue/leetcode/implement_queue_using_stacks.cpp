#include <stack>
using namespace std;

class MyQueue {
private:
    stack<int> inputStack;
    stack<int> outputStack;

    // Move elements only when outputStack is empty.
    void transferIfNeeded() {
        if (outputStack.empty()) {
            while (!inputStack.empty()) {
                outputStack.push(inputStack.top());
                inputStack.pop();
            }
        }
    }

public:
    MyQueue() {
        // Both stacks are empty when the queue is created.
    }

    // Insert element x at the back of the queue.
    // Time: O(1)
    void push(int x) {
        inputStack.push(x);
    }

    // Remove and return the front element.
    // Amortized time: O(1), worst case: O(n)
    int pop() {
        transferIfNeeded();

        int frontElement = outputStack.top();
        outputStack.pop();

        return frontElement;
    }

    // Return the front element without removing it.
    // Amortized time: O(1), worst case: O(n)
    int peek() {
        transferIfNeeded();

        return outputStack.top();
    }

    // Return true if both stacks are empty.
    // Time: O(1)
    bool empty() {
        return inputStack.empty() && outputStack.empty();
    }
};

/*
LeetCode usage example:

MyQueue* obj = new MyQueue();
obj->push(10);
obj->push(20);
int frontValue = obj->peek(); // 10
int removedValue = obj->pop(); // 10
bool isEmpty = obj->empty();   // false
*/
