#include <iostream>
using namespace std;

int n, k, ans = 0;

/**
 * @param last  上一个拆出的数字（保证非递减）
 * @param sum   当前已拆分数字的总和
 * @param cnt   当前已拆出的份数
 */
void dfs(int last, int sum, int cnt) {
    // 1. 边界条件：已经分够了 k 份
    if (cnt == k) {
        if (sum == n) ans++; // 总和恰好等于 n，方案合法
        return;
    }

    // 2. 搜索尝试：枚举当前这一份可以选什么数字
    // 从 last 开始枚举，保证了非递减，从而去重
    for (int i = last; sum + i * (k - cnt) <= n; i++) {
        dfs(i, sum + i, cnt + 1);
    }
}

int main() {
    cin >> n >> k;
    dfs(1, 0, 0); // 从数字 1 开始尝试，当前总和 0，份数 0
    cout << ans << endl;
    return 0;
}