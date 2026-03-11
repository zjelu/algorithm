#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;
void trim(vector<int> &A) {
    while (A.size() > 1 && A.back() == 0) A.pop_back();
}

vector<int> add(vector<int> &A, vector<int> &B) {
    vector<int> C;
    int t = 0;
    for (int i = 0; i < A.size() || i < B.size() || t; i++) {
        if (i < A.size()) t += A[i];
        if (i < B.size()) t += B[i];
        C.push_back(t % 10);
        t /= 10;
    }
    return C;
}

vector<int> sub(vector<int> &A, vector<int> &B) {
    vector<int> C;
    for (int i = 0, t = 0; i < A.size(); i++) {
        t = A[i] - t;
        if (i < B.size()) t -= B[i];
        C.push_back((t + 10) % 10);
        if (t < 0) t = 1; // 向高位借位
        else t = 0;
    }
    trim(C);
    return C;
}

vector<int> mul(vector<int> &A, int b) {
    vector<int> C;
    long long t = 0; // 使用 long long 防止乘法溢出
    for (int i = 0; i < A.size() || t; i++) {
        if (i < A.size()) t += (long long)A[i] * b;
        C.push_back(t % 10);
        t /= 10;
    }
    trim(C);
    return C;
}

int main() {
    string s = "123456789123456789"; // 假设这是去掉小数点后的 d
    vector<int> A;
    for (int i = s.size() - 1; i >= 0; i--) A.push_back(s[i] - '0');

    int n = 100;
    // 循环 n 次乘 2
    for (int i = 0; i < n; i++) {
        A = mul(A, 2);
    }

    // 打印结果
    for (int i = A.size() - 1; i >= 0; i--) cout << A[i];
    return 0;
}