#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n, x;
    if (!(cin >> n)) return 0;

    // map[i] 存储第 i 个格子的心情变化（1 或 -1）
    vector<int> map_val(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        cin >> map_val[i];
    }
    cin >> x;

    // 如果目标心情值超过了最大可能范围，直接输出 No
    if (x < -n || x > n) {
        cout << "No" << endl;
        return 0;
    }

    // dp[i][j+offset] 表示到达第 i 格时，心情能否达到 j
    int offset = n; 
    vector<vector<bool>> dp(n + 2, vector<bool>(2 * n + 1, false));

    // 初始状态：在 0 号位，心情为 0
    dp[0][0 + offset] = true;

    // 开始递推
    for (int i = 1; i <= n + 1; i++) {
        // 当前格子的心情贡献（终点 n+1 没有糖果，贡献为 0）
        int current_score = (i <= n) ? map_val[i] : 0;

        for (int j = -n; j <= n; j++) {
            int idx = j + offset;
            
            // 检查前一格和前两格是否能跳过来
            // 并且前一格/前两格的状态加上当前分数后，要在 [-n, n] 范围内
            int prev_j = j - current_score;
            if (prev_j >= -n && prev_j <= n) {
                // 从 i-1 跳过来
                if (dp[i - 1][prev_j + offset]) dp[i][idx] = true;
                // 从 i-2 跳过来
                if (i >= 2 && dp[i - 2][prev_j + offset]) dp[i][idx] = true;
            }
        }
    }

    if (dp[n + 1][x + offset]) cout << "Yes" << endl;
    else cout << "No" << endl;

    return 0;
}