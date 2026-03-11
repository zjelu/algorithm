#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// 最终答案：所有路径的最小边权中的 最大值
int final_max_min = -1; 

/**
 * u: 当前节点
 * end: 目标终点
 * current_path_min: 走到当前节点为止，路径上最小的边权
 */
void dfs(int u, int end, int current_path_min, vector<int>& vis, vector<pair<int, int>> adj[]) {
    // 1. 到达终点：用当前路径的“瓶颈值”尝试更新全局最大值
    if (u == end) {
        final_max_min = max(final_max_min, current_path_min);
        return;
    }

    for (auto& edge : adj[u]) {
        int v = edge.first;
        int w = edge.second;

        if (vis[v]) continue; // 避免环路

        vis[v] = 1; // 标记
        
        // 2. 关键：传递 min(当前瓶颈, 当前边权) 到下一层
        dfs(v, end, min(current_path_min, w), vis, adj);
        
        vis[v] = 0; // 回溯：撤销标记，以便其他路径可以经过点 v
    }
}

int main() {
    int n, m, q;
    if (!(cin >> n >> m >> q)) return 0;

    vector<pair<int, int>> adj[n + 1];
    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
    }

    vector<int> vis(n + 1, 0);
    for (int i = 0; i < q; i++) {
        int x, y;
        cin >> x >> y;

        // 每次查询重置状态
        fill(vis.begin(), vis.end(), 0);
        final_max_min = -1; // 初始化为 -1 表示不可达
        
        vis[x] = 1;
        // 初始路径最小值设为一个很大的数（无穷大）
        dfs(x, y, 2e9, vis, adj);

        cout << final_max_min << endl;
    }

    return 0;
}