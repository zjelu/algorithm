#include <iostream>
using namespace std;

int grid[5][5];
int total_count = 0;

// 判定是否有胜者
bool hasWinner() {
    // 检查行和列
    for (int i = 0; i < 5; i++) {
        if (grid[i][0] == grid[i][1] && grid[i][1] == grid[i][2] && 
            grid[i][2] == grid[i][3] && grid[i][3] == grid[i][4]) return true;
        if (grid[0][i] == grid[1][i] && grid[1][i] == grid[2][i] && 
            grid[2][i] == grid[3][i] && grid[3][i] == grid[4][i]) return true;
    }
    // 检查对角线
    if (grid[0][0] == grid[1][1] && grid[1][1] == grid[2][2] && 
        grid[2][2] == grid[3][3] && grid[3][3] == grid[4][4]) return true;
    if (grid[0][4] == grid[1][3] && grid[1][3] == grid[2][2] && 
        grid[2][2] == grid[3][1] && grid[3][1] == grid[4][0]) return true;
    
    return false;
}

// num0: 已放白棋数, num1: 已放黑棋数
void dfs(int cur, int num0, int num1) {
    // 剪枝：白棋不能超 13，黑棋不能超 12
    if (num0 > 13 || num1 > 12) return;

    if (cur == 25) {
        // 只有当棋盘全满且没有胜者时，才算一个平局情况
        if (!hasWinner()) {
            total_count++;
        }
        return;
    }

    int x = cur / 5, y = cur % 5;

    // 尝试填 0 (白棋)
    grid[x][y] = 0;
    dfs(cur + 1, num0 + 1, num1);

    // 尝试填 1 (黑棋)
    grid[x][y] = 1;
    dfs(cur + 1, num0, num1 + 1);
}

int main() {
    // 初始调用：从第0格开始，0和1的个数均为0
    dfs(0, 0, 0);
    cout << "平局的局数是: " << total_count << endl;
    return 0;
}

