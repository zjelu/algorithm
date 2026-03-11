#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// data 传入引用避免拷贝，x 是当前检查的学生人数
bool check(int x, int k, double T, const vector<int>& data) {
    if (x < k) return false;

    // 1. 提取前 x 个成绩并排序
    // 技巧：为了让方差最小，选出的 k 个数在排序后一定是连续的
    vector<int> sub(data.begin(), data.begin() + x);
    sort(sub.begin(), sub.end());

    // 2. 使用滑动窗口计算方差
    // 维护窗口内的和以及平方和
    long long sum = 0;
    long long sum2 = 0;

    for (int i = 0; i < x; i++) {
        sum += sub[i];
        sum2 += (long long)sub[i] * sub[i];

        // 当窗口长度达到 k 时开始计算
        if (i >= k) {
            sum -= sub[i - k];
            sum2 -= (long long)sub[i - k] * sub[i - k];
        }

        if (i >= k - 1) {
            // 方差公式变形：E[X^2] - (E[X])^2
            double avg = (double)sum / k;
            double variance = (double)sum2 / k - avg * avg;
            if (variance < T) return true;
        }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, k;
    double t;
    if (!(cin >> n >> k >> t)) return 0;

    vector<int> data(n);
    for (int i = 0; i < n; i++) {
        cin >> data[i];
    }

    // --- 二分搜索核心 ---
    int left = k, right = n;
    int ans = -1;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (check(mid, k, t, data)) {
            ans = mid;      // 当前人数可行，尝试更小的人数
            right = mid - 1;
        } else {
            left = mid + 1; // 当前人数不行，增加检查人数
        }
    }

    cout << ans << endl;
    return 0;
}