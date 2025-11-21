#include <bits/stdc++.h>
#include <windows.h>
#include <psapi.h>
#include <stdio.h>
#pragma comment(lib, "Psapi.lib")

#define CPU_POWER_WATTS 65.0
#define BD_EMISSION_FACTOR 0.62

using namespace std;
const int INF = INT_MAX;

struct Edge {
    int u, v, weight;
};

// ---------- Graph Generation ----------
vector<vector<pair<int,int>>> generateSparseGraph(int nodes, int edges) {
    vector<vector<pair<int,int>>> adj(nodes);
    set<pair<int,int>> used;
    srand(time(0));
    while (edges--) {
        int u = rand() % nodes;
        int v = rand() % nodes;
        if (u == v || used.count({u,v})) continue;
        int w = rand() % 100 + 1;
        adj[u].push_back({v, w});
        used.insert({u,v});
    }
    return adj;
}

vector<vector<pair<int,int>>> generateDenseGraph(int nodes) {
    vector<vector<pair<int,int>>> adj(nodes);
    srand(time(0));
    for(int u = 0; u < nodes; u++) {
        for(int v = 0; v < nodes; v++) {
            if(u == v) continue;
            int w = rand() % 100 + 1;
            adj[u].push_back({v, w});
        }
    }
    return adj;
}

// ---------- Johnson's Algorithm (Your Code) ----------
void initializeSingleSource(int src, vector<int>& dist, vector<int>& prev) {
    for (int i = 0; i < dist.size(); i++) {
        dist[i] = INF;
        prev[i] = -1;
    }
    dist[src] = 0;
}

void Relax(int u, int v, vector<int>& dist, vector<int>& prev, int weight,
           priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>>& pq) {
    if (dist[u] + weight < dist[v]) {
        dist[v] = dist[u] + weight;
        prev[v] = u;
        pq.push({dist[v], v});
    }
}

void Dijkstra(vector<vector<pair<int, int>>>& graph, int src, vector<int>& dist, vector<int>& prev) {
    int n = graph.size();
    dist.resize(n);
    prev.resize(n);
    initializeSingleSource(src, dist, prev);

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
    pq.push({0, src});

    while (!pq.empty()) {
        int u = pq.top().second;
        int current_dist = pq.top().first;
        pq.pop();

        if (current_dist > dist[u])
            continue;

        for (auto &[v, weight] : graph[u]) {
            Relax(u, v, dist, prev, weight, pq);
        }
    }
}

void PrintPaths(int src, vector<int>& dist, vector<int>& prev) {
    int n = dist.size();
    for (int i = 0; i < n; i++) {
        cout << "Distance from " << src << " to " << i << ": ";
        if (dist[i] == INF)
            cout << "INF\n";
        else
            cout << dist[i] << "\n";
    }
}

bool BellmanFord(int nodes, int src, vector<Edge>& edgeList, vector<int>& h) {
    h.assign(nodes, INF);
    h[src] = 0;

    for (int i = 0; i < nodes - 1; i++) {
        for (auto& edge : edgeList) {
            if (h[edge.u] != INF && h[edge.u] + edge.weight < h[edge.v]) {
                h[edge.v] = h[edge.u] + edge.weight;
            }
        }
    }

    for (auto& edge : edgeList) {
        if (h[edge.u] != INF && h[edge.u] + edge.weight < h[edge.v]) {
            return false;
        }
    }

    return true;
}

vector<vector<int>> JohnsonAlgorithm(vector<vector<pair<int,int>>>& graph) {
    int nodes = graph.size();
    vector<Edge> edgeList;
    for(int u = 0; u < nodes; u++)
        for(auto &[v,w] : graph[u])
            edgeList.push_back({u,v,w});

    int newNode = nodes;
    for(int i = 0; i < nodes; i++)
        edgeList.push_back({newNode, i, 0});

    vector<int> h;
    if(!BellmanFord(nodes+1, newNode, edgeList, h)) {
        cout << "Graph contains a negative weight cycle.\n";
        return {};
    }

    vector<vector<pair<int,int>>> reweightedGraph(nodes);
    for(auto &edge : edgeList) {
        if(edge.u == newNode) continue;
        int newWeight = edge.weight + h[edge.u] - h[edge.v];
        reweightedGraph[edge.u].push_back({edge.v, newWeight});
    }

    vector<vector<int>> allDist(nodes);
    for(int src = 0; src < nodes; src++) {
        vector<int> dist, prev;
        Dijkstra(reweightedGraph, src, dist, prev);

        for(int i = 0; i < nodes; i++)
            if(dist[i] < INF)
                dist[i] = dist[i] - h[src] + h[i];

        allDist[src] = dist;
    }

    return allDist;
}

// ---------- Floyd-Warshall ----------
vector<vector<int>> FloydWarshall(vector<vector<pair<int,int>>> &adj) {
    int n = adj.size();
    vector<vector<int>> dist(n, vector<int>(n, INF));
    for(int i = 0; i < n; i++) dist[i][i] = 0;
    for(int u = 0; u < n; u++)
        for(auto &[v,w] : adj[u])
            dist[u][v] = w;

    for(int k = 0; k < n; k++)
        for(int i = 0; i < n; i++)
            if(dist[i][k] != INF)
                for(int j = 0; j < n; j++)
                    if(dist[k][j] != INF && dist[i][k]+dist[k][j] < dist[i][j])
                        dist[i][j] = dist[i][k]+dist[k][j];

    return dist;
}

// ---------- Performance Measurement ----------
void measureAlgorithm(string name, vector<vector<pair<int,int>>> &graph, bool isJohnson) {
    LARGE_INTEGER freq, start, end;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&start);

    if(isJohnson)
        auto result = JohnsonAlgorithm(graph);
    else
        auto result = FloydWarshall(graph);

    QueryPerformanceCounter(&end);
    double elapsed = (double)(end.QuadPart - start.QuadPart) / freq.QuadPart;
    double energy = CPU_POWER_WATTS * elapsed;
    double energy_kWh = energy / 3.6e6;
    double co2 = energy_kWh * BD_EMISSION_FACTOR;

    PROCESS_MEMORY_COUNTERS_EX pmc;
    if(GetProcessMemoryInfo(GetCurrentProcess(), (PROCESS_MEMORY_COUNTERS*)&pmc, sizeof(pmc))) {
        SIZE_T peakMemUsed = pmc.PeakWorkingSetSize;
        printf("%s Algorithm:\n", name.c_str());
        printf("Execution time: %.6f seconds\n", elapsed);
        printf("Estimated energy consumption: %.2f Joules\n", energy);
        printf("Peak Memory Usage: %zu KB\n", peakMemUsed / 1024);
        printf("Estimated CO2 emissions (Bangladesh): %.8f kg\n\n", co2);
    }
}

// ---------- Main ----------
int main() {
    int nodes = 50;

    cout << "--- Sparse Graph ---\n";
    auto sparseGraph = generateSparseGraph(nodes, 125);
    measureAlgorithm("Johnson", sparseGraph, true);
    measureAlgorithm("Floyd-Warshall", sparseGraph, false);

    cout << "--- Dense Graph ---\n";
    auto denseGraph = generateDenseGraph(nodes);
    measureAlgorithm("Johnson", denseGraph, true);
    measureAlgorithm("Floyd-Warshall", denseGraph, false);

    return 0;
}
