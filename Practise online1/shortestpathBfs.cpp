#include <bits/stdc++.h>
using namespace std;

vector<int> bfsShortestDistance(vector<vector<int>>& adj, int n) {
    queue<int> q;
    vector<bool> visited(n, false);
    vector<int> distance(n, -1);  // -1 means unreachable

    int start = 0;    // Starting node
    q.push(start);
    visited[start] = true;
    distance[start] = 0;

    while (!q.empty()) {
        int node = q.front();
        q.pop();

        for (int i = 0; i < adj[node].size(); i++) {
            int neighbor = adj[node][i];
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                distance[neighbor] = distance[node] + 1;//f you are at node node with distance d, then the neighbor node is at distance d + 1.
                q.push(neighbor);
            }
        }
    }

    return distance;
}

int main() {
    int n, e;
    cout << "enter size: ";
    cin >> n;
    cout << "enter edges: ";
    cin >> e;

    vector<vector<int>> adj(n);

    cout << "enter edges:" << endl;
    for (int i = 0; i < e; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        // For undirected graph also add:
        // adj[v].push_back(u);
    }

    vector<int> dist = bfsShortestDistance(adj, n);

    cout << "Shortest distances from node 0:" << endl;
    for (int i = 0; i < n; i++) {
        cout << "Node " << i << ": " << dist[i] << "\n";
    }

    return 0;
}
