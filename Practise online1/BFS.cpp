#include<bits/stdc++.h>
using namespace std;

vector<int> bfsTraversal( vector<vector<int>>& adj, int n) {
queue<int>q;
vector<bool>visited(n,0);

q.push(0);
visited[0]=1;
vector<int >ans;
int node;
while(!q.empty())
{
node=q.front();
q.pop();
ans.push_back(node);

for(int i=0;i<adj[node].size();i++)
{
if(!visited[adj[node][i]])

visited[adj[node][i]]=1;
q.push(adj[node][i]);
}




}


return ans;





}
int main()
{
    int n,e;
    cout<<"enter size:";
    cin>>n;
    cout<<"enter edges:";
    cin>>e;

    vector<vector<int>>adj(n);
    /*vector<int>	Means
One row like [1, 2, 3]	A single list of integers

vector<vector<int>>	Means
A list like [[1,2], [0,3], [4], []]	A list of lists (like for storing graph edges for each node)

*/

cout<<"enter edges:"<<endl;
for (int i=0;i<e;i++)
{
int u,v;
cin>>u>>v;
adj[u].push_back(v);
        //adj[v].push_back(u);

}

vector<int> result =bfsTraversal( adj, n);
for (int i = 0; i < result.size(); i++) {
    cout << result[i] << " ";
}
cout << endl;


}