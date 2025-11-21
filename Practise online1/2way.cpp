#include <bits/stdc++.h>
using namespace std;

// Function to merge two sorted halves of the array
void merge(int arr[], int low, int mid, int high) {
    int n1 = mid - low + 1;    // Size of left part
    int n2 = high - mid;       // Size of right part

    int left[n1], right[n2];   // Temporary arrays

    // Copy left part
    for (int i = 0; i < n1; i++)
        left[i] = arr[low + i];

    // Copy right part
    for (int i = 0; i < n2; i++)
        right[i] = arr[mid + 1 + i];

    int i = 0, j = 0, k = low;

    // Merge the two halves back into arr[]
    while (i < n1 && j < n2) {
        if (left[i] <= right[j]) {
            arr[k] = left[i];
            i++;
        } else {
            arr[k] = right[j];
            j++;
        }
        k++;
    }

    // Copy remaining elements of left[]
    while (i < n1) {
        arr[k] = left[i];
        i++;
        k++;
    }

    // Copy remaining elements of right[]
    while (j < n2) {
        arr[k] = right[j];
        j++;
        k++;
    }
}

// Recursive function for Merge Sort
void mergeSort(int arr[], int low, int high) {
    if (low < high) {
        int mid = low + (high - low) / 2;  // Find middle point

        mergeSort(arr, low, mid);          // Sort first half
        mergeSort(arr, mid + 1, high);     // Sort second half

        merge(arr, low, mid, high);        // Merge sorted halves
    }
}

// Function to print array
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
}

int main() {
    int arr[] = {38, 27, 43, 3, 9, 82, 10};
    int n = sizeof(arr) / sizeof(arr[0]);

    cout << "Original array: ";
    printArray(arr, n);

    mergeSort(arr, 0, n - 1);

    cout << "Sorted array: ";
    printArray(arr, n);

    return 0;
}
