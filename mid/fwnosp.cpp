#include <iostream>
#include <vector>
using namespace std;

#define BIG 9999  // Infinity substitute

void floydWarshall(vector<vector<int>>& dist,
                   vector<vector<int>>& next,
                   vector<vector<long long>>& ways) {
    int n = dist.size();

    // Initialize next matrix for path reconstruction
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            if (dist[i][j] != BIG && i != j) {
                next[i][j] = j;
                ways[i][j] = 1; // one direct path initially
            }
            if (i == j) {
                ways[i][j] = 1; // 1 trivial path from node to itself
            }
        }

    // Floyd-Warshall core logic
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {

                if (dist[i][k] == BIG || dist[k][j] == BIG) continue;

                int newDist = dist[i][k] + dist[k][j];

                if (newDist < dist[i][j]) {
                    dist[i][j] = newDist;
                    next[i][j] = next[i][k];
                    // shortest path updated, replace count
                    ways[i][j] = ways[i][k] * ways[k][j];
                }
                else if (newDist == dist[i][j]) {
                    // same shortest distance, so add more ways
                    if (ways[i][k] > 0 && ways[k][j] > 0)
                        ways[i][j] += ways[i][k] * ways[k][j];
                }
            }
        }
    }
}

void printPath(const vector<vector<int>>& next, int i, int j) {
    if (next[i][j] == -1) {
        cout << "No path from " << i << " to " << j << "\n";
        return;
    }
    cout << i;
    while (i != j) {
        i = next[i][j];
        cout << " -> " << i;
    }
    cout << "\n";
}

int main() {
    vector<vector<int>> graph = {
        {0,    3, BIG,   5},
        {2,    0, BIG,   4},
        {BIG,  1,   0, BIG},
        {BIG, BIG,   2,   0}
    };

    int n = graph.size();
    vector<vector<int>> next(n, vector<int>(n, -1));
    vector<vector<long long>> ways(n, vector<long long>(n, 0));

    floydWarshall(graph, next, ways);

    // Print distance matrix
    cout << "Distance matrix:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (graph[i][j] >= BIG)
                cout << "X ";
            else
                cout << graph[i][j] << " ";
        }
        cout << "\n";
    }

    // Print number of shortest paths
    cout << "\nNumber of shortest paths between nodes:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            cout << ways[i][j] << " ";
        cout << "\n";
    }

    // Example: show path
    cout << "\nExample path from 0 to 2:\n";
    printPath(next, 0, 2);
    cout << "Shortest distance = " << graph[0][2] << "\n";
    cout << "Number of shortest paths = " << ways[0][2] << "\n";

    return 0;
}
