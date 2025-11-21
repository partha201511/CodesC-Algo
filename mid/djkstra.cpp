#include <iostream>
#include <vector>
#include <queue>
#include <utility>
using namespace std;

const int INF = 1e9; // Infinity value

void dijkstra(int source, int V, vector<vector<pair<int, int>>>& adj) {
    vector<int> dist(V, INF);     // distance array
    dist[source] = 0;             // distance to source = 0

    // Min-heap: stores (distance, node)
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
    pq.push({0, source}); // start from source

    while (!pq.empty()) {
        int currDist = pq.top().first;  // smallest distance
        int u = pq.top().second;        // node with smallest distance
        pq.pop();                       // remove it from heap

        // Explore all neighbors of u
        for (int i = 0; i < adj[u].size(); i++) {
            int v = adj[u][i].first;    // neighbor node
            int weight = adj[u][i].second; // edge weight

            // Relaxation step: check if new distance is shorter
            if (currDist + weight < dist[v]) {
                dist[v] = currDist + weight;
                pq.push({dist[v], v}); // push updated distance into heap
            }
        }
    }

    // Print shortest distances
    cout << "Vertex\tDistance from Source\n";
    for (int i = 0; i < V; ++i) {
        cout << i << "\t" << dist[i] << "\n";
    }
}

int main() {
    int V, E;
    cout << "Enter number of vertices: ";
    cin >> V;

    cout << "Enter number of edges: ";
    cin >> E;

    vector<vector<pair<int, int>>> adj(V); // adjacency list

    cout << "Enter edges in format: u v weight\n";
    for (int i = 0; i < E; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        // For undirected graph, also add reverse edge:
        // adj[v].push_back({u, w});
    }

    int source;
    cout << "Enter source vertex: ";
    cin >> source;

    dijkstra(source, V, adj);

    return 0;
}
