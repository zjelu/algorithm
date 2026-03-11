#include <iostream>

using namespace std;

// 使用 long long 处理 10^18 级别的数据
typedef long long ll;

void solve() {
    ll n;
    int m;
    if (!(cin >> n >> m)) return;

    // length: 当前数字的位数, k: 当前长度数字的个数, curr_m: 剩余的总位数
    ll length = 1;
    ll k = m - 1; 
    ll curr_m = n;

    // 1. 定位区间：每一段贡献的位数是 k * length
    // 增加溢出检查，防止 k * length 超过 long long 最大值
    while (length <= 60 && curr_m > k * length) {
        curr_m -= k * length;
        length++;
        k *= m; 
    }

    // 2. 确定目标数字 first
    // 计算起始数字 start (如 10 进制 3 位数起始是 100)
    ll start = 1;
    for (int i = 1; i < length; i++) start *= m;

    // 计算它是该段中的第几个数 (从 0 开始计，所以用 curr_m - 1)
    ll first = start + (curr_m - 1) / length;

    // 3. 确定目标在数字中的位置 second (从左往右第几个，从 1 开始)
    int second = (curr_m - 1) % length + 1;

    // 4. 提取数位：利用“除以 m 相当于右移”的逻辑
    // 想要左起第 second 位，需要砍掉右边的 (length - second) 位
    ll temp = first;
    int right_side_count = length - second;
    
    for (int i = 0; i < right_side_count; i++) {
        temp /= m; // 在 m 进制下右移一位
    }

    // 最后取模拿到目标位
    cout << temp % m << endl;
}

int main() {
    // 优化输入输出效率
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        solve();
    }
    return 0;
}
/*以后看到这种“求 m 进制下第 n 位”的题目，
你的第一反应应该是：数值定位：用算术算出那个包含答案的 target_num。数位平移：
用 target_num / m 砍掉右边多余的位。取模输出：用 % m 拿到那个特定的数位。
“进制只是外壳，数值才是内核；除法负责移位，取模负责看位*/