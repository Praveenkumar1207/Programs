#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Binary search implementation - returns index of element or -1 if not found
int binarySearch(vector<int>& arr, int target) {
    int left = 0;
    int right = arr.size() - 1;
    
    while (left <= right) {
        int mid = left + (right - left) / 2;  // Prevent overflow
        
        // Check if target is at mid
        if (arr[mid] == target) {
            return mid;
        }
        
        // If target is greater, ignore left half
        if (arr[mid] < target) {
            left = mid + 1;
        }
        // If target is smaller, ignore right half
        else {
            right = mid - 1;
        }
    }
    
    return -1;  // Element not found
}

int main() {
    // Example sorted array
    vector<int> arr = {2, 5, 8, 12, 16, 23, 38, 45, 56, 67, 78};
    
    cout << "Sorted Array: ";
    for (int num : arr) {
        cout << num << " ";
    }
    cout << endl;
    
    // Test cases
    int targets[] = {23, 67, 100, 2, 78};
    
    for (int target : targets) {
        int result = binarySearch(arr, target);
        if (result != -1) {
            cout << "Element " << target << " found at index " << result << endl;
        } else {
            cout << "Element " << target << " not found in array" << endl;
        }
    }
    
    return 0;
}

/*
Sample Output:
Sorted Array: 2 5 8 12 16 23 38 45 56 67 78 
Element 23 found at index 5
Element 67 found at index 9
Element 100 not found in array
Element 2 found at index 0
Element 78 found at index 10
*/
