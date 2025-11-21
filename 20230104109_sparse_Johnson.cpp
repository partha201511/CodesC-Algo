
#include <bits/stdc++.h>
#include <windows.h>
#include <psapi.h>
using namespace std;

#pragma comment(lib, "Psapi.lib")

#define CPU_POWER_WATTS 65.0
#define BD_EMISSION_FACTOR 0.62
const int INF = INT_MAX;

struct GraphEdge { int from, to, wt; };

// ---------- Sparse Graph ----------
vector<vector<pair<int,int>>> Sparse_Johnson(int nodes, int edges) {
    vector<vector<pair<int,int>>> adj(nodes);
    set<pair<int,int>> used;
    srand(time(0));
    while(edges--) {
        int f = rand()%nodes;
        int t = rand()%nodes;
        if(f==t || used.count({f,t})) continue;
        int w = rand()%100+1;
        adj[f].push_back({t,w});
        used.insert({f,t});
    }
    return adj;
}

// ---------- Johnson Algorithm ----------
void initSingleSource(int src, vector<int> &dist) {
    fill(dist.begin(), dist.end(), INF);
    dist[src]=0;
}

void relax(int u, int v, vector<int> &dist, int wt, priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> &pq) {
    if(dist[u]!=INF && dist[u]+wt < dist[v]) {
        dist[v] = dist[u]+wt;
        pq.push({dist[v], v});
    }
}

void dijkstra(vector<vector<pair<int,int>>> &graph, int src, vector<int> &dist) {
    int n = graph.size();
    dist.resize(n);
    initSingleSource(src, dist);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
    pq.push({0, src});
    while(!pq.empty()) {
        int u = pq.top().second;
        int d = pq.top().first;
        pq.pop();
        if(d>dist[u]) continue;
        for(auto &[v, wt] : graph[u])
            relax(u,v,dist,wt,pq);
    }
}

bool bellmanFord(int nodes, int src, vector<GraphEdge> &edges, vector<int> &h) {
    h.assign(nodes, INF);
    h[src]=0;
    for(int i=0;i<nodes-1;i++)
        for(auto &e: edges)
            if(h[e.from]!=INF && h[e.from]+e.wt < h[e.to])
                h[e.to] = h[e.from]+e.wt;
    for(auto &e: edges)
        if(h[e.from]!=INF && h[e.from]+e.wt < h[e.to]) return false;
    return true;
}

vector<vector<int>> johnsonSparse(vector<vector<pair<int,int>>> &graph) {
    int n = graph.size();
    vector<GraphEdge> edgeList;
    for(int u=0;u<n;u++)
        for(auto &[v,wt]:graph[u])
            edgeList.push_back({u,v,wt});

    int newNode = n;
    for(int i=0;i<n;i++) edgeList.push_back({newNode,i,0});

    vector<int> h;
    if(!bellmanFord(n+1,newNode,edgeList,h)) {
        cout<<"Negative cycle detected!\n";
        return {};
    }

    vector<vector<pair<int,int>>> reweighted(n);
    for(auto &e: edgeList) {
        if(e.from==newNode) continue;
        int nw = e.wt + h[e.from]-h[e.to];
        reweighted[e.from].push_back({e.to,nw});
    }

    vector<vector<int>> allDist(n);
    for(int src=0;src<n;src++) {
        vector<int> dist;
        dijkstra(reweighted, src, dist);
        for(int i=0;i<n;i++)
            if(dist[i]<INF)
                dist[i] = dist[i]-h[src]+h[i];
        allDist[src] = dist;
    }
    return allDist;
}

// ---------- Performance ----------
void measureJohnsonSparse(vector<vector<pair<int,int>>> &graph) {
    LARGE_INTEGER freq,start,end;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&start);

    auto res = johnsonSparse(graph);

    QueryPerformanceCounter(&end);
    double elapsed = (double)(end.QuadPart-start.QuadPart)/freq.QuadPart;
    double energy = CPU_POWER_WATTS*elapsed;
    double energy_kWh = energy/3.6e6;
    double co2 = energy_kWh*BD_EMISSION_FACTOR;

    PROCESS_MEMORY_COUNTERS_EX pmc;
    if(GetProcessMemoryInfo(GetCurrentProcess(), (PROCESS_MEMORY_COUNTERS*)&pmc, sizeof(pmc))) {
        SIZE_T mem = pmc.PeakWorkingSetSize;
        printf("Johnson Sparse Results:\n");
        printf("Time: %.6f s\n", elapsed);
        printf("Energy: %.2f J\n", energy);
        printf("Peak Memory: %zu KB\n", mem/1024);
        printf("CO2: %.8f kg\n\n", co2);
    }
}

int main() {
    int nodes = 50;
    auto sg = Sparse_Johnson(nodes, 125);
    measureJohnsonSparse(sg);
    return 0;
}
