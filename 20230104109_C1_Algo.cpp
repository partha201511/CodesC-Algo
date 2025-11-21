
#include <bits/stdc++.h>
#include <windows.h>
#include <psapi.h>
using namespace std;

#pragma comment(lib, "Psapi.lib")

#define CPU_POWER_WATTS 65.0
#define BD_EMISSION_FACTOR 0.62
const int INF = INT_MAX;

// -------------------- DENSE GRAPH (FLOYD) --------------------
vector<vector<pair<int,int>>> Dense_F(int n) {
    vector<vector<pair<int,int>>> adjacency(n);
    srand(time(0));
    for(int i=0; i<n; i++) {
        for(int j=0; j<n; j++) {
            if(i==j) continue;
            int wt = rand()%100 + 1;
            adjacency[i].push_back({j, wt});
        }
    }
    return adjacency;
}

vector<vector<int>> floydDense(vector<vector<pair<int,int>>> &graph) {
    int n = graph.size();
    vector<vector<int>> dist(n, vector<int>(n, INF));
    for(int i=0;i<n;i++) dist[i][i]=0;
    for(int u=0; u<n; u++)
        for(int i=0; i<graph[u].size(); i++) {
            int v = graph[u][i].first;
            int wt = graph[u][i].second;
            dist[u][v] = wt;
        }

    for(int k=0;k<n;k++)
        for(int i=0;i<n;i++)
            if(dist[i][k]!=INF)
                for(int j=0;j<n;j++)
                    if(dist[k][j]!=INF && dist[i][k]+dist[k][j]<dist[i][j])
                        dist[i][j] = dist[i][k]+dist[k][j];
    return dist;
}

void measureFloydDenseGraph(vector<vector<pair<int,int>>> &graph) {
    LARGE_INTEGER freq, start, end;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&start);

    auto result = floydDense(graph);

    QueryPerformanceCounter(&end);
    double elapsed = (double)(end.QuadPart - start.QuadPart)/freq.QuadPart;
    double energy = CPU_POWER_WATTS*elapsed;
    double energy_kWh = energy/3.6e6;
    double co2 = energy_kWh*BD_EMISSION_FACTOR;

    PROCESS_MEMORY_COUNTERS_EX pmc;
    if(GetProcessMemoryInfo(GetCurrentProcess(), (PROCESS_MEMORY_COUNTERS*)&pmc, sizeof(pmc))) {
        SIZE_T peakMem = pmc.PeakWorkingSetSize;
        printf("FW Dense Results:\n");
        printf("Execution time: %.6f s\n", elapsed);
        printf("Estimated energy: %.2f J\n", energy);
        printf("Peak Memory: %zu KB\n", peakMem/1024);
        printf("Estimated CO2: %.8f kg\n\n", co2);
    }
}

void mainDenseFW() {
    int nodes = 50;
    auto dg = Dense_F(nodes);
    measureFloydDenseGraph(dg);
}

// -------------------- SPARSE GRAPH (FLOYD) --------------------
vector<vector<pair<int,int>>> createSparseGraph(int n, int numE) {
    vector<vector<pair<int,int>>> adjacency(n);
    set<pair<int,int>> usedEdges;
    srand(time(0));
    while(numE--) {
        int i= rand() % n;
        int j= rand() % n;
        if(i == j|| usedEdges.count({i,j})) continue;
        int wt = rand() % 100 + 1;
        adjacency[i].push_back({j, wt});
        usedEdges.insert({i,j});
    }
    return adjacency;
}

vector<vector<int>> floydSparse(vector<vector<pair<int,int>>> &graph) {
    int n = graph.size();
    vector<vector<int>> distanceMatrix(n, vector<int>(n, INF));
    for(int i=0;i<n;i++) distanceMatrix[i][i]=0;
    for(int u=0; u<n; u++)
        for(auto &[v,wt] : graph[u])
            distanceMatrix[u][v] = wt;

    for(int k=0;k<n;k++)
        for(int i=0;i<n;i++)
            if(distanceMatrix[i][k] != INF)
                for(int j=0;j<n;j++)
                    if(distanceMatrix[k][j] != INF && distanceMatrix[i][k]+distanceMatrix[k][j] < distanceMatrix[i][j])
                        distanceMatrix[i][j] = distanceMatrix[i][k]+distanceMatrix[k][j];
    return distanceMatrix;
}

void measureFloydSparseGraph(vector<vector<pair<int,int>>> &graph) {
    LARGE_INTEGER freq, start, end;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&start);

    auto result = floydSparse(graph);

    QueryPerformanceCounter(&end);
    double elapsed = (double)(end.QuadPart - start.QuadPart)/freq.QuadPart;
    double energy = CPU_POWER_WATTS*elapsed;
    double energy_kWh = energy/3.6e6;
    double co2 = energy_kWh*BD_EMISSION_FACTOR;

    PROCESS_MEMORY_COUNTERS_EX pmc;
    if(GetProcessMemoryInfo(GetCurrentProcess(), (PROCESS_MEMORY_COUNTERS*)&pmc, sizeof(pmc))) {
        SIZE_T peakMem = pmc.PeakWorkingSetSize;
        printf("Floyd-Warshall Sparse Results:\n");
        printf("Execution time: %.6f s\n", elapsed);
        printf("Estimated energy: %.2f J\n", energy);
        printf("Peak Memory: %zu KB\n", peakMem/1024);
        printf("Estimated CO2: %.8f kg\n\n", co2);
    }
}

void mainSparseFW() {
    int nodes = 50;
    auto sg = createSparseGraph(nodes, 125);
    measureFloydSparseGraph(sg);
}

// -------------------- DENSE GRAPH (JOHNSON) --------------------
struct GraphEdgeD { int src, dest, w; };

vector<vector<pair<int,int>>> Dense_J(int n) {
    vector<vector<pair<int,int>>> adj(n);
    srand(time(0));
    for(int i=0; i<n; i++)
        for(int j=0; j<n; j++) {
            if(i==j) continue;
            int wt = rand()%100+1;
            adj[i].push_back({j, wt});
        }
    return adj;
}

void initSrc(int s, vector<int> &dist) {
    fill(dist.begin(), dist.end(), INF);
    dist[s]=0;
}
void relaxEdge(int u,int v,vector<int> &dist,int w, priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> &pq) {
    if(dist[u]!=INF && dist[u]+w<dist[v]) {
        dist[v]=dist[u]+w;
        pq.push({dist[v],v});
    }
}
void dj_Dense(vector<vector<pair<int,int>>> &graph,int s, vector<int> &dist) {
    int n=graph.size();
    dist.resize(n);
    initSrc(s,dist);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
    pq.push({0,s});
    while(!pq.empty()) {
        int u=pq.top().second;
        int d=pq.top().first;
        pq.pop();
        if(d>dist[u]) continue;
        for (int i=0;i<graph[u].size();i++) {
            int v = graph[u][i].first;
            int w = graph[u][i].second;
            relaxEdge(u, v, dist, w, pq);
        }
    }
}
bool bell_Dense(int n,int s, vector<GraphEdgeD> &edges, vector<int> &h) {
    h.assign(n,INF);
    h[s]=0;
    for(int i=0;i<n-1;i++)
        for(int j=0;j<edges.size();j++) {
            GraphEdgeD &e = edges[j];
            if(h[e.src]!=INF && h[e.src]+e.w< h[e.dest])
                h[e.dest] = h[e.src]+e.w;
        }
    for(int j=0;j<edges.size();j++) {
        GraphEdgeD &e = edges[j];
        if(h[e.src]!=INF && h[e.src]+e.w<h[e.dest]) return false;
    }
    return true;
}
vector<vector<int>> johnsonDense(vector<vector<pair<int,int>>> &graph) {
    int n=graph.size();
    vector<GraphEdgeD> edges;
    for(int u=0;u<n;u++)
        for(int i=0;i<graph[u].size();i++)
            edges.push_back({u, graph[u][i].first, graph[u][i].second});

    int newNode=n;
    for(int i=0;i<n;i++) edges.push_back({newNode,i,0});
    vector<int> h;
    if(!bell_Dense(n+1,newNode,edges,h)) {
        cout<<"Neg cycle!\n";
        return {};
    }
    vector<vector<pair<int,int>>> reW(n);
    for(int i=0;i<edges.size();i++) {
        GraphEdgeD e=edges[i];
        if(e.src==newNode) continue;
        int nw=e.w+h[e.src]-h[e.dest];
        reW[e.src].push_back({e.dest,nw});
    }
    vector<vector<int>> allDist(n);
    for(int src=0;src<n;src++) {
        vector<int> dist;
        dj_Dense(reW,src,dist);
        for(int i=0;i<n;i++) if(dist[i]<INF) dist[i]=dist[i]-h[src]+h[i];
        allDist[src]=dist;
    }
    return allDist;
}

void measureJohnsonDense(vector<vector<pair<int,int>>> &graph) {
    LARGE_INTEGER f,s,e;
    QueryPerformanceFrequency(&f);
    QueryPerformanceCounter(&s);
    auto res=johnsonDense(graph);
    QueryPerformanceCounter(&e);
    double elapsed=(double)(e.QuadPart-s.QuadPart)/f.QuadPart;
    double energy=CPU_POWER_WATTS*elapsed, energy_kWh=energy/3.6e6, co2=energy_kWh*BD_EMISSION_FACTOR;
    PROCESS_MEMORY_COUNTERS_EX pmc;
    if(GetProcessMemoryInfo(GetCurrentProcess(),(PROCESS_MEMORY_COUNTERS*)&pmc,sizeof(pmc))) {
        SIZE_T mem=pmc.PeakWorkingSetSize;
        printf("Johnson Dense Results:\nTime: %.6f s\nEnergy: %.2f J\nPeak Memory: %zu KB\nCO2: %.8f kg\n\n", elapsed, energy, mem/1024, co2);
    }
}

void mainDenseJohnson() {
    int nodes=50;
    auto dg=Dense_J(nodes);
    measureJohnsonDense(dg);
}

// -------------------- SPARSE GRAPH (JOHNSON) --------------------
struct GraphEdge { int from,to,wt; };

vector<vector<pair<int,int>>> Sparse_Johnson(int nodes, int edges) {
    vector<vector<pair<int,int>>> adj(nodes);
    set<pair<int,int>> used;
    srand(time(0));
    while(edges--) {
        int f=rand()%nodes, t=rand()%nodes;
        if(f==t || used.count({f,t})) continue;
        int w=rand()%100+1;
        adj[f].push_back({t,w});
        used.insert({f,t});
    }
    return adj;
}

void initSingleSource(int src, vector<int> &dist) {
    fill(dist.begin(), dist.end(), INF);
    dist[src]=0;
}
void relax(int u,int v,vector<int> &dist,int wt, priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> &pq) {
    if(dist[u]!=INF && dist[u]+wt<dist[v]) {
        dist[v]=dist[u]+wt;
        pq.push({dist[v],v});
    }
}
void dijkstra(vector<vector<pair<int,int>>> &graph,int src,vector<int> &dist) {
    int n=graph.size();
    dist.resize(n);
    initSingleSource(src,dist);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
    pq.push({0,src});
    while(!pq.empty()) {
        int u=pq.top().second;
        int d=pq.top().first;
        pq.pop();
        if(d>dist[u]) continue;
        for(auto &[v,wt]:graph[u]) relax(u,v,dist,wt,pq);
    }
}
bool bellmanFord(int nodes,int src,vector<GraphEdge> &edges,vector<int> &h) {
    h.assign(nodes,INF);
    h[src]=0;
    for(int i=0;i<nodes-1;i++)
        for(auto &e:edges)
            if(h[e.from]!=INF && h[e.from]+e.wt<h[e.to])
                h[e.to]=h[e.from]+e.wt;
    for(auto &e:edges)
        if(h[e.from]!=INF && h[e.from]+e.wt<h[e.to]) return false;
    return true;
}
vector<vector<int>> johnsonSparse(vector<vector<pair<int,int>>> &graph) {
    int n=graph.size();
    vector<GraphEdge> edgeList;
    for(int u=0;u<n;u++)
        for(auto &[v,wt]:graph[u])
            edgeList.push_back({u,v,wt});

    int newNode=n;
    for(int i=0;i<n;i++) edgeList.push_back({newNode,i,0});
    vector<int> h;
    if(!bellmanFord(n+1,newNode,edgeList,h)) {
        cout<<"Negative cycle detected!\n";
        return {};
    }
    vector<vector<pair<int,int>>> reweighted(n);
    for(auto &e:edgeList) {
        if(e.from==newNode) continue;
        int nw=e.wt+h[e.from]-h[e.to];
        reweighted[e.from].push_back({e.to,nw});
    }
    vector<vector<int>> allDist(n);
    for(int src=0;src<n;src++) {
        vector<int> dist;
        dijkstra(reweighted,src,dist);
        for(int i=0;i<n;i++) if(dist[i]<INF) dist[i]=dist[i]-h[src]+h[i];
        allDist[src]=dist;
    }
    return allDist;
}

void measureJohnsonSparse(vector<vector<pair<int,int>>> &graph) {
    LARGE_INTEGER freq,start,end;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&start);

    auto res=johnsonSparse(graph);

    QueryPerformanceCounter(&end);
    double elapsed=(double)(end.QuadPart-start.QuadPart)/freq.QuadPart;
    double energy=CPU_POWER_WATTS*elapsed;
    double energy_kWh=energy/3.6e6;
    double co2=energy_kWh*BD_EMISSION_FACTOR;

    PROCESS_MEMORY_COUNTERS_EX pmc;
    if(GetProcessMemoryInfo(GetCurrentProcess(),(PROCESS_MEMORY_COUNTERS*)&pmc,sizeof(pmc))) {
        SIZE_T mem=pmc.PeakWorkingSetSize;
        printf("Johnson Sparse Results:\n");
        printf("Time: %.6f s\n", elapsed);
        printf("Energy: %.2f J\n", energy);
        printf("Peak Memory: %zu KB\n", mem/1024);
        printf("CO2: %.8f kg\n\n", co2);
    }
}

void mainSparseJohnson() {
    int nodes=50;
    auto sg=Sparse_Johnson(nodes,125);
    measureJohnsonSparse(sg);
}

// -------------------- MASTER MAIN --------------------
int main() {
    mainDenseFW();
    mainSparseFW();
    mainDenseJohnson();
    mainSparseJohnson();
    return 0;
}
