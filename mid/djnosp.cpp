#include <bits/stdc++.h>
using namespace std;
const int INF = 1e9;

void dijkstra_countPaths(int source, int V, vector<vector<pair<int,int>>>& adj, vector<int>& dist, vector<int>& count) {
dist.assign(V,INF);
count.assign(V,0);


dist[source]=0;
count[source]=1;


 priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
    pq.push({0, source});

while(!pq.empty())
{
int cd=pq.top().first;
int u=pq.top().second;
pq.pop();
if (cd> dist[u]) continue;
for(int i=0;i<adj[u].size();i++)

{
   int v = adj[u][i].first;
            int w = adj[u][i].second;

            if(cd+w<dist[v])
{

dist[v]=cd+w;
count[v]=count[u];
pq.push({dist[v], v});

}else if (cd + w == dist[v]) {
                count[v] += count[u];






}

    
}



}
}
int main() {
    int V, E;
    cout << "Enter number of vertices: ";
    cin >> V;
    cout << "Enter number of edges: ";
    cin >> E;

    vector<vector<pair<int,int>>> adj(V);

    cout << "Enter edges (u v w):\n";
    for (int i = 0; i < E; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
    }

    int source;
    cout << "Enter source vertex: ";
    cin >> source;

    vector<int> dist, count;
    dijkstra_countPaths(source, V, adj, dist, count);

    cout << "Vertex\tDistance\tNumber of Shortest Paths\n";
    for (int i = 0; i < V; i++) {
        cout << i << "\t" << dist[i] << "\t\t" << count[i] << "\n";
    }

    return 0;
}