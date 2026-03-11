#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>

using namespace std;

bool check(const vector<int>& a, int n) {
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if ((long long)a[i-1] * a[j-1] > (long long)i * j + n) return false;
        }
    }
    return true;
}

int main() {
    for (int n = 1; n <= 12; n++) {
        vector<int> a(n);
        iota(a.begin(), a.end(), 1);
        int count = 0;
        do {
            if (check(a, n)) count++;
        } while (next_permutation(a.begin(), a.end()));
        cout << "n=" << n << ", count=" << count << endl;
    }
    return 0;
}