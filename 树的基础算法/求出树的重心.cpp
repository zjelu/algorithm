#include<iostream>
#include<vector>
#include<algorithm>

using namespace std;
const int MAXN = 100005;
vector<int> adj[MAXN];

int n;          // 树的总节点数
int sz[MAXN];   // 记录子树大小

int min_max_part = 1e9; // 记录所有节点中，“最大连通块”的最小值
int centroid = 0;       // 记录重心是哪个节点

// DFS 计算子树大小，并顺手找重心
void dfs(int u, int p) {
    sz[u] = 1;         // 自己算 1 个节点
    int max_part = 0;  // 记录如果删掉 u，剩下的最大连通块有多大

    for(int v : adj[u]) {
        if(v == p) continue;
        
        dfs(v, u); // 先让子节点去算好它们的大小
        
        sz[u] += sz[v]; // 累加子树大小
        
        // 挑战下半部分的最大碎片
        max_part = max(max_part, sz[v]); 
    }

    // 挑战上半部分的最大碎片 (总数 - 包含 u 的这棵整子树)
    // 注意：根节点没有“上半部分”，N - sz[根] 正好等于 0，不影响逻辑
    max_part = max(max_part, n - sz[u]); 

    // 打擂台：我们要找 max_part 最小的那个节点作为重心
    if(max_part < min_max_part) {
        min_max_part = max_part;
        centroid = u;
    }
}

int main() {
    if(!(cin >> n)) return 0;
    
    for(int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    
    dfs(1, 0); // 随便选 1 作为根开始遍历
    
    cout << "树的重心是节点: " << centroid << endl;
    cout << "删掉它后，最大的连通块大小为: " << min_max_part << endl;
    
    return 0;
}