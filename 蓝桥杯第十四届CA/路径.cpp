#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;

const int inf = 1e6+5; 
const int N = 1e5+1; 
const int M = 3e5+1;
const int K = 17; 

struct Edge{
  int u,v,w;
  bool operator<(const Edge& e)const{
    return w > e.w;
  }
};

int n,m,q;
Edge edge[M];
vector<pair<int,int>> g[N];
bool visit[N]; //记录节点是否被访问
int p[N+1]; //记录节点的祖宗节点
//lca的辅助数组,分别为祖先数组,代价数组,深度数组
int fa[N+1][K+1],cost[N+1][K+1],dep[N]; 

//查找x的祖先
int find(int x){
  return x==p[x]?x:p[x] = find(p[x]);
}

//使用kruskal算法获取图的最大生成树
void kruskal(){
  //将边按权值降序排序
  sort(edge,edge+m);
  //创建生成树
  for(int i=0;i<m;i++){
    auto [u,v,w] = edge[i];
    int pu = find(u),pv = find(v);
    if(pu != pv) { 
      p[pv] = pu;
      g[u].push_back({v,w});
      g[v].push_back({u,w});
    }
  }
}

//dfs遍历生成树,为lca算法做准备
void dfs(int root,int p){
  visit[root] = true;
  fa[root][0] = p;
  dep[root] = dep[p] + 1;
  //利用倍增求fa和cost: 第2^j个祖先节点是第2^(j-1)个祖先节点的2^(j-1)个祖先节点
  for(int j=1;j<=K;j++){
    if(fa[root][j-1] > 0){ 
      fa[root][j] = fa[fa[root][j-1]][j-1];
      cost[root][j] = min(cost[root][j-1],cost[fa[root][j-1]][j-1]);
    }
  }
  //遍历子节点
  for(auto [y,w]:g[root]){
    if(y != p){
      cost[y][0] = w;
      dfs(y,root);
    }
  } 
}

//lca算法求两个节点间路径上的最小权值
int lca(int x,int y){
  //使x和y的深度相等
  if(dep[x] > dep[y]) swap(x,y);
  int tmp = dep[y] - dep[x];
  int ans = inf;
  for(int j=0;tmp>0;j++,tmp>>=1){
    if(tmp&1) {
      ans = min(ans,cost[y][j]);
      y = fa[y][j];
    }
  } 
  //到达同一节点,直接返回
  if(x == y) return ans;
  //找到第一个不是x,y祖先节点的节点
  for(int j=K;j>=0;j--){
    if(fa[x][j] != fa[y][j]){
      ans = min(ans,min(cost[x][j],cost[y][j]));
      x = fa[x][j],y = fa[y][j];
    }
  }
  //此时x,y的父节点为最近公共祖先
  ans = min(ans,min(cost[x][0],cost[y][0]));
  return ans;
}

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(0),cout.tie(0);
  cin>>n>>m>>q;
  memset(visit,0,sizeof(visit));
  memset(dep,0,sizeof(dep));
  memset(cost,0,sizeof(cost));
  memset(fa,0,sizeof(fa));
  //初始化p数组
  for(int i=1;i<=n;i++) p[i] = i;
  for(int i=0;i<m;i++){
    int u,v,w;
    cin>>u>>v>>w;
    edge[i] = {u,v,w};
  }
  kruskal();
  //遍历所有的连通分支
  for(int i=1;i<=n;i++){
    if(!visit[i]) dfs(i,0);
  }
  
  while(q--){
    int x,y;
    cin>>x>>y;
    if(find(x) != find(y)) cout<<"-1\n"; //如果不连通,直接返回-1
    else cout<<lca(x,y)<<"\n";
  }
  return 0;
}