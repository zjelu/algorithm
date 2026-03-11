#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// 树状数组：专门用于维护前缀最大值
struct BIT {
    int n;
    vector<int> tree;
    BIT(int n) : n(n), tree(n + 1, 0) {}
    
    // 单点更新：向上攀升，用 max 打擂台
    void update(int i, int val) {
        for (; i <= n; i += i & -i) {
            tree[i] = max(tree[i], val);
        }
    }
    
    // 前缀查询：向下跳跃，汇总各个管辖区间的最大值
    int query(int i) {
        int res = 0;
        for (; i > 0; i -= i & -i) {
            res = max(res, tree[i]);
        }
        return res;
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N, K;
    if (!(cin >> N >> K)) return 0;

    vector<int> A(N + 1);
    vector<int> b; // 用于存储原数组的值，以便后续离散化
    for (int i = 1; i <= N; ++i) {
        cin >> A[i];
        b.push_back(A[i]);
    }

    // 特判：如果允许修改的连续长度 K 已经大于等于总长度 N，
    // 那么直接把所有数字改成一样的，答案就是 N
    if (K >= N) {
        cout << N << "\n";
        return 0;
    }

    // 离散化去重：为树状数组分配下标 (1 到 去重后的元素个数)
    sort(b.begin(), b.end());
    b.erase(unique(b.begin(), b.end()), b.end());
    
    // 匿名函数：获取元素 x 离散化后的排名（1-based）
    auto get_id = [&](int x) {
        return lower_bound(b.begin(), b.end(), x) - b.begin() + 1;
    };

    // 1. 预处理 f[i]: 以 A[i] 结尾的最长不下降子序列长度
    vector<int> f(N + 1, 0);
    vector<int> tails_f; // 经典 O(NlogN) 求 LIS 的辅助数组
    for (int i = 1; i <= N; ++i) {
        auto it = upper_bound(tails_f.begin(), tails_f.end(), A[i]);
        if (it == tails_f.end()) {
            tails_f.push_back(A[i]);
            f[i] = tails_f.size();
        } else {
            *it = A[i];
            f[i] = (it - tails_f.begin()) + 1;
        }
    }

    // 2. 预处理 g[i]: 以 A[i] 开头的最长不下降子序列长度
    // 逆向思维：在逆序数组中求最长不上升子序列（存入 -A[i] 转为求不下降）
    vector<int> g(N + 1, 0);
    vector<int> tails_g;
    for (int i = N; i >= 1; --i) {
        auto it = upper_bound(tails_g.begin(), tails_g.end(), -A[i]);
        if (it == tails_g.end()) {
            tails_g.push_back(-A[i]);
            g[i] = tails_g.size();
        } else {
            *it = -A[i];
            g[i] = (it - tails_g.begin()) + 1;
        }
    }

    int ans = 0;
    
    // 3. 处理边界情况
    // 边界 1: 修改区间在最右侧，紧接在某个 f[i] 后面
    for (int i = 1; i <= N - K; ++i) {
        ans = max(ans, f[i] + K);
    }
    
    // 边界 2: 修改区间在最左侧，后面紧接着某个 g[i]
    for (int i = K + 1; i <= N; ++i) {
        ans = max(ans, K + g[i]);
    }

    // 4. 核心逻辑：左段 f[u] + 修改段 K + 右段 g[v] 拼接
    BIT bit(b.size()); // 树状数组的大小为离散化后的不同数值个数
    
    // 右端点 v 从 K + 2 开始向右滑动
    for (int v = K + 2; v <= N; ++v) {
        // 随着 v 的移动，左端点 u 刚好满足距离条件（被解冻）
        int u = v - K - 1;
        
        // 将解冻的 f[u] 加入树状数组
        // 索引是 A[u] 的离散化排名，值是 f[u]
        bit.update(get_id(A[u]), f[u]);

        // 查询树状数组中，排名 <= A[v] 排名的最大 f 值
        int max_f = bit.query(get_id(A[v]));
        
        // 如果找到了合法的左半段（max_f > 0），则尝试刷新全局最大答案
        if (max_f > 0) {
            ans = max(ans, max_f + K + g[v]);
        }
    }

    // 输出最终答案
    cout << ans << "\n";
    return 0;
}