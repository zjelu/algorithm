#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

// 全局变量定义
int dx[] = {0, 0, 1, -1};
int dy[] = {1, -1, 0, 0};
int rows = 30;
int cols = 60;

// 修改点 1：result 使用 int& 引用传递，确保所有递归层级共享同一个计数器
void dfs(int x, int y, vector<vector<int>> &grid, int &result) {
    // 终止条件：越界判断 + 检查是否为 1
    if (x < 0 || x >= rows || y < 0 || y >= cols || grid[x][y] != 1) {
        return;
    }

    // 修改点 2：立即修改状态，防止死循环（无限递归）
    grid[x][y] = 2; 
    result++;

    for (int i = 0; i < 4; i++) {
        dfs(x + dx[i], y + dy[i], grid, result);
    }
}

int main() {
    vector<vector<int>> grid(rows, vector<int>(cols));

    // 修改点 3：使用 char 读取，完美兼容“带空格”和“不带空格”的输入
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            char ch;
            if (cin >> ch) {
                grid[i][j] = ch - '0';
            }
        }
    }

    int max_val = 0;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            // 只有当格子是 1 时，才发起新的搜索
            if (grid[i][j] == 1) {
                int current_result = 0;
                dfs(i, j, grid, current_result);
                max_val = max(max_val, current_result);
            }
        }
    }

    cout << max_val << endl;

    return 0;
}