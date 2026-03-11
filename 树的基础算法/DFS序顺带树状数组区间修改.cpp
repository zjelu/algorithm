//树 -> DFS 序 -> 数组 -> 树状数组
#include <iostream>
#include <vector>

using namespace std;

const int MAXN = 100005;

// --- 全局变量区 ---
vector<int> adj[MAXN];     // 邻接表，用来存树
int in_time[MAXN];         // 记录每个节点的“入场座位号”
int out_time[MAXN];        // 记录每个节点子树的最大“座位号”
int timer = 0;             // 发牌器（座位号分配器）

long long bit[MAXN];       // 树状数组，用来维护“座位上”的苹果数量
long long initial_val[MAXN]; // 记录一开始每个节点手里的苹果数量
int n;

int lowbit(int x)
{
    return x&-x;
}

void update(int i,long long delta)
{
    for(;i<=n;i+=lowbit(i))
    {
        bit[i]+=delta;
    }
}

long long query(int i)
{
    long long sum=0;
    for(;i>0;i-=lowbit(i))
    {
        sum+=bit[i];
    }
    return sum;
}

void dfs(int u,int p)
{
    timer++;
    in_time[u]=timer;
    
    update(in_time[u],initial_val[u]);
    for(int v:adj[u])
    {
        if(v!=p){
          dfs(v,u);
        }
    }
    
    out_time[u]=timer;
}

int main() {
    // 设定节点数为 4
    n = 4;
    
    // 设定初始的苹果数量 (节点 1 有 10 个，节点 2 有 20 个...)
    initial_val[1] = 10;
    initial_val[2] = 20;
    initial_val[3] = 30;
    initial_val[4] = 40;

    // 建立树的连接关系 (双向建边)
    // 1 连接 2 和 3
    adj[1].push_back(2); adj[2].push_back(1);
    adj[1].push_back(3); adj[3].push_back(1);
    // 2 连接 4
    adj[2].push_back(4); adj[4].push_back(2);

    // 从根节点 1 开始深搜，根节点没有父节点，用 0 表示
    dfs(1, 0);

    // ----------------- 测试环节 -----------------

    cout << "--- 场景 1：查询初始化后的情况 ---" << endl;
    // 提问：节点 2 的子树（包含 2 和 4）一共多少苹果？
    // 转化：求区间 [in_time[2], out_time[2]] 的和
    long long sum2 = query(out_time[2]) - query(in_time[2] - 1);
    cout << "节点 2 的子树苹果总数: " << sum2 << " (预期是 20+40=60)" << endl;

    cout << "\n--- 场景 2：发生动态修改 ---" << endl;
    cout << "给节点 4 增加 15 个苹果..." << endl;
    // 操作：在节点 4 的座位号上，执行 update 加 15
    update(in_time[4], 15);

    cout << "\n--- 场景 3：修改后再次查询 ---" << endl;
    // 再次提问：节点 2 的子树一共多少苹果？
    sum2 = query(out_time[2]) - query(in_time[2] - 1);
    cout << "修改后，节点 2 的子树苹果总数: " << sum2 << " (预期是 60+15=75)" << endl;
    
    // 随便再查一个：节点 1 的整棵树一共多少苹果？
    long long sum1 = query(out_time[1]) - query(in_time[1] - 1);
    cout << "整个家族(节点 1)的苹果总数: " << sum1 << " (预期是 100+15=115)" << endl;

    return 0;
}