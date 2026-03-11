//本题主要考察LCA
//若要求u->v的路径长度,等于求u->root+v->root - root->2*LCA(u,v)
//即分别从u和v走到根结点,再减去2倍的根结点到(u,v)的最近公共祖先的路径长度
//同理,若原本的遍历顺序是a->b->c,总路径长度为sum,若要跳过b,则新的路径长度为
//sum-dist(a,b)-dist(b,c)+dist(a,c),可画图验证 
#include<iostream>
#include<vector>
#include<algorithm>


using namespace std;

typedef long long ll;

const int N=1e5+100;

int n,k;
int deep[N];//深度 
int dp[N][21];//dp[i][j]表示从i结点开始跳2^j步可到达的结点 
vector<int>edge[N];//边 
vector<int>weight[N];//权值 
ll path[N];//原始的游览路线 
ll dist[N];//dist[i]存储i到根结点的距离 

void dfs(int u,int father)//LCA的前置算法(模板) 
{
    deep[u]=deep[father]+1;
    dp[u][0]=father;
    for(int i=1;i<=20;i++)
    {
        dp[u][i]=dp[dp[u][i-1]][i-1];    
    }    
    
    for(int i=0;i<edge[u].size();i++)
    {
        int v=edge[u][i],w=weight[u][i];
        if(v==father)continue;
        dist[v]=dist[u]+w;
        dfs(v,u);    
    }
}

int LCA(int x,int y)//求x和y的最近公共祖先(模板) 
{
    if(deep[x]<deep[y])swap(x,y);
    for(int i=20;i>=0;i--)
    {
        if(deep[dp[x][i]]>=deep[y])
        {
            x=dp[x][i];
        }
    }
    if(x==y)return x;
    for(int i=20;i>=0;i--)
    {
        if(dp[x][i]!=dp[y][i])
        {
            x=dp[x][i];
            y=dp[y][i];
        }
    }
    return dp[x][0];
}

ll get_dist(int x,int y)//求x和y的距离 
{
    if(x==0||y==0)return 0;
    return dist[x]+dist[y]-2*dist[LCA(x,y)];     
}

int main()
{
    scanf("%d%d",&n,&k);
    for(int i=1;i<n;i++)//插入n-1条无向边 
    {
        int u,v,w;
        scanf("%d%d%d",&u,&v,&w);
        edge[u].push_back(v);
        edge[v].push_back(u);
        weight[u].push_back(w);
        weight[v].push_back(w);    
    }    
    dfs(1,0);//跑一遍dfs为LCA做准备 
    ll sum=0;//sum存储原始游览路线的总路径长度 
    for(int i=1;i<=k;i++)
    {
        scanf("%d",&path[i]);
        sum+=get_dist(path[i],path[i-1]);//依次累加 
    }
    
    for(int i=1;i<=k;i++)//除去第i个景点 
    {
        ll dist1=get_dist(path[i],path[i-1]);
        ll dist2=get_dist(path[i],path[i+1]);
        ll dist3=get_dist(path[i-1],path[i+1]);
        printf("%lld ",sum-dist1-dist2+dist3);//套公式计算即可 
    }
    printf("\n");
    return 0;
}