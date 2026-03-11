#include <iostream>
#include <vector>
#include <map>

using namespace std;

typedef long long ll;
const ll MOD = 1e9 + 7;

// ==================== [核心工具箱] ====================

// 1. 快速幂: a^b % m
ll qpow(ll a, ll b, ll m = MOD) {
    ll res = 1;
    a %= m;
    while (b > 0) {
        if (b % 2 == 1) res = (res * a) % m;
        a = (a * a) % m;
        b /= 2;
    }
    return res;
}

// 2. 费马小定理求逆元 (前提: m 为质数)
ll inv(ll a, ll m = MOD) {
    return qpow(a, m - 2, m);
}

// 3. 质因数分解: 返回 {质因子: 指数} 的映射
vector<pair<ll, int>> decompose(ll n) {
    vector<pair<ll, int>> factors;
    for (ll i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            int cnt = 0;
            while (n % i == 0) {
                cnt++, n /= i;
            }
            factors.push_back({i, cnt});
        }
    }
    if (n > 1) factors.push_back({n, 1});
    return factors;
}

const int MAXN = 1000005; // 根据题目范围调整，通常是 1e6 或 5e6
int primes[MAXN], cnt = 0; // 存储筛出来的质数
bool is_prime[MAXN];       // 标记是否为质数

void sieve(int n) {
    fill(is_prime + 2, is_prime + n + 1, true); // 初始化，2及以上先设为 true
    for (int i = 2; i <= n; i++) {
        if (is_prime[i]) {
            primes[cnt++] = i; // 发现质数
        }
        for (int j = 0; j < cnt && i * primes[j] <= n; j++) {
            is_prime[i * primes[j]] = false; // 标记合数
            // 核心语句：保证每个合数只被其最小质因子筛掉一次
            if (i % primes[j] == 0) break; 
        }
    }
}
//以求 欧拉函数 $\phi(n)$ 为例，只需在模板中加几行：
int phi[MAXN];
void sieve_phi(int n) {
    phi[1] = 1;
    fill(is_prime + 2, is_prime + n + 1, true);
    for (int i = 2; i <= n; i++) {
        if (is_prime[i]) {
            primes[cnt++] = i;
            phi[i] = i - 1; // 质数 p 的 phi(p) = p-1
        }
        for (int j = 0; j < cnt && i * primes[j] <= n; j++) {
            is_prime[i * primes[j]] = false;
            if (i % primes[j] == 0) {
                // i 包含 primes[j]，利用递推性质
                phi[i * primes[j]] = phi[i] * primes[j]; 
                break;
            }
            // i 与 primes[j] 互质，利用积性函数性质：f(ab) = f(a) * f(b)
            phi[i * primes[j]] = phi[i] * (primes[j] - 1);
        }
    }
}

// ==================== [题目封装区] ====================

// 题目 1: 赛博奴隶主 (约数 k 次方和)
void solve_divisors_sum() {
    ll n, k;
    if (!(cin >> n >> k)) return;
    
    auto factors = decompose(n);
    ll ans = 1;
    
    for (auto& f : factors) {
        ll p = f.first;
        int a = f.second;
        ll pk = qpow(p, k); // base = p^k
        
        if (pk % MOD == 1) {
            ans = ans * (a + 1) % MOD;
        } else {
            ll num = (qpow(pk, a + 1) - 1 + MOD) % MOD;
            ll den_inv = inv(pk - 1);
            ans = ans * num % MOD * den_inv % MOD;
        }
    }
    cout << ans << endl;
}

// 题目 2: 另一道数论题示例
void solve_other_problem() {
    // 你的逻辑...
}

// ==================== [主函数] ====================

int main() {
    // 比赛时只需切换这里的函数调用
    solve_divisors_sum();
    // solve_other_problem();
    
    return 0;
}