#include <iostream>
#include <algorithm>
using namespace std;

struct Edge { int u, v, w; };

int parent[100], n, m;
Edge edges[100];

int Find(int v) {                 // path compression
    if (parent[v] == v) return v;
    return parent[v] = Find(parent[v]);
}

void Union(int a, int b) {        // attach root(b) under root(a)
    parent[Find(b)] = Find(a);
}

bool cmp(Edge a, Edge b) { return a.w < b.w; }

int main() {
    cout << "Enter vertices and edges: ";
    cin >> n >> m;

    cout << "Enter edges (u v w):\n";
    for (int i = 0; i < m; i++)
        cin >> edges[i].u >> edges[i].v >> edges[i].w;

    for (int i = 1; i <= n; i++) parent[i] = i;

    sort(edges, edges + m, cmp);

    int mstWeight = 0;
    cout << "\nMST Edges:\n";
    for (int i = 0; i < m; i++) {
        int u = edges[i].u, v = edges[i].v, w = edges[i].w;
        if (Find(u) != Find(v)) {
            cout << u << " - " << v << " (" << w << ")\n";
            mstWeight += w;
            Union(u, v);
        }
    }

    cout << "Total MST weight = " << mstWeight << endl;
    return 0;
}
