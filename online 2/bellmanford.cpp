#include <iostream>
#include <vector>
#include <limits>
#include <algorithm>
using namespace std;

struct Edge { int u, v, w; };

vector<int> getPath(int v, const vector<int>& parent) {
    vector<int> path;
    if (parent[v] == -1) return path;
    while (v != parent[v]) { path.push_back(v); v = parent[v]; }
    path.push_back(v);
    reverse(path.begin(), path.end());
    return path;
}

void bellmanFord(int n, int src, const vector<Edge>& edges,
                 vector<int>& dist, vector<int>& parent) {
    const int INF = numeric_limits<int>::max();
    dist.assign(n, INF); parent.assign(n, -1);
    dist[src] = 0; parent[src] = src;

    for (int i = 0; i < n - 1; i++)
        for (auto &e : edges)
            if (dist[e.u] != INF && dist[e.u] + e.w < dist[e.v])
                dist[e.v] = dist[e.u] + e.w, parent[e.v] = e.u;
}

bool hasNegativeCycle(const vector<Edge>& edges, const vector<int>& dist) {
    for (auto &e : edges)
        if (dist[e.u] != numeric_limits<int>::max() && dist[e.u] + e.w < dist[e.v])
            return true;
    return false;
}

void printResults(int n, int src, const vector<int>& dist, const vector<int>& parent) {
    cout << "\nShortest distances & paths from " << src << ":\n";
    for (int v = 0; v < n; v++) {
        cout << "Node " << v << ": ";
        if (dist[v] == numeric_limits<int>::max()) { cout << "Unreachable\n"; continue; }
        cout << "Dist=" << dist[v] << ", Path=";
        for (int x : getPath(v, parent)) cout << x << " ";
        cout << "\n";
    }
}

int main() {
    int n, m, src;
    cout << "Nodes & edges: ";
    cin >> n >> m;

    vector<Edge> edges(m);
    cout << "Enter edges (u v w):\n";
    for (auto &e : edges) cin >> e.u >> e.v >> e.w;
    cout << "Source: "; cin >> src;

    vector<int> dist, parent;
    bellmanFord(n, src, edges, dist, parent);

    if (hasNegativeCycle(edges, dist))
        cout << "Graph has a negative weight cycle!\n";
    else
        printResults(n, src, dist, parent);
}
