#include<iostream>
#include<vector>
using namespace std;
const int MAXN=100005;
vector<int>adj[MAXN];
vector<vector<int>>f(MAXN,vector<int>(2,0));
vector<int>w[MAXN];
int fa[MAXN];

void dfs(int u,int p)
{
    
    fa[u]=p;
    f[u][1]=w[u];
    for(int v:adj[u])
    {
        if(v==p) continue;
        dfs(v,u);
        f[u][0]+=max(f[v][0],f[v][1]);
        f[u][1]+=f[v][0];
        
    }
}
int main()
{
    int n;
    cin>>n;
    for(int i=0;i<n-1;i++)
    {
        int u,v;
        cin>>u>>v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    depth[0]=0;
    dfs(1,0);
    for(int i=0;i<=n;i++)
    {
        cout<<depth[i]<<endl;
    }
}