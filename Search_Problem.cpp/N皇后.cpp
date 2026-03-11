#include <iostream>
#include <vector>
using namespace std;

int N;
int ans = 0;

// 检查在 (row, col) 放皇后是否合法
bool valid(int row, int col, vector<vector<bool>>& board)
{
    // 检查同一列
    for (int i = 0; i < row; i++)
        if (board[i][col]) return false;

    // 检查左上对角线
    for (int i = row - 1, j = col - 1; i >= 0 && j >= 0; i--, j--)
        if (board[i][j]) return false;

    // 检查右上对角线
    for (int i = row - 1, j = col + 1; i >= 0 && j < N; i--, j++)
        if (board[i][j]) return false;

    return true;
}

void dfs(int row, vector<vector<bool>>& board)
{
    // 所有行都成功放置
    if (row == N) {
        ans++;
        return;
    }

    // 尝试当前行的每一列
    for (int col = 0; col < N; col++) {
        if (!valid(row, col, board)) continue;

        board[row][col] = true;     // 放皇后
        dfs(row + 1, board);        // 下一行
        board[row][col] = false;    // 回溯
    }
}

int main()
{
    cin >> N;
    vector<vector<bool>> board(N, vector<bool>(N, false));
    dfs(0, board);
    cout << ans << endl;
    return 0;
}