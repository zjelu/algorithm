#include<iostream>
#include<vector>
#include<algorithm>

using namespace std;
const int MAXN = 100005;
vector<int> adj[MAXN];
int ans = 0;

// DFS 返回的是：从 u 节点出发，往下走能包含的最多【节点数】
int dfs(int u, int p) {
    int max1 = 0; // 最长的向下路径（节点数）
    int max2 = 0; // 次长的向下路径（节点数）

    for(int v : adj[u]) {
        if(v == p) continue;
        
        // 获取子节点 v 往下走的最长路径
        int child_max = dfs(v, u); 

        // 擂台法：更新第一长和第二长
        if(child_max > max1) {
            max2 = max1;       // 原来的第一长退居二线
            max1 = child_max;  // 新来的当老大
        } else if(child_max > max2) {
            max2 = child_max;  // 新来的只比第二长，当老二
        }
    }

    // 以 u 为转折点（最高点）的最大直径包含的节点数：
    // 左边最长 + 右边次长 + 当前节点本身(1)
    ans = max(ans, max1 + max2 + 1);
    
    return max1 + 1; 
}

int main() {
    int n;
    if(!(cin >> n)) return 0;
    
    for(int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    
    dfs(1, 0);
    
    // 如果题目问的是“边数”，就输出 ans - 1
    // 如果题目问的是“节点数”，就输出 ans
    cout << ans << endl; 
    
    return 0;
}