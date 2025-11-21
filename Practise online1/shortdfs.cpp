#include <iostream>
#include <vector>
using namespace std;

void dfs(int start, int current, int depth, vector<vector<int>>& adj, vector<vector<int>>& dist, vector<bool>& visited) {
    if (dist[start][current] == -1 || depth < dist[start][current]) {
        dist[start][current] = depth;
    }

    visited[current] = true;

    for (int i = 0; i < (int)adj[current].size(); i++) {
        int neighbor = adj[current][i];
        if (!visited[neighbor]) {
            dfs(start, neighbor, depth + 1, adj, dist, visited);
        }
    }

    visited[current] = false;  // backtrack
}

void printDistanceMatrix(vector<vector<int>>& dist) {
    int n = dist.size();
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (dist[i][j] == -1)
                cout << "INF ";
            else
                cout << dist[i][j] << " ";
        }
        cout << "\n";
    }
}

int main() {
    int n, m;
    cin >> n >> m;

    vector<vector<int>> adj(n);

    for (int i = 0; i < m; i++) {
        int u, v; 
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);  // undirected graph
    }

    vector<vector<int>> dist(n, vector<int>(n, -1));

    for (int i = 0; i < n; i++) {
        vector<bool> visited(n, false);
        dfs(i, i, 0, adj, dist, visited);
    }

    printDistanceMatrix(dist);

    return 0;
}
