#include <iostream>
#include <vector>
using namespace std;

int linearSearch(const vector<int>& arr, int target) {
    for (int i = 0; i < static_cast<int>(arr.size()); ++i) {
        if (arr[i] == target) return i;
    }
    return -1;
}

vector<int> findAllOccurrences(const vector<int>& arr, int target) {
    vector<int> indices;
    for (int i = 0; i < static_cast<int>(arr.size()); ++i) {
        if (arr[i] == target) indices.push_back(i);
    }
    return indices;
}

int main() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;
    if (n < 0) {
        cout << "Number of elements cannot be negative.\\n";
        return 1;
    }

    vector<int> arr(n);
    cout << "Enter " << n << " elements:\\n";
    for (int i = 0; i < n; ++i) cin >> arr[i];

    int target;
    cout << "Enter value to search: ";
    cin >> target;

    int index = linearSearch(arr, target);
    if (index == -1) cout << target << " was not found.\\n";
    else cout << target << " found at index " << index
              << " (position " << index + 1 << ").\\n";

    vector<int> all = findAllOccurrences(arr, target);
    if (all.size() > 1) {
        cout << "All matching indices: ";
        for (int i = 0; i < static_cast<int>(all.size()); ++i) {
            if (i) cout << ", ";
            cout << all[i];
        }
        cout << '\\n';
    }
    return 0;
}
