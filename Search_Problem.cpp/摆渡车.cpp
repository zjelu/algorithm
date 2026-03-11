#include <iostream>
#include <vector>
#include <algorithm>
#include<cstring>

using namespace std;

// memo[505][105] 只需要极小的内存！
int memo[505][105]; 
const int INF = 1e9;
int n, m;
vector<int> t;
int min_wait_time = INF;

int dfs(int curr_time, int student_idx) {
    // 1. 终止条件
    if (student_idx >= n) return 0;

    // 2. 查表（利用相对时间偏移压缩空间）
    // 我们只记录 curr_time 在 t[student_idx] 到 t[student_idx] + 2m 范围内的解
    int offset = curr_time - t[student_idx];
    if (offset < 0) offset = 0; // 如果车回来的比人早，offset 视为 0
    
    if (offset < 100 && memo[student_idx][offset] != -1) {
        return memo[student_idx][offset];
    }

    int res = INF;
    int earliest_start = max(curr_time, t[student_idx]);

    // 3. 决策分支（尝试在这个区间内发车）
    for (int i = earliest_start; i < earliest_start + m; ++i) {
        int wait_of_this_bus = 0;
        int next_idx = student_idx;

        // 计算当前这班车带走的同学贡献的等待时间
        while (next_idx < n && t[next_idx] <= i) {
            wait_of_this_bus += (i - t[next_idx]);
            next_idx++;
        }

        // 递归：当前开销 + 后续开销
        int total = wait_of_this_bus + dfs(i + m, next_idx);
        res = min(res, total);

        if (next_idx >= n) break; // 刚才讨论过的 break 剪枝
    }

    // 4. 存表并返回
    if (offset < 100) memo[student_idx][offset] = res;
    return res;
}

int main() {
    // 输入处理
    // 初始化：在 main 函数里把 memo 全部填为 -1
    memset(memo, -1, sizeof(memo));

    if (!(cin >> n >> m)) return 0;
    t.resize(n);
    for (int i = 0; i < n; i++) cin >> t[i];
    
    // 必须先排序，才能按顺序接人
    sort(t.begin(), t.end());

    // 从时间 0 开始搜索
   int result = dfs(0, 0);
    cout << result << endl;
    
    return 0;
}


