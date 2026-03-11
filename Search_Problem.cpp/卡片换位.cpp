#include <iostream>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>
#include <algorithm>

using namespace std;

int bfs(string start) {
    queue<string> q;
    unordered_map<string, int> dist; // 记录状态及其对应的最少步数

    q.push(start);
    dist[start] = 0;
    int posA = start.find('A');
    int posB = start.find('B');

    // 二维坐标在 2*3 一维数组中的上下左右移动偏移量
    // 假设索引为 i，x = i / 3, y = i % 3
    int dx[] = {-1, 1, 0, 0}, dy[] = {0, 0, -1, 1};

    while (!q.empty()) {
        
        string curr = q.front();
        q.pop();
        int cur_posA=curr.find('A');
        int cur_posB=curr.find('B');


        if (cur_posA==posB && cur_posB==posA) return dist[curr];

        int step = dist[curr];
        int pos = curr.find(' '); // 找到空格位置
        int x = pos / 3, y = pos % 3;

        for (int i = 0; i < 4; i++) {
            int nx = x + dx[i], ny = y + dy[i];
            if (nx >= 0 && nx < 2 && ny >= 0 && ny < 3) {
                string next_state = curr;
                swap(next_state[pos], next_state[nx * 3 + ny]); // 移动空格

                // 如果这个状态没见过，则入队
                if (dist.find(next_state) == dist.end()) {
                    dist[next_state] = step + 1;
                    q.push(next_state);
                }
            }
        }
    }
    return -1; // 无解
}

int main()
{
  // 请在此输入您的代码
char c;
string start = "";
while (start.length() < 6) {
   c  = cin.get();
    if (c != '\n' && c != '\r') { // 排除换行符，保留空格
        start += c;
    }
}
  cout<<start<<endl;

  int result=bfs(start);
  cout<<result<<endl;
}



