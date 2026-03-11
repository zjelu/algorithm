#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// 使用 long long 因为我们需要 64 位来存储 64 种零食的状态
typedef long long ll;

const int MAXN = 100005; // 最大节点数
const int LOGN = 20;     // 2^19 足够覆盖 10^5 的深度

vector<int> adj[MAXN];   // 邻接表存树
int c[MAXN];             // 存储每个星球的零食编号
int fa[MAXN][LOGN];      // fa[u][i] 表示 u 向上跳 2^i 步到达的祖先
ll st[MAXN][LOGN];       // st[u][i] 表示从 u 到 fa[u][i] 路径上所有零食的集合（状压）
int depth[MAXN];         // 记录每个节点的深度

/**
 * DFS 预处理：计算深度、父节点以及倍增初始状态
 */
void dfs(int u, int p, int d) {
    depth[u] = d;
    fa[u][0] = p; // 向上跳 2^0=1 步就是父节点
    
    // 初始状态：从 u 跳到父节点 p，路径包含 u 和 p 两个点的零食
    // 1LL << c[u] 表示将二进制的第 c[u] 位设为 1
    st[u][0] = (1LL << c[u]) | (1LL << (p ? c[p] : c[u])); 
    
    // 倍增填表：这是核心！
    for (int i = 1; i < LOGN; i++) {
        // u 向上跳 2^i 步 = 先跳 2^{i-1} 步到中间点，再从中间点跳 2^{i-1} 步
        fa[u][i] = fa[fa[u][i - 1]][i - 1];
        
        // 路径集合合并：两段路程的零食集合取“并集”（按位或运算 |）
        st[u][i] = st[u][i - 1] | st[fa[u][i - 1]][i - 1];
    }
    
    // 递归处理子节点
    for (int v : adj[u]) {
        if (v != p) dfs(v, u, d + 1);
    }
}

/**
 * 查询 s 到 t 路径上的零食种类位掩码
 */
ll query_mask(int u, int v) {
    // 结果初值：包含起点和终点的零食
    ll res = (1LL << c[u]) | (1LL << c[v]); 
    
    // 1. 保证 u 是更深的那个点，方便往上爬
    if (depth[u] < depth[v]) swap(u, v);
    
    // 2. 将 u 提升到和 v 同一深度
    for (int i = LOGN - 1; i >= 0; i--) {
        // 如果 u 向上跳 2^i 步后深度仍然不小于 v，就跳上去
        if (depth[u] - (1 << i) >= depth[v]) {
            res |= st[u][i]; // 顺便把这跳过的路程里的零食收进袋子
            u = fa[u][i];
        }
    }
    
    // 如果对齐后 u 就是 v，说明 LCA 就是 v，直接返回结果
    if (u == v) return res;
    
    // 3. u 和 v 同步向上大步跳，寻找 LCA 的下方位置
    for (int i = LOGN - 1; i >= 0; i--) {
        // 如果向上跳 2^i 步后两人还没碰到一起
        if (fa[u][i] != fa[v][i]) {
            res |= st[u][i]; // 收集 u 这边的零食
            res |= st[v][i]; // 收集 v 这边的零食
            u = fa[u][i];    // 跳！
            v = fa[v][i];    // 跳！
        }
    }
    
    // 此时 u 和 v 都在 LCA 的正下方，最后把他们到 LCA 的最后一步零食补齐
    return res | st[u][0] | st[v][0];
}

int main() {
    int n, q;
    // 使用 scanf 提高读入效率，蓝桥杯大数据量时建议使用
    if (scanf("%d %d", &n, &q) != 2) return 0;
    
    for (int i = 1; i <= n; i++) scanf("%d", &c[i]);
    
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    
    // 从根节点 1 开始 DFS
    dfs(1, 0, 1);
    
    while (q--) {
        int s, t;
        scanf("%d %d", &s, &t);
        ll final_mask = query_mask(s, t);
        
        // __builtin_popcountll 是 GCC 自带的神器：
        // 快速统计二进制中 1 的个数，即不同零食的种类数
        printf("%d\n", __builtin_popcountll(final_mask));
    }
    return 0;
}