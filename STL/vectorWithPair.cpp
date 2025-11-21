#include<bits/stdc++.h>
using namespace std;

int main() {
    vector<vector<int>> v = {{1, 2, 3}, {4, 5}};
    pair<int, pair<string, vector<vector<int>> >> p1 = make_pair(50, make_pair("AUST", v));

    cout << p1.first << endl;
    cout << p1.second.first << endl;
    // Printing the 2D vector
    for (auto& row : p1.second.second) {
        for (auto val : row) {
            cout << val << " ";          // all print
        }
        cout << endl;
    }

    for (auto val : p1.second.second[1]) {

        cout << val << " ";               //only print second.second at 2nd index

    }
    cout << endl;

    // Fix parentheses in p2
    pair<int, pair<string, vector<vector<int>>>> p2 = make_pair(50, make_pair("AUST", vector<vector<int>>{{6, 7, 8}, {9, 10}}));

    for (auto& row : p2.second.second) {
        for (auto val : row) {
            cout << val << " ";
        }
        cout << endl;
    }


    return 0;
}

