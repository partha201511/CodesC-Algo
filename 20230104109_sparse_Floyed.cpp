
#include <bits/stdc++.h>
#include <windows.h>
#include <psapi.h>
using namespace std;

#pragma comment(lib, "Psapi.lib")

#define CPU_POWER_WATTS 65.0
#define BD_EMISSION_FACTOR 0.62
const int INF = INT_MAX;

// ---------- Sparse Graph Generation ----------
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

// ---------- Floyd-Warshall ----------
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

// ---------- Performance Measurement ----------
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

int main() {
    int nodes = 50;
    auto sg = createSparseGraph(nodes, 125);
    measureFloydSparseGraph(sg);
    return 0;
}
