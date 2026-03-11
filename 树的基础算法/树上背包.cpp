#include <vector>
#include <algorithm>
#include<algorithm>

using namespace std;

const int MAXN = 305;
vector<int> adj[MAXN];
int w[MAXN];        // 每门课的学分 (价值)
int sz[MAXN];       // 子树大小 (用于降维优化)
int dp[MAXN][MAXN]; // dp[u][j]: 在 u 的子树中选 j 门课的最大学分
int N, M;

void(int u,int p)
{
    sz[u]=1;
    dp[u][1]=w[u];
    
    for(int v:adj[u])
    {
        dfs(v);
        int limit=min(M+1,sz[u]+sz[v]);
        for(int j=limit;j>=1;j--)
        {
           int max_k=min(sz[v],j-1);
           for (int k = 0; k <= max_k; k++) {
                dp[u][j] = max(dp[u][j], dp[u][j - k] + dp[v][k]);
            }
        }
        sz[u] += sz[v];
    }
}

int main() {
    // N 门课，最多选 M 门
    if (!(cin >> N >> M)) return 0;

    for (int i = 1; i <= N; i++) {
        int pre; // 先修课编号
        cin >> pre >> w[i];
        // 建树：先修课指向当前课。如果 pre 是 0，刚好连在虚拟根节点 0 上
        adj[pre].push_back(i); 
    }

    // 从虚拟根节点 0 开始递归
    dfs(0);

    // 输出结果：在以 0 为根的整棵树中，选 M + 1 门课 (包含 0 号课本身) 的最大价值
    cout << dp[0][M + 1] << endl;

    return
