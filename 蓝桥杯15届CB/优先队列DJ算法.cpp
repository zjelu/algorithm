#include <iostream>
#include <vector>
#include <queue>
#include <functional>

using namespace std;

// 定义无穷大
const int INF = 1e9;

// 结构体：表示边 (目标节点, 权值)
struct Edge {
    int to;
    int weight;
};

// 结构体：用于优先队列的元素 (到该点的距离, 该点的编号)
struct Node {
    int dist;
    int u;
    // 优先队列需要比较算子，距离小的优先级高
    bool operator>(const Node& other) const {
        return dist > other.dist;
    }
};

void dijkstra(int start, int n, const vector<vector<Edge>>& adj) {
    // 距离数组，初始化为无穷大
    vector<int> dist(n + 1, INF);
    // 访问标记，确定该点是否已“转正” (贪心性质的体现)
    vector<bool> visited(n + 1, false);

    // 小顶堆：priority_queue<类型, 容器, 比较器>
    priority_queue<Node, vector<Node>, greater<Node>> pq;

    dist[start] = 0;
    pq.push({0, start});

    while (!pq.empty()) {
        // 1. 贪心选择：取出当前距离最短的点
        int u = pq.top().u;
        int d = pq.top().dist;
        pq.pop();

        // 如果这个点已经处理过，直接跳过
        if (visited[u]) continue;
        visited[u] = true;

        // 2. 松弛操作：遍历 u 的所有邻居 v
        for (const auto& edge : adj[u]) {
            int v = edge.to;
            int weight = edge.weight;

            // 如果通过 u 到达 v 的路径更短
            if (dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight; // 更新距离
                pq.push({dist[v], v});      // 将更短的路径放入堆中
            }
        }
    }

    // 打印结果
    for (int i = 1; i <= n; i++) {
        cout << "到节点 " << i << " 的最短距离是: " << (dist[i] == INF ? -1 : dist[i]) << endl;
    }
}