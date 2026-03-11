#include <iostream>
#include <vector>

using namespace std;

const int MAXN = 100005;
long long tree[MAXN * 4]; // 记得开 4 倍空间
long long lazy[MAXN * 4];
int arr[MAXN];

// 下传标记函数：线段树最容易出错的地方
void push_down(int node, int start, int end) {
    if (lazy[node] != 0) {
        int mid = (start + end) / 2;
        int left = node * 2;
        int right = node * 2 + 1;

        // 核心：不仅要传标记，还要更新子节点的值！
        tree[left] += lazy[node] * (mid - start + 1);
        tree[right] += lazy[node] * (end - mid);

        lazy[left] += lazy[node];
        lazy[right] += lazy[node];

        lazy[node] = 0; // 清空父节点标记
    }
}

void build(int node, int start, int end) {
    lazy[node] = 0; // 初始化标记
    if (start == end) {
        tree[node] = arr[start];
        return;
    }
    int mid = (start + end) / 2;
    build(node * 2, start, mid);
    build(node * 2 + 1, mid + 1, end);
    tree[node] = tree[node * 2] + tree[node * 2 + 1];
}

void update(int node, int start, int end, int L, int R, int val) {
    if (R < start || end < L) return;
    if (L <= start && end <= R) {
        tree[node] += (long long)val * (end - start + 1);
        lazy[node] += val;
        return;
    }
    // 凡是涉及往下走的操作，必须先 push_down
    push_down(node, start, end);
    int mid = (start + end) / 2;
    update(node * 2, start, mid, L, R, val);
    update(node * 2 + 1, mid + 1, end, L, R, val);
    tree[node] = tree[node * 2] + tree[node * 2 + 1]; // Push Up
}

long long query(int node, int start, int end, int L, int R) {
    if (R < start || end < L) return 0;
    if (L <= start && end <= R) return tree[node];
    
    push_down(node, start, end);
    int mid = (start + end) / 2;
    return query(node * 2, start, mid, L, R) + 
           query(node * 2 + 1, mid + 1, end, L, R);
}

int main() {
    // 示例用法
    int n = 5;
    for(int i=1; i<=n; i++) arr[i] = i; // 1, 2, 3, 4, 5
    
    build(1, 1, n);
    cout << "Initial Sum [1,5]: " << query(1, 1, n, 1, 5) << endl; // 15
    
    update(1, 1, n, 1, 3, 10); // [1,3] 各加 10，和增加 30
    cout << "After update Sum [1,5]: " << query(1, 1, n, 1, 5) << endl; // 45
    
    return 0;
}