#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// 定义宝石结构体
struct Gem {
    int val;   // 魔力值
    int id;    // 原始索引
    bool used; // 是否已使用
};

// 排序函数：字典序最大（魔力大优先），体力消耗最小（索引小优先）
bool compareGems(const Gem& a, const Gem& b) {
    if (a.val != b.val) return a.val > b.val;
    return a.id < b.id;
}

int main() {
    int n;
    long long k;
    if (!(cin >> n >> k)) return 0;

    vector<Gem> gems(n);
    for (int i = 0; i < n; i++) {
        cin >> gems[i].val;
        gems[i].id = i + 1; // 记录原始位置 (1-based)
        gems[i].used = false;
    }

    // 1. 排序：这是贪心的基础
    sort(gems.begin(), gems.end(), compareGems);

    vector<int> result; // 存储最终每个盒子的结果
    int lastVal = -2;   // 记录上一个盒子的魔力值（初始化为一个不可能的值）

    // 2. 遍历每一个盒子
    for (int j = 1; j <= n; j++) {
        bool found = false;

        // 3. 在排好序的宝石里，从头（最大）开始找
        for (int i = 0; i < n; i++) {
            // 条件：没用过 && 不是上一个的值 && 原始位置在当前盒子之后 && 体力够
            if (!gems[i].used && gems[i].val != lastVal && gems[i].id >= j && (gems[i].id - j) <= k) {
                // 找到了！
                gems[i].used = true;
                k -= (gems[i].id - j); // 扣除体力
                lastVal = gems[i].val; // 更新“上一个”
                result.push_back(gems[i].val);
                found = true;
                break; // 已经在这个位置放了最大的，跳出内层循环去下一个盒子
            }
        }

        // 4. 如果所有宝石都不行，只能填 -1
        if (!found) {
            result.push_back(-1);
            lastVal = -1; // 注意：填了 -1 也要更新 lastVal
        }
    }

    // 输出结果
    for (int i = 0; i < n; i++) {
        cout << result[i] << (i == n - 1 ? "" : " ");
    }
    cout << endl;

    return 0;
}