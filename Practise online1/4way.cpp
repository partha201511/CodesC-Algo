#include <bits/stdc++.h>
using namespace std;

// Function to merge four sorted parts into one
void mergeFourParts(int arr[], int low, int mid1, int mid2, int mid3, int high) {
    int n1 = mid1 - low + 1;
    int n2 = mid2 - mid1;
    int n3 = mid3 - mid2;
    int n4 = high - mid3;

    vector<int> part1(n1), part2(n2), part3(n3), part4(n4);

    // Copy data to temporary arrays
    for (int i = 0; i < n1; i++) part1[i] = arr[low + i];
    for (int i = 0; i < n2; i++) part2[i] = arr[mid1 + 1 + i];
    for (int i = 0; i < n3; i++) part3[i] = arr[mid2 + 1 + i];
    for (int i = 0; i < n4; i++) part4[i] = arr[mid3 + 1 + i];

    int i = 0, j = 0, k = 0, l = 0, index = low;

    // Merge all 4 parts
    while (i < n1 || j < n2 || k < n3 || l < n4) {
        int val1 = (i < n1) ? part1[i] : INT_MAX;
        int val2 = (j < n2) ? part2[j] : INT_MAX;
        int val3 = (k < n3) ? part3[k] : INT_MAX;
        int val4 = (l < n4) ? part4[l] : INT_MAX;

        if (val1 <= val2 && val1 <= val3 && val1 <= val4)
            arr[index++] = part1[i++];
        else if (val2 <= val1 && val2 <= val3 && val2 <= val4)
            arr[index++] = part2[j++];
        else if (val3 <= val1 && val3 <= val2 && val3 <= val4)
            arr[index++] = part3[k++];
        else
            arr[index++] = part4[l++];
    }
}

// Recursive 4-way merge sort function
void fourWayMergeSort(int arr[], int low, int high) {
    if (low >= high)
        return;

    int size = high - low + 1;
    int mid1 = low + size / 4;
    int mid2 = low + size / 2;
    int mid3 = low + 3 * size / 4;

    // Recursively sort 4 parts
    fourWayMergeSort(arr, low, mid1);
    fourWayMergeSort(arr, mid1 + 1, mid2);
    fourWayMergeSort(arr, mid2 + 1, mid3);
    fourWayMergeSort(arr, mid3 + 1, high);

    // Merge the 4 sorted parts
    mergeFourParts(arr, low, mid1, mid2, mid3, high);
}

int main() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    int arr[n];
    cout << "Enter array elements: ";
    for (int i = 0; i < n; i++)
        cin >> arr[i];

    fourWayMergeSort(arr, 0, n - 1);

    cout << "Sorted array: ";
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;

    return 0;
}
