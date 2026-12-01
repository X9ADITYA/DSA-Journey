#include <iostream>
#include <vector>
using namespace std;

// Iterative Binary Search: array must be sorted.
int binarySearch(const vector<int>& a, int target) {
    int left = 0, right = (int)a.size() - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2; // Avoids left + right overflow.
        if (a[mid] == target) return mid;
        if (a[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

// Recursive Binary Search.
int binarySearchRecursive(const vector<int>& a, int left,
                          int right, int target) {
    if (left > right) return -1; // Empty search interval.
    int mid = left + (right - left) / 2;
    if (a[mid] == target) return mid;
    if (a[mid] < target)
        return binarySearchRecursive(a, mid + 1, right, target);
    return binarySearchRecursive(a, left, mid - 1, target);
}

int main() {
    vector<int> arr = {3, 7, 12, 18, 24, 31, 39, 45, 52};
    int target;

    cout << "Sorted array: ";
    for (int x : arr) cout << x << " ";
    cout << "\nEnter target: ";
    cin >> target;

    int i = binarySearch(arr, target);
    if (i == -1) cout << "Iterative: target not found\n";
    else cout << "Iterative: found at index " << i << '\n';

    int r = binarySearchRecursive(arr, 0, (int)arr.size() - 1, target);
    if (r == -1) cout << "Recursive: target not found\n";
    else cout << "Recursive: found at index " << r << '\n';
    return 0;
}
