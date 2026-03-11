#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MAXN = 505; 
const long long INF = 1e18; // 根据题目需要选择最大值

long long dp[MAXN][MAXN];
// int root[MAXN][MAXN]; // 如果题目要求输出具体的树结构，可以用这个记录最优根节点

void solve() {
    int n;
    cin >> n;

    // 1. 初始化：区间长度为 0（空树）和 1（单个节点）
    for (int i = 1; i <= n + 1; i++) {
        for (int j = 0; j <= n + 1; j++) {
            if (i > j) dp[i][j] = 0; // 空子树权值通常为 0
            else dp[i][j] = INF;    // 寻找最小值则初始化为无穷大
        }
    }

    // 2. 初始状态：长度为 1 的区间（叶子节点）
    for (int i = 1; i <= n; i++) {
        dp[i][i] = /* 题目给定的单个节点的初始值 */;
    }

    // 3. 区间 DP 核心：枚举长度 -> 枚举起点 -> 枚举分割点
    for (int len = 2; len <= n; len++) {           // 长度从 2 开始，因为 len=1 已初始化
        for (int i = 1; i <= n - len + 1; i++) {   // 起点 i
            int j = i + len - 1;                   // 终点 j
            
            // 枚举根节点 k，它是区间 [i, j] 中的每一个可能位置
            for (int k = i; k <= j; k++) {
                // 左子树是 [i, k-1]，右子树是 [k+1, j]
                long long left_val = dp[i][k - 1];
                long long right_val = dp[k + 1][j];
                
                // 计算当前合并后的代价
                // 注意：这里通常需要计算区间 [i, j] 的某些属性，比如权值和
                long long cost = /* 题目要求的计算公式 */; 
                
                long long res = left_val + right_val + cost;

                if (res < dp[i][j]) {
                    dp[i][j] = res;
                    // root[i][j] = k; // 记录最优根
                }
            }
        }
    }

    cout << dp[1][n] << endl;
}