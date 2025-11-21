#include <iostream>
using namespace std;

// Recursive function to sum array elements like binary search (divide and conquer)
int binarySum(int arr[], int low, int high) {
    // If only one element left
    if (low == high)
        return arr[low];

    // Find middle index
    int mid = low + (high - low) / 2;

    // Sum left part
    int leftSum = binarySum(arr, low, mid);

    // Sum right part
    int rightSum = binarySum(arr, mid + 1, high);

    // Return total
    return leftSum + rightSum;
}

int main() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    int arr[n];

    cout << "Enter " << n << " elements (only 0 or 1): ";
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
        if (arr[i] != 0 && arr[i] != 1) {
            cout << "Invalid input! Only 0 and 1 allowed." << endl;
            return 0;
        }
    }

    int totalSum = binarySum(arr, 0, n - 1);

    cout << "Sum of elements = " << totalSum << endl;

    return 0;
}
