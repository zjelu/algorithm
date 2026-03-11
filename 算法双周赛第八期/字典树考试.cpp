#include <iostream>
#include <vector>

using namespace std;

// 使用 long long 防止溢出
typedef long long ll;

int main() {
    // 加速输入输出
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    if (!(cin >> n)) return 0;

    vector<int> array(n);
    // 数组大小开到 32 比较保险
    vector<ll> result(32, 0); 

    for (int i = 0; i < n; i++) {
        cin >> array[i];
    }

    for (int num : array) {
        // 10^9 小于 2^30，所以循环到 29 即可，这里写 30 也没问题
        for (int j = 0; j < 30; j++) {
            if ((num >> j) & 1) {
                result[j]++;
            }
        }
    }

    ll final_sum = 0;
    for (int k = 0; k < 30; k++) {
        // 组合数计算过程也会溢出，所以 result 本身或计算过程要转 ll
        if (result[k] >= 2) {
            final_sum += (result[k] * (result[k] - 1)) / 2;
        }
    }

    cout << final_sum << endl;

    return 0;
}