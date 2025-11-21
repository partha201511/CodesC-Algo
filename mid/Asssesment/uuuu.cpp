
#include <bits/stdc++.h>
#include <windows.h>
#include <psapi.h>
using namespace std;

#pragma comment(lib, "Psapi.lib")

#define CPU_POWER_WATTS 65.0
#define BD_EMISSION_FACTOR 0.62
const int INF = INT_MAX;

// ---------- Dense Graph ----------
vector<vector<pair<int,int>>> Dense_F(int n) {
    vector<vector<pair<int,int>>> adjacency(numNodes);
    srand(time(0));
    for(int from=0; from<numNodes; from++) {
        for(int to=0; to<numNodes; to++) {
            if(from==to) continue;
            int wt = rand()%100 + 1;
            adjacency[from].push_back({to, wt});
        }
    }
    return adjacency;
}

// ---------- Floyd-Warshall ----------
vector<vector<int>> floydDense(vector<vector<pair<int,int>>> &graph) {
    int n = graph.size();
    vector<vector<int>> dist(n, vector<int>(n, INF));
    for(int i=0;i<n;i++) dist[i][i]=0;
    for(int u=0; u<n; u++)
        for(auto &[v,wt] : graph[u])
            dist[u][v] = wt;

    for(int k=0;k<n;k++)
        for(int i=0;i<n;i++)
            if(dist[i][k]!=INF)
                for(int j=0;j<n;j++)
                    if(dist[k][j]!=INF && dist[i][k]+dist[k][j]<dist[i][j])
                        dist[i][j] = dist[i][k]+dist[k][j];
    return dist;
}

// ---------- Performance Measurement ----------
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
        printf("Floyd-Warshall Dense Results:\n");
        printf("Execution time: %.6f s\n", elapsed);
        printf("Estimated energy: %.2f J\n", energy);
        printf("Peak Memory: %zu KB\n", peakMem/1024);
        printf("Estimated CO2: %.8f kg\n\n", co2);
    }
}

int main() {
    int nodes = 50;
    auto dg = Dense_F(nodes);
    measureFloydDenseGraph(dg);
    return 0;
}
