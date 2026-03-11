#include<iostream>
#include<vector>
using namespace std;
const int MAXN=100005;
vector<int>adj[MAXN];
int depth[MAXN];
int sz[MAXN];//子树大小
int fa[MAXN];

void dfs(int u, int p) {
    int max_child_val = 0;
    for(int v : adj[u]) {
        if(v == p) continue;
        dfs(v, u); // 让子节点先算完
        max_child_val = max(max_child_val, dp[v]); // 挑一个最肥的子树
    }
    dp[u] = mark[u] + max_child_val; // 加上自己的标记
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