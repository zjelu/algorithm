#include <iostream>
#include <vector>

using namespace std;

typedef long long ll;
const int N = 100005; // 如果 a_i 最大到 10^6，请改为 1000005

ll h[N]; // 统计数组中数值出现的次数
ll f[N]; // 数值 i 的倍数（含自身）在数组中出现的总次数
ll g[N]; // 数值 i 的因数（含自身）在数组中出现的总次数

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    if (!(cin >> n)) return 0;

    int max_val = 0;
    for (int i = 0; i < n; i++) {
        int x; cin >> x;
        h[x]++;
        max_val = max(max_val, x);
    }

    // 1. 预处理倍数/因数信息 (复杂度 O(M log M))
    for (int i = 1; i <= max_val; i++) {
        for (int j = i; j <= max_val; j += i) {
            f[i] += h[j]; // i 是 j 的因数
            g[j] += h[i]; // j 是 i 的倍数
        }
    }

    // 2. 计算总的二元组（边）数量 M
    // 指满足 a_u | a_v 且下标 u != v 的有序对
    ll m = 0;
    for (int i = 1; i <= max_val; i++) {
        if (h[i] > 0) m += h[i] * (f[i] - 1); // 排除掉 i=k (自己连自己)
    }

    // 3. 执行你的“五项容斥公式”
    // 全集：从 m 条边中任选两对有序的边
    ll ans = m * (m - 1);

    for (int i = 1; i <= max_val; i++) {
        if (h[i] == 0) continue;

        // 【公式项 A】减去共起点冲突 (i = j)
        // 逻辑：该点有 (f-1) 条出边，从中选两条有序边即 P(f-1, 2)
        ans -= h[i] * (f[i] - 1) * (f[i] - 2);

        // 【公式项 B】减去共终点冲突 (k = l)
        // 逻辑：该点有 (g-1) 条入边，从中选两条有序边即 P(g-1, 2)
        ans -= h[i] * (g[i] - 1) * (g[i] - 2);

        // 【公式项 C】减去首尾相接冲突 (j = k 或 i = l)
        // 逻辑：一个点同时作为第一对的终点和第二对的起点。
        // 因为有序，所以要考虑“前接后”和“后接前”两种方向，故乘以 2。
        ans -= 2 * h[i] * (f[i] - 1) * (g[i] - 1);

        // 【公式项 D】加回两点重合（完全反向）的补偿
        // 逻辑：当 a_i = a_j 时，双向边在上述减法中会被重复扣除。
        // 这一步修正了“数值相等”带来的下标排列重叠。
        ans += h[i] * (h[i] - 1);
    }

    cout << ans << endl;

    return 0;
}