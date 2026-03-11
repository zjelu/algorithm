#include <iostream>
#include<vector>
using namespace std;
int dx[]={0,1,1,1,0,-1,-1,-1};
int dy[]={1,1,0,-1,-1,-1,0,1};
vector<int>path;
bool has_edge[20][20][20][20]; // 记录 (x1,y1) 到 (x2,y2) 是否有连线
vector<vector<int>>vis;
vector<vector<int>>g;
void dfs(int x, int y, int value, int num,int N,int K) {
    // 3. 到达终点且步数满足 N*N
    if (x == N - 1 && y == N - 1) {
        if (num == N * N) {
            for(int i=0;i<num-1;i++)
            {
                cout<<path[i]<<(i==num-1 ? " ":"");
            }
            exit(0);
        }
        return;
    }

    for (int i = 0; i < 8; i++) {
        int nx = x + dx[i], ny = y + dy[i];
        
        // 4. 边界检查使用 < N 
        if (nx >= 0 && nx < N && ny >= 0 && ny < N && !vis[nx][ny] && g[nx][ny] == (value + 1) % K) {
            // 5. 交叉判定逻辑
            if (i % 2 != 0 && (has_edge[x][ny][nx][y] || has_edge[nx][y][x][ny])) continue;

            vis[nx][ny] = 1;
            has_edge[x][y][nx][ny] = true; // 标记这条边
            path.push_back(i);
            
            dfs(nx, ny, g[nx][ny], num + 1,N,K); // 使用 num + 1
            
            // 6. 回溯
            path.pop_back();
            has_edge[x][y][nx][ny] = false;
            vis[nx][ny] = 0;
        }
    }
}  
int main()
{
  // 请在此输入您的代码
  int N,K;
  cin>>N>>K;
  g.assign(N, vector<int>(N, 0));
  vis.assign(N, vector<int>(N, 0));
  for(int i=0;i<N;i++)
    for(int j=0;j<N;j++)
    {
        cin>>g[i][j];
    }

dfs(0,0,g[0][0],1,N,K);
  return 0;
}