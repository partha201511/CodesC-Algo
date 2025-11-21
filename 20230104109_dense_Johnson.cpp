
#include <bits/stdc++.h>
#include <windows.h>
#include <psapi.h>
using namespace std;

#pragma comment(lib, "Psapi.lib")

#define CPU_POWER_WATTS 65.0
#define BD_EMISSION_FACTOR 0.62
const int INF = INT_MAX;

struct GraphEdgeD
{
    int src, dest, w;
};

// Dense Graph
vector<vector<pair<int,int>>> Dense_J(int n)
{
    vector<vector<pair<int,int>>> adj(n);
    srand(time(0));
    for(int i = 0; i < n; i++)   // from = i
    {
        for(int j = 0; j < n; j++)   // to = j
        {
            if(i == j) continue;

            int wt = rand() % 100 + 1;


            adj[i].push_back({j, wt});
        }
    }

    return adj;
}


// Johnson Algorithm
void initSrc(int s, vector<int> &dist)
{
    fill(dist.begin(), dist.end(), INF);
    dist[s]=0;
}
void relaxEdge(int u,int v,vector<int> &dist,int w, priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> &pq)
{
    if(dist[u]!=INF && dist[u]+w<dist[v])
    {
        dist[v]=dist[u]+w;
        pq.push({dist[v],v});
    }
}
void dj_Dense(vector<vector<pair<int,int>>> &graph,int s, vector<int> &dist)
{
    int n=graph.size();
    dist.resize(n);
    initSrc(s,dist);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
    pq.push({0,s});
    while(!pq.empty())
    {
        int u=pq.top().second;
        int d=pq.top().first;
        pq.pop();
        if(d>dist[u]) continue;
        for (int i = 0; i < graph[u].size(); i++)
        {
            int v = graph[u][i].first;   // neighbor
            int w = graph[u][i].second;  //  weight
            relaxEdge(u, v, dist, w, pq);
        }

    }
}
bool bell_Dense(int n,int s, vector<GraphEdgeD> &edges, vector<int> &h)
{
    h.assign(n,INF);
    h[s]=0;
    for(int i=0; i<n-1; i++)
        for(int i = 0; i < edges.size(); i++)
        {
            GraphEdgeD &e = edges[i];
            if(h[e.src] != INF && h[e.src] + e.w < h[e.dest])
            {
                h[e.dest] = h[e.src] + e.w;
            }
        }

    for(int i = 0; i < edges.size(); i++)
    {
        GraphEdgeD &e = edges[i];
        if(h[e.src] != INF && h[e.src] + e.w < h[e.dest])
        {
            return false;
        }
    }

    return true;
}
vector<vector<int>> johnsonDense(vector<vector<pair<int,int>>> &graph)
{
    int n=graph.size();
    vector<GraphEdgeD> edges;
    for(int u=0; u<n; u++)
        for(int i = 0; i < graph[u].size(); i++)
        {
            int v = graph[u][i].first;
            int w = graph[u][i].second;
            edges.push_back({u, v, w});
        }
    int newNode=n;
    for(int i=0; i<n; i++) edges.push_back({newNode,i,0});
    vector<int> h;
    if(!bell_Dense(n+1,newNode,edges,h))
    {
        cout<<"Neg cycle!\n";
        return {};
    }
    vector<vector<pair<int,int>>> reW(n);
    for(int i = 0; i < edges.size(); i++)
    {
        GraphEdgeD e = edges[i];
        if(e.src == newNode) continue;
        int nw = e.w + h[e.src] - h[e.dest];
        reW[e.src].push_back({e.dest, nw});
    }
    vector<vector<int>> allDist(n);
    for(int src=0; src<n; src++)
    {
        vector<int> dist;
        dj_Dense(reW,src,dist);
        for(int i=0; i<n; i++) if(dist[i]<INF) dist[i]=dist[i]-h[src]+h[i];
        allDist[src]=dist;
    }
    return allDist;
}

// ---------- Performance ----------
void measureJohnsonDense(vector<vector<pair<int,int>>> &graph)
{
    LARGE_INTEGER f,s,e;
    QueryPerformanceFrequency(&f);
    QueryPerformanceCounter(&s);
    auto res=johnsonDense(graph);
    QueryPerformanceCounter(&e);
    double elapsed=(double)(e.QuadPart-s.QuadPart)/f.QuadPart;
    double energy=CPU_POWER_WATTS*elapsed, energy_kWh=energy/3.6e6, co2=energy_kWh*BD_EMISSION_FACTOR;
    PROCESS_MEMORY_COUNTERS_EX pmc;
    if(GetProcessMemoryInfo(GetCurrentProcess(),(PROCESS_MEMORY_COUNTERS*)&pmc,sizeof(pmc)))
    {
        SIZE_T mem=pmc.PeakWorkingSetSize;
        printf("Johnson Dense Results:\nTime: %.6f s\nEnergy: %.2f J\nPeak Memory: %zu KB\nCO2: %.8f kg\n\n", elapsed, energy, mem/1024, co2);
    }
}

int main()
{
    int nodes=50;
    auto dg=Dense_J(nodes);
    measureJohnsonDense(dg);
    return 0;
}
