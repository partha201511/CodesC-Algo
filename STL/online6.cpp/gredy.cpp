#include <iostream>
#include <algorithm>
using namespace std;

struct Activity {
    int start, finish;
};

// Comparison function for sorting by finish time
bool cmp(Activity a, Activity b) {
    return a.finish < b.finish;
}

int main() {
    int n;
    cout << "Enter number of activities: ";
    cin >> n;

    Activity arr[100]; // assuming max 100 activities

    cout << "Enter start and finish times:\n";
    for (int i = 0; i < n; i++) {
        cin >> arr[i].start >> arr[i].finish;
    }

    // Sort activities by finish time
    sort(arr, arr + n, cmp);

    cout << "Selected activities (start, finish):\n";

    // First activity always selected
    int lastFinish = arr[0].finish;
    cout << arr[0].start << " " << arr[0].finish << "\n";

    // Iterate and pick activities
    for (int i = 1; i < n; i++) {
        if (arr[i].start >= lastFinish) {
            cout << arr[i].start << " " << arr[i].finish << "\n";
            lastFinish = arr[i].finish;
        }
    }

    return 0;
}
