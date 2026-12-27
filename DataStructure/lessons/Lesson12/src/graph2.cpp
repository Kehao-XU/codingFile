// Lesson12/src/graph2.cpp
// 四个实验：Dijkstra、Floyd、拓扑排序、关键路径（AOE）。
// 对应学案 12 第六节。
// 构建：g++ -O2 -std=c++17 src/graph2.cpp -o output/graph2.exe
//
// 练习骨架：TODO 处自己补，参考答案在 solution/graph2.cpp。

#include <algorithm>
#include <cstdio>
#include <queue>
#include <vector>

const int MAXN = 8;
const int INF = 1e9;

// ---------------- Dijkstra ----------------
// TODO: 邻接矩阵上的 Dijkstra（非负权）。从 src 出发：
//         dist[i] 初始为 w[src][i]，pre[i] 记前驱；
//         每轮从未确定集合里挑 dist 最小的点 k 加入，再用 k 松弛其他点的 dist；
//         最后按 pre 回溯打印每个终点的最短路径。
//       自测（课件图）：dist = 0 10 50 30 60，
//         到 4 的路径 0→3→2→4，到 2 的路径 0→3→2。
static void dijkstra(int n, const int w[MAXN][MAXN], int src) {
    // TODO
}

// TODO: Floyd 三重循环。d[i][j] 先初始化为边权（对角线 0），
//       外层 k、中层 i、内层 j，若 d[i][k]+d[k][j] 更小就更新。
//       自测：同上图，d[0][4] = 60，d[1][3] = 80。
static void floyd(int n, const int w[MAXN][MAXN]) {
    // TODO
}

// TODO: 拓扑排序（Kahn 算法）。统计每个顶点入度，入度为 0 的进队；
//       出队记入结果，把它所有后继的入度减一，减到 0 就进队。
//       若结果少于 n 个说明图中有环。
//       自测：边 0→1 0→2 1→3 2→3 2→4 3→5 4→5，6 个顶点 → 输出 0 1 2 3 4 5。
static void topoSort(int n, const std::vector<std::pair<int, int>> &edges) {
    // TODO
    std::vector<int> indeg(n, 0);
    std::vector<std::vector<int>> adj(n);

    for (auto& edge : edges) {
        ++indeg[edge.second];
        adj[edge.first].push_back(edge.second);
    }

    std::queue<int> q;
    for (int i = 0; i < n; ++i) {
        if (indeg[i] == 0) q.push(i);
    }
    std::vector<int> order;

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.push_back(u);
        for (int v : adj[u]) {
            if (--indeg[v] == 0) q.push(v);
        }
    }

}

// ---------------- 关键路径 ----------------
struct Act {
    int u, v, w;
};

// TODO: 关键路径。
//   1. 拓扑排序的同时顺向求事件最早时间 ve：ve[v] = max(ve[v], ve[u] + w)
//   2. 逆拓扑序求事件最迟时间 vl：vl[u] = min(vl[u], vl[v] - w)，初值取总工期
//   3. 对每个活动求 e = ve[u]、l = vl[v] - w，e == l 的就是关键活动
//      自测：下面的 AOE 图 ve = 0 3 2 6 8 9，vl = 0 4 2 6 8 9，
//            关键活动 a2 a4 a6 a7 a8，关键路径长度 9。
static void criticalPath(int n, const std::vector<Act> &acts) {
    // TODO
    std::vector<std::vector<int>> adj(n), radj(n);
    std::vector<int> indeg(n, 0), outdeg(n, 0);
    int w[n][n] = {INF};

    std::vector<int> ve(n, 0);
    for (int i = 0; i < acts.size(); ++i) {
        adj[acts[i].u].push_back(i);
        radj[acts[i].v].push_back(i);
        ++indeg[acts[i].v];
        ++outdeg[acts[i].u];
    }

    std::queue<int> q;
    for (int i = 0; i < n; ++i) {
        if (indeg[i] == 0) q.push(i);
    }

    std::vector<int> order;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.push_back(u);
        for (int id : adj[u]) {
            int v = acts[id].v;
            ve[v] = std::max(ve[v], ve[u] + acts[id].w);
            if (--indeg[v] == 0) q.push(v);
        }
    }

    int total = 0;
    for (int i = 0; i < n; ++i) {
        if (ve[i] > total) total = ve[i];
    }

    std::vector<int> vl(n, total);
    for (int oi = n - 1; oi >= 0; --oi) {
        int u = order[oi];
        for (int id : adj[u]) {
            int v = acts[id].v;
            vl[u] = std::min(vl[u], vl[v] - acts[id].w);
        }
    }

    std::vector<int> critical_act_ids;
    for(int i = 0; i < acts.size(); ++i) {
        const Act& a = acts[i];
        int e = ve[a.u];
        int l = vl[a.v] - a.w;
        if (e == l) critical_act_ids.push_back(i);
    }
}

int main() {
    // 课件里的 5 顶点有向图（0..4）
    int w[MAXN][MAXN];
    for (int i = 0; i < MAXN; ++i)
        for (int j = 0; j < MAXN; ++j)
            w[i][j] = (i == j) ? 0 : INF;

    auto setEdge = [&](int u, int v, int weight) { w[u][v] = weight; };
    setEdge(0, 1, 10);
    setEdge(0, 3, 30);
    setEdge(0, 4, 100);
    setEdge(1, 2, 50);
    setEdge(2, 4, 10);
    setEdge(3, 2, 20);
    setEdge(3, 4, 60);
    setEdge(4, 3, 20);

    std::printf("=== 实验 1：Dijkstra（非负权）===\n");
    dijkstra(5, w, 0);
    floyd(5, w);

    std::printf("\n=== 实验 2：拓扑排序（AOV）===\n");
    std::vector<std::pair<int, int>> aov = {
        {0, 1}, {0, 2}, {1, 3}, {2, 3}, {2, 4}, {3, 5}, {4, 5},
    };
    topoSort(6, aov);

    std::printf("\n=== 实验 3：关键路径（AOE）===\n");
    std::vector<Act> acts = {
        {0, 1, 3}, {0, 2, 2}, {1, 3, 2}, {2, 3, 4},
        {1, 4, 3}, {3, 4, 2}, {3, 5, 3}, {4, 5, 1},
    };
    criticalPath(6, acts);
    return 0;
}
