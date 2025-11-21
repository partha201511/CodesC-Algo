#include <iostream>
#include <vector>
#include <queue>
#include <utility>
#include <limits>
#include <algorithm>
using namespace std;

// Function to reconstruct the path from source to node v
vector<int> getPath(int v, const vector<int>& parent) {
    vector<int> path;
    while (parent[v] != v) {
        path.push_back(v);
        v = parent[v];
    }
    path.push_back(v); // add the source
    reverse(path.begin(), path.end());
    return path;
}

int main() {
    int n, m;
    cout << "Enter number of nodes and edges: ";
    cin >> n >> m;

    // Adjacency list: adj[u] = list of (v, weight)
    vector<vector<pair<int, int>>> adj(n);

    cout << "Enter edges as: from to weight\n";
    for (int i = 0; i < m; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w}); // if undirected
    }

    int source;
    cout << "Enter source node: ";
    cin >> source;

    // Distance array (initially INF)
    vector<int> dist(n, numeric_limits<int>::max());
    dist[source] = 0;

    // Parent array to reconstruct path
    vector<int> parent(n);
    for (int i = 0; i < n; ++i) parent[i] = i;

    // Min-heap priority queue (dist, node)
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
    pq.push({0, source});

    while (!pq.empty()) {
        auto [currDist, u] = pq.top(); pq.pop();

        // Visit all neighbors
        for (auto& [v, weight] : adj[u]) {
            if (currDist + weight < dist[v]) {
                dist[v] = currDist + weight;
                parent[v] = u;  // Track how we got to v
                pq.push({dist[v], v});
            }
        }
    }

    // Output results
    cout << "\nShortest distances and paths from source " << source << ":\n";
    for (int v = 0; v < n; ++v) {
        cout << "Node " << v << ": Distance = " << dist[v] << ", Path = ";
        vector<int> path = getPath(v, parent);
        for (int node : path)
            cout << node << " ";
        cout << "\n";
    }

    return 0;
}
