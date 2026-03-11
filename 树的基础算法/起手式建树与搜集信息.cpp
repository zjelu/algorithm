#include<iostream>
#include<vector>
using namespace std;
const int MAXN=100005;
vector<int>adj[MAXN];
int depth[MAXN];
int sz[MAXN];//子树大小
int fa[MAXN];

void dfs(int u,int p)
{
    depth[u]=depth[p]+1;
    fa[u]=p;
    sz[u]=1;

    for(int v:adj[u])
    {
        if(v==p) continue;
        dfs(v,u);
        sz[u]+=sz[v];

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