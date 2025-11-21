#include <bits/stdc++.h>
using namespace std;

const int INF = 1000000000;
int V, E;
vector<int> U, VV, W;
vector<vector<pair<int,int>>> adj;

bool bellmanFord(vector<int>& h) {
    h.assign(V+1, 0);
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < (int)U.size(); j++) {
            int u = U[j], v = VV[j], w = W[j];
            if (h[u] + w < h[v]) h[v] = h[u] + w;
        }
    }
    for (int j = 0; j < (int)U.size(); j++) {
        if (h[U[j]] + W[j] < h[VV[j]]) return false;
    }
    return true;
}

vector<int> dijkstra(int s) {
    vector<int> dist(V, INF);
    dist[s] = 0;
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    pq.push({0, s});
    while (!pq.empty()) {
        int d = pq.top().first, u = pq.top().second;
        pq.pop();
        if (d > dist[u]) continue;
        for (int i = 0; i < (int)adj[u].size(); i++) {
            int v = adj[u][i].first, w = adj[u][i].second;
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}

int main() {
    cin >> V >> E;
   
    for (int i = 0; i < E; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        U.push_back(u);
        VV.push_back(v);
        W.push_back(w);
    }
   
    for (int i = 0; i < V; i++) {
        U.push_back(V);
        VV.push_back(i);
        W.push_back(0);
    }
    vector<int> h;
    if (!bellmanFord(h)) {
        cout << "Negative cycle\n";
        return 0;
    }
    adj.assign(V, vector<pair<int,int>>());
    for (int i = 0; i < (int)U.size(); i++) {
        if (U[i] == V) continue;
        int nw = W[i] + h[U[i]] - h[VV[i]];
        adj[U[i]].push_back({VV[i], nw});
    }
    for (int i = 0; i < V; i++) {
        vector<int> dist = dijkstra(i);
        for (int j = 0; j < V; j++) {
            if (dist[j] == INF) cout << "INF ";
            else cout << dist[j] - h[i] + h[j] << " ";
        }
        cout << "\n";
    }
}
