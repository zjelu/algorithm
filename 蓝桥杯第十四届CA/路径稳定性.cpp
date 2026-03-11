#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;

const int MAXN=100005;
const int MAXM=500005;
const int LOGN=20;
int INF=2e9;

struct Edge {
    int u, v, w;
    // 关键点：必须加上两个 const
    // 第一个 const：保证不修改传入的 other
    // 第二个 const：保证不修改当前的 edge 对象
    bool operator<(const Edge& other) const {
        return w > other.w;
    }
} edges[MAXM];

struct Node{
    int v,w;
};

vector<Node>tree[MAXN];
int fa[MAXN][LOGN],cost[MAXN][LOGN];
int dep[MAXN],p[MAXN];
bool visit[MAXN];
int find(int x)
{
    return x==p[x] ? x:p[x]=find(p[x]);
}


// dfs 里面
void dfs(int u, int f, int w, int d) {
    visit[u] = true;
    dep[u] = d;
    fa[u][0] = f;
    cost[u][0] = w; // 这一步是父节点在递归前传进来的

    // 1. 必须先填满自己的倍增表
    for (int j = 1; j < LOGN; j++) {
        fa[u][j] = fa[fa[u][j - 1]][j - 1];
        cost[u][j] = min(cost[u][j - 1], cost[fa[u][j - 1]][j - 1]);
    }
    // 2. 然后再递归子节点
    for (auto& next : tree[u]) {
        if (next.v != f) {
            // 这里传 w 给子节点的 cost[v][0]
            dfs(next.v, u, next.w, d + 1);
        }
    }
}

int lca(int x,int y){
    if(find(x)!=find(y)) return -1;
    int res=INF;
    if(dep[x]<dep[y])
    {
        swap(x,y);
    }
    for(int j=LOGN-1;j>=0;j--)
        {
            if(dep[x]-(1<<j)>=dep[y]){
                res=min(res,cost[x][j]);
                x=fa[x][j];
            }
        }
        if(x==y) return res;
    for(int j=LOGN-1;j>=0;j--){
        if(fa[x][j]!=fa[y][j]){
            res = min(res, min(cost[x][j], cost[y][j]));
            x=fa[x][j];
            y=fa[y][j];
        }
    }

    res=min(res,min(cost[x][0],cost[y][0]));
    return res;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n,m;
    if(!(cin>>n>>m)) return 0;
    for(int i = 0; i <= n; i++){
        p[i] = i; // 顺便把你原来的 p 数组初始化合进来
        for(int j = 0; j < LOGN; j++){
            cost[i][j] = INF;
        }
    }
    
    for(int i=0;i<m;i++){
        cin>>edges[i].u>>edges[i].v>>edges[i].w;
    }

    sort(edges,edges+m);
    for(int i=0;i<m;i++){
        int u=edges[i].u,v=edges[i].v,w=edges[i].w;
        if(find(u)!=find(v))
        {
            p[find(u)] = find(v);
            tree[u].push_back({v, w});
            tree[v].push_back({u, w});
        }
    }

    for(int i=1;i<=n;i++)
    {
        if(!visit[i]){
            dfs(i,0,INF,1);
        }
    }

    int q;
    cin >> q;
    while (q--) {
        int x, y;
        cin >> x >> y;
        cout << lca(x, y) << "\n";
    }

    return 0;
}