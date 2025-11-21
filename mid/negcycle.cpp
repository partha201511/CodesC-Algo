#include <iostream>
#include <vector>
#include <limits>
#include <algorithm>
using namespace std;

struct Edge { int u, v, w; };

bool bellmanFord(int n, int src, const vector<Edge>& edges,
                 vector<int>& dist, vector<int>& parent, int &cycleStart) {
    const int INF = numeric_limits<int>::max();
    dist.assign(n, INF);
    parent.assign(n, -1);
    dist[src] = 0;

    // Relax edges n-1 times
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < (int)edges.size(); j++) {
            int u = edges[j].u;
            int v = edges[j].v;
            int w = edges[j].w;
            if (dist[u] != INF && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
            }
        }
    }

    // Check for negative cycle (one more iteration)
    cycleStart = -1;
    for (int j = 0; j < (int)edges.size(); j++) {
        int u = edges[j].u;
        int v = edges[j].v;
        int w = edges[j].w;
        if (dist[u] != INF && dist[u] + w < dist[v]) {
            parent[v] = u;
            cycleStart = v;
            break;
        }
    }

    return (cycleStart != -1); // returns true if negative cycle exists
}

void printNegativeCycle(int cycleStart, const vector<int>& parent) {
    int n = parent.size();
    int v = cycleStart;

    // Move n times to ensure we are inside the cycle
    for (int i = 0; i < n; i++) {
        v = parent[v];
    }

    // Now collect the cycle
    vector<int> cycle;
    int cur = v;
    while (true) {
        cycle.push_back(cur);
        cur = parent[cur];
        if (cur == v && cycle.size() > 1) break;
    }
    reverse(cycle.begin(), cycle.end());

    cout << "Negative weight cycle detected: ";
    for (int i = 0; i < (int)cycle.size(); i++) {
        cout << cycle[i] << " ";
    }
    cout << "\n";
}

int main() {
    int n, m, src;
    cout << "Nodes & edges: ";
    cin >> n >> m;

    vector<Edge> edges(m);
    cout << "Enter edges (u v w):\n";
    for (int i = 0; i < m; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }
    cout << "Source: "; 
    cin >> src;

    vector<int> dist, parent;
    int cycleStart;
    bool hasCycle = bellmanFord(n, src, edges, dist, parent, cycleStart);

    if (hasCycle) {
        printNegativeCycle(cycleStart, parent);
    } else {
        cout << "\nNo negative cycle. Shortest distances:\n";
        for (int i = 0; i < n; i++) {
            cout << "Node " << i << ": ";
            if (dist[i] == numeric_limits<int>::max())
                cout << "Unreachable\n";
            else
                cout << dist[i] << "\n";
        }
    }
}
