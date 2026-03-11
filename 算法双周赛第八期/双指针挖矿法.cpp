#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// 规范 1: 使用 long long 处理距离，防止坐标运算溢出
long long get_dist(int l, int r, const vector<int>& mine) {
    long long L = mine[l];
    long long R = mine[r];
    if (L >= 0) return R;
    if (R <= 0) return -L;
    return min(abs(L), abs(R)) * 2 + max(abs(L), abs(R));
}

int main() {
    int n;
    long long m; 
    if (!(cin >> n >> m)) return 0;

    vector<int> mine(n);
    for (int i = 0; i < n; i++) cin >> mine[i];
    sort(mine.begin(), mine.end());

    int max_ores = 0;
    int r = 0; // 右指针定义在外部

    // 规范 2: 外层循环枚举左边界 l
    for (int l = 0; l < n; l++) {
        // 规范 3: 内部使用 while 尽可能向右扩展 r
        // 确保 r 不越界 且 加入下一个矿洞后距离依然 <= m
        while (r + 1 < n && get_dist(l, r + 1, mine) <= m) {
            r++;
        }
        
        // 规范 4: 只有当初始位置满足条件时才更新答案
        if (abs(mine[l]) <= m) {
            max_ores = max(max_ores, r - l + 1);
        }
        
        // 此时，如果 l 还要往右移，r 自动保持在原位，下次 while 继续尝试右扩
    }

    cout << max_ores << endl;
    return 0;
}