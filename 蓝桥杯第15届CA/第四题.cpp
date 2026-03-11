#include <iostream>
#include <vector>
#include <map>
#include <algorithm>

using namespace std;

const int MAXN = 100005;
int n, m;
int val1[MAXN], val2[MAXN];
vector<int> adj1[MAXN], adj2[MAXN];

int solve(int u, int p1, int v, int p2) {
    // 当前节点已经匹配（在调用前已判断），基础分 1
    int max_extra = 0;

    // 统计第二棵树当前节点 v 的所有儿子权值
    map<int, int> children2;
    for (int son2 : adj2[v]) {
        if (son2 != p2) {
            children2[val2[son2]] = son2; // 记录权值对应的节点编号
        }
    }

    // 遍历第一棵树当前节点 u 的所有儿子
    for (int son1 : adj1[u]) {
        if (son1 != p1) {
            int w = val1[son1];
            // 如果在第二棵树的儿子里找到了相同权值的
            if (children2.count(w)) {
                max_extra = max(max_extra, solve(son1, u, children2[w], v));
            }
        }
    }

    return 1 + max_extra;
}

int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> val1[i];
    for (int i = 1; i <= m; i++) cin >> val2[i];

    for (int i = 0, u, v; i < n - 1; i++) {
        cin >> u >> v; adj1[u].push_back(v); adj1[v].push_back(u);
    }
    for (int i = 0, u, v; i < m - 1; i++) {
        cin >> u >> v; adj2[u].push_back(v); adj2[v].push_back(u);
    }

    // 起点必须匹配
    if (val1[1] != val2[1]) {
        cout << 0 << endl;
    } else {
        cout << solve(1, -1, 1, -1) << endl;
    }

    return 0;
}