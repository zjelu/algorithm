#include <iostream>
#include <vector>

using namespace std;

const int MAXN = 100005;
vector<int> adj[MAXN]; // 邻接表存树
int col[MAXN];         // 节点的颜色
int sz[MAXN];          // sz[u]：以 u 为根的子树节点总数
int son[MAXN];         // son[u]：节点 u 的重儿子
int cnt[MAXN];         // cnt[c]：当前遍历过程中，颜色 c 出现的次数
int ans[MAXN];         // ans[u]：记录节点 u 的最终答案

int sum = 0;           // 全局变量：当前维护的不同颜色总数
int skip_node = 0;     // 全局标记：暴力统计时，需要跳过的重儿子

// 第一步：预处理 DFS1
// 任务：计算每个子树的大小，并找出每个节点的重儿子
void dfs1(int u, int p) {
    sz[u] = 1;
    for (int v : adj[u]) {
        if (v == p) continue;
        dfs1(v, u);
        sz[u] += sz[v];
        // 如果当前子节点 v 的大小，比之前记录的重儿子还要大，就更新重儿子
        if (sz[v] > sz[son[u]]) {
            son[u] = v; 
        }
    }
}

// 辅助函数：暴力遍历子树，将节点颜色加入（或移出）全局统计
// val = 1 表示加入，val = -1 表示移出清空
void add(int u, int p, int val) {
    cnt[col[u]] += val;
    if (val == 1 && cnt[col[u]] == 1) sum++;  // 新增了一种前所未有的颜色
    if (val == -1 && cnt[col[u]] == 0) sum--; // 某种颜色被彻底扣除干净了

    for (int v : adj[u]) {
        // 不走回头路，且【绝对不能重复遍历重儿子】（因为重儿子的高效数据已经保留在 sum 里了）
        if (v == p || v == skip_node) continue; 
        add(v, u, val);
    }
}

// 第二步：核心启发式合并 DFS2
// 任务：计算答案。keep = true 表示算完保留数据，keep = false 表示算完清空数据
void dfs2(int u, int p, bool keep) {
    // 1. 先处理所有的轻儿子。轻儿子由于对其他分支没用，算完必须清空 (keep = false)
    for (int v : adj[u]) {
        if (v == p || v == son[u]) continue;
        dfs2(v, u, false);
    }

    // 2. 最后处理重儿子。重儿子包含最多的节点，它的数据我们要继承上来 (keep = true)
    if (son[u]) {
        dfs2(son[u], u, true);
        skip_node = son[u]; // 标记一下重儿子，等会儿父节点暴力合并时，千万别把它再算一遍
    }

    // 3. 合并：现在 sum 里已经有了重儿子子树的全部数据。
    // 我们只需要把当前节点 u，以及所有轻儿子的子树，暴力加进来即可。
    add(u, p, 1);
    skip_node = 0; // 统计完毕，清空标记，避免影响后续操作

    // 4. 记录当前节点 u 的答案
    ans[u] = sum;

    // 5. 核心收尾：如果当前节点 u 是作为上一层的轻儿子被调用的，
    // 那么它现在使命完成了，必须抹除自己留下的所有痕迹，不能污染全局数组 cnt
    if (!keep) {
        add(u, p, -1);
    }
}

int main() {
    // 此处省略建树和读取颜色的输入过程
    // ...
    
    // 假设根节点是 1
    // dfs1(1, 0);
    // dfs2(1, 0, false); // 根节点无所谓 keep 与否，通常传 false
    
    return 0;
}