#include <bits/stdc++.h>
#include <windows.h>
#include <psapi.h>
#include <stdio.h>
#pragma comment(lib, "Psapi.lib")

#define CPU_POWER_WATTS 65.0
#define BD_EMISSION_FACTOR 0.62

using namespace std;

struct Edge {
    int u, v, w;
    bool operator<(const Edge& other) const {
        return w < other.w;
    }
};

//Graph Generation
vector<Edge> SparseG(int nodes, int edges) {
    vector<Edge> edgeList;
    srand(time(0));
    set<pair<int,int>> used;

    while((int)edgeList.size() < edges) {
        int u = rand() % nodes;
        int v = rand() % nodes;
        if(u == v) continue;
        auto p = make_pair(min(u,v), max(u,v));
        if(used.count(p)) continue;
        int w = rand() % 100 + 1;
        edgeList.push_back({u,v,w});
        used.insert(p);
    }
    return edgeList;
}

vector<Edge> DenseG(int nodes) {
    vector<Edge> edgeList;
    for(int u=0; u<nodes; u++) {
        for(int v=u+1; v<nodes; v++) {
            int w = rand()%100 + 1;
            edgeList.push_back({u,v,w});
        }
    }
    return edgeList;
}

vector<vector<pair<int,int>>> eAdj(int nodes, vector<Edge>& edges) {
    vector<vector<pair<int,int>>> adj(nodes);
    for(int i = 0; i < edges.size(); i++) {
        int u = edges[i].u;
        int v = edges[i].v;
        int w = edges[i].w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }
    return adj;
}

//  Kruskal’s Algorithm
int Kruskal(int nodes, vector<Edge>& edges) {
    sort(edges.begin(), edges.end()); // sort by weight
    vector<int> parent(nodes);
    for(int i=0;i<nodes;i++) parent[i]=i;

    auto Find = [&](int x, auto&& FindRef) -> int {
        if(parent[x]==x) return x;
        return parent[x]=FindRef(parent[x], FindRef);
    };

    auto Union = [&](int x, int y) {
        x=Find(x, Find);
        y=Find(y, Find);
        if(x!=y) parent[y]=x;
    };

    int mstWeight=0;
    for(auto &e: edges) {
        if(Find(e.u, Find)!=Find(e.v, Find)) {
            Union(e.u, e.v);
            mstWeight += e.w;
        }
    }
    return mstWeight;
}

//  Prim’s Algorithm
int Prim(int nodes, vector<vector<pair<int,int>>>& adj) {
    vector<int> key(nodes, INT_MAX);
    vector<bool> inMST(nodes,false);
    key[0]=0;
    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<>> pq;
    pq.push({0,0});
    int mstWeight=0;

    while(!pq.empty()) {
        int u=pq.top().second; pq.pop();
        if(inMST[u]) continue;
        inMST[u]=true;
        mstWeight+=key[u];

        for(auto &edge: adj[u]) {
            int v=edge.first, w=edge.second;
            if(!inMST[v] && w<key[v]) {
                key[v]=w;
                pq.push({key[v],v});
            }
        }
    }
    return mstWeight;
}

//  Performance Measurement
void measureAlgorithm(string name, string gtype, int nodes, vector<Edge>& edges, bool isKruskal) {
    LARGE_INTEGER freq, start, end;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&start);

    int mstWeight=0;
    if(isKruskal)
        mstWeight = Kruskal(nodes, edges);
    else {
        auto adj = eAdj(nodes, edges);
        mstWeight = Prim(nodes, adj);
    }

    QueryPerformanceCounter(&end);
    double elapsed = (double)(end.QuadPart - start.QuadPart) / freq.QuadPart;
    double energy = CPU_POWER_WATTS * elapsed;
    double energy_kWh = energy / 3.6e6;
    double co2 = energy_kWh * BD_EMISSION_FACTOR;

    PROCESS_MEMORY_COUNTERS_EX pmc;
    SIZE_T peakMemUsed=0;
    if(GetProcessMemoryInfo(GetCurrentProcess(),(PROCESS_MEMORY_COUNTERS*)&pmc,sizeof(pmc))) {
        peakMemUsed = pmc.PeakWorkingSetSize/1024;
    }

    printf("--- %s on %s Graph ---\n", name.c_str(), gtype.c_str());
    printf("Execution time: %.6f seconds\n", elapsed);
    printf("Estimated energy consumption: %.6f Joules\n", energy);
    printf("Peak Memory Usage: %zu KB\n", peakMemUsed);
    printf("Estimated CO2 emissions (Bangladesh): %.12f kg\n", co2);
    printf("MST Weight: %d\n\n", mstWeight);
}


int main() {
    int nodes = 50;
    int edges = 150;
    auto sparseEdges = SparseG(nodes, edges);

    cout << "Sparse Graph (" << edges << " edges)\n";
    measureAlgorithm("Prim", "Sparse", nodes, sparseEdges, false);
    measureAlgorithm("Kruskal", "Sparse", nodes, sparseEdges, true);

    auto denseEdges = DenseG(nodes);
    cout << "Dense Graph (" << nodes*(nodes-1)/2 << " edges)\n";
    measureAlgorithm("Prim", "Dense", nodes, denseEdges, false);
    measureAlgorithm("Kruskal", "Dense", nodes, denseEdges, true);

    return 0;
}
