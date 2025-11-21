#include <bits/stdc++.h>
using namespace std;

// ---------- DFS Function for Topological Sort ----------
void dfs(int node, vector<vector<pair<int, int>>>& adj, vector<bool>& visited, vector<int>& topoOrder) {
    visited[node] = true;
    for (int i = 0; i < adj[node].size(); i++) {
        int next = adj[node][i].first;
        if (!visited[next]) {
            dfs(next, adj, visited, topoOrder);
        }
    }
    topoOrder.insert(topoOrder.begin(), node); // insert at front
}

// ---------- DAG Shortest Path ----------
void shortestPathDAG(int n, vector<vector<pair<int, int>>>& adj, int src) {
    vector<bool> visited(n, false);
    vector<int> topoOrder;

    // Step 1: Topological Sort
    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            dfs(i, adj, visited, topoOrder);
        }
    }

    // Step 2: Distance array with -1 = unvisited/unreachable
    vector<int> dist(n, -1);
    dist[src] = 0;  // Distance from source to itself is 0

    // Step 3: Relax edges in topological order
    for (int i = 0; i < topoOrder.size(); i++) {
        int u = topoOrder[i];
        if (dist[u] != -1) {
            for (int j = 0; j < adj[u].size(); j++) {
                int v = adj[u][j].first;
                int weight = adj[u][j].second;

                if (dist[v] == -1 || dist[v] > dist[u] + weight) {
                    dist[v] = dist[u] + weight;
                }
            }
        }
    }

    // Step 4: Output distances
    cout << "Shortest distances from source " << src << ":\n";
    for (int i = 0; i < n; i++) {
        if (dist[i] == -1)
            cout << i << ": INF\n";
        else
            cout << i << ": " << dist[i] << "\n";
    }
}

// ---------- MAIN FUNCTION ----------
int main() {
    int n, m;
    cout << "Enter number of nodes and edges: ";
    cin >> n >> m;

    vector<vector<pair<int, int>>> adj(n);

    cout << "Enter " << m << " edges in format (u v weight):\n";
    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
    }

    int src;
    cout << "Enter source node: ";
    cin >> src;

    shortestPathDAG(n, adj, src);
    return 0;
}
