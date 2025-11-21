#include <iostream>
#include <vector>
using namespace std;

#define BIG 9999  // A large value to represent "infinity"

void floydWarshall(vector<vector<int>>& dist, vector<vector<int>>& next) {
    int n = dist.size();

    // Initialize next matrix
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (dist[i][j] != BIG && i != j)
                next[i][j] = j;

    // Floyd-Warshall logic
    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (dist[i][k] != BIG && dist[k][j] != BIG &&
                    dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                    next[i][j] = next[i][k];
                }
}

void printPath(const vector<vector<int>>& next, int i, int j) {
    if (next[i][j] == -1) {
        cout << "No path from " << i << " to " << j << endl;
        return;
    }
    cout << i << " ";
    while (i != j) {
        i = next[i][j];
        cout << i << " ";
    }
    cout << endl;
}

int main() {
  //  int BIG = 9999;
    vector<vector<int>> graph = {
        {0,    3, BIG,   5},
        {2,    0, BIG,   4},
        {BIG,  1,   0, BIG},
        {BIG, BIG,   2,   0}
    };

    int n = graph.size();
    vector<vector<int>> next(n, vector<int>(n, -1));

    floydWarshall(graph, next);

    // Output distances (just as numbers, no INF or string)
    cout << "Distance matrix:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (graph[i][j] >= 9999)
                cout << "X ";
            else
                cout << graph[i][j] << " ";
        }
        cout << endl;
    }

    // Example path
    cout << "\nPath from 0 to 2:\n";
    printPath(next, 0, 2);

    return 0;
}
