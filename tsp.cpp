#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;
int n;
int dist[20][20]; // distance matrix
int bestCost = INF;
vector<int> bestPath;

void tspBB(int curr, vector<bool> &visited, vector<int> &path, int cost, int count) {
    if (count == n && dist[curr][0] > 0) {

        int totalCost = cost + dist[curr][0];
        if (totalCost < bestCost) {
            bestCost = totalCost;
            bestPath = path;
            bestPath.push_back(0); // return to start
        }
        return;
    }

    for (int next = 0; next < n; next++) {
        if (!visited[next] && dist[curr][next] > 0) {
            int newCost = cost + dist[curr][next];


            if (newCost < bestCost) {
                visited[next] = true;
                path.push_back(next);

                tspBB(next, visited, path, newCost, count + 1);

                visited[next] = false;
                path.pop_back();
            }
        }
    }
}

int main() {
    cout << "Enter number of cities: ";
    cin >> n;

    cout << "Enter distance matrix:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> dist[i][j];
        }
    }

    vector<bool> visited(n, false);
    vector<int> path;

    visited[0] = true;
    path.push_back(0);

    tspBB(0, visited, path, 0, 1);

    cout << "Minimum cost: " << bestCost << "\nPath: ";
    for (int c : bestPath) {
        cout << c << " ";
    }
    cout << endl;

    return 0;
}
