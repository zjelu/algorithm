/*
有一个 
m×m 的棋盘，棋盘上每一个格子可能是红色、黄色或没有任何颜色的。你现在要从棋盘的最左上角走到棋盘的最右下角。
任何一个时刻，你所站在的位置必须是有颜色的（不能是无色的），你只能向上、下、左、右四个方向前进。当你从一个格子走向另一个格子时，
如果两个格子的颜色相同，那你不需要花费金币；如果不同，则你需要花费 1 个金币。另外，你可以花费 2 个金币施展魔法让下一个无色格子暂时变为你指定的颜色。
但这个魔法不能连续使用，而且这个魔法的持续时间很短，也就是说，如果你使用了这个魔法，走到了这个暂时有颜色的格子上，你就不能继续使用魔法；只有当你离开这个位置，
走到一个本来就有颜色的格子上的时候，你才能继续使用这个魔法，而当你离开了这个位置（施展魔法使得变为有颜色的格子）时，这个格子恢复为无色。
现在你要从棋盘的最左上角，走到棋盘的最右下角，求花费的最少金币是多少？
*/


#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int INF = 0x3f3f3f3f;
int M, N, ans = INF;
int grid[105][105];
int memo[105][105][2]; // 0: 正常到达, 1: 魔法到达

int dx[] = {1, 0, -1, 0};
int dy[] = {0, 1, 0, -1};

// x, y: 坐标; cost: 当前累计金币; magic: 当前是否站在魔法格; color: 当前格颜色
void dfs(int x, int y, int cost, bool magic, int color) {
    // 1. 最优性剪枝：如果当前花费已经超过了已知最小花费，直接回溯
    if (cost >= memo[x][y][magic]) return;
    
    // 更新备忘录：记录到达该状态的最小代价
    memo[x][y][magic] = cost;

    // 2. 终止条件
    if (x == M && y == M) {
        ans = min(ans, cost);
        return;
    }

    // 3. 遍历四个方向
    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];

        if (nx < 1 || nx > M || ny < 1 || ny > M) continue;

        if (grid[nx][ny] != -1) {
            // 目标格有颜色
            int next_cost = (grid[nx][ny] == color ? 0 : 1);
            dfs(nx, ny, cost + next_cost, false, grid[nx][ny]);
        } 
        else if (!magic) {
            
            dfs(nx, ny, cost + 2, true, color);
        }
    }
}

int main() {
    cin >> M >> N;
    // 初始化网格为无色（-1）
    for (int i = 1; i <= M; i++) {
        for (int j = 1; j <= M; j++) grid[i][j] = -1;
    }
    // 初始化备忘录为无穷大
    for (int i = 1; i <= M; i++) {
        for (int j = 1; j <= M; j++) memo[i][j][0] = memo[i][j][1] = INF;
    }

    for (int i = 0; i < N; i++) {
        int x, y, c;
        cin >> x >> y >> c;
        grid[x][y] = c; // 0红色, 1黄色
    }

    // 起点必有颜色， magic=false
    dfs(1, 1, 0, false, grid[1][1]);

    if (ans == INF) cout << -1 << endl;
    else cout << ans << endl;

    return 0;
}