#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// 使用 long long 防止金币溢出
typedef long long ll;

int main() {
    int num;
    ll s;
    if (!(cin >> num >> s)) return 0;

    // a[i][0] 存单次成本 p, a[i][1] 存剩余次数 c
    vector<vector<ll>> a(num, vector<ll>(2));
    for (int i = 0; i < num; i++) {
        cin >> a[i][0] >> a[i][1];
    }

    ll total_cost = 0;

    while (true) {
        ll current_p_sum = 0;
        bool all_done = true;

        // 1. 统计当前还有多少士兵需要训练，以及他们的单次总成本
        for (int i = 0; i < num; i++) {
            if (a[i][1] > 0) {
                current_p_sum += a[i][0];
                all_done = false;
            }
        }

        // 如果所有人都训练完了，退出
        if (all_done) break;

        // 2. 贪心决策
        if (current_p_sum > s) {
            // 套餐划算：买一次套餐，所有人次数减1
            total_cost += s; // 注意：s只加一次！
            for (int i = 0; i < num; i++) {
                if (a[i][1] > 0) a[i][1]--;
            }
        } else {
            // 单人划算：剩下的所有人按剩余次数买单人票
            for (int i = 0; i < num; i++) {
                if (a[i][1] > 0) {
                    total_cost += a[i][1] * a[i][0];
                    a[i][1] = 0; // 标记为已完成
                }
            }
            break; // 后面不用再判了
        }
    }

    cout << total_cost << endl;
    return 0;
}