// Lesson12/src/graph2.cpp
// 四个实验：Dijkstra、Floyd、拓扑排序、关键路径（AOE）。
// 对应学案 12 第六节。
// 构建：g++ -O2 -std=c++17 src/graph2.cpp -o output/graph2.exe

#include <algorithm>
#include <cstdio>
#include <queue>
#include <vector>

const int MAXN = 8;
const int INF = 1e9;

// ---------------- Dijkstra ----------------
// w[i][j] = INF 表示无边，w[i][i] = 0
static void dijkstra(int n, const int w[MAXN][MAXN], int src) {
    int dist[MAXN], pre[MAXN];
    bool used[MAXN] = {false};
    for (int i = 0; i < n; ++i) {
        dist[i] = w[src][i];
        pre[i] = (w[src][i] < INF && i != src) ? src : -1;
    }
    dist[src] = 0;
    used[src] = true;

    for (int iter = 0; iter < n - 1; ++iter) {
        int k = -1;
        for (int i = 0; i < n; ++i)
            if (!used[i] && (k == -1 || dist[i] < dist[k])) k = i;
        if (k == -1 || dist[k] >= INF) break;
        used[k] = true;
        for (int j = 0; j < n; ++j) {
            if (!used[j] && w[k][j] < INF && dist[k] + w[k][j] < dist[j]) {
                dist[j] = dist[k] + w[k][j];
                pre[j] = k;
            }
        }
    }

    std::printf("Dijkstra（源点 %d）：\n", src);
    for (int i = 0; i < n; ++i) {
        std::printf("  dist[%d] = %d", i, dist[i]);
        if (dist[i] >= INF) { std::printf("（不可达）\n"); continue; }
        std::vector<int> path;
        for (int p = i; p != -1; p = pre[p]) path.push_back(p);
        std::reverse(path.begin(), path.end());
        std::printf("  路径：");
        for (std::size_t j = 0; j < path.size(); ++j)
            std::printf("%s%d", j ? "→" : "", path[j]);
        std::printf("\n");
    }
}

// ---------------- Floyd ----------------
static void floyd(int n, const int w[MAXN][MAXN]) {
    int d[MAXN][MAXN];
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            d[i][j] = (i == j) ? 0 : w[i][j];

    for (int k = 0; k < n; ++k)
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                if (d[i][k] < INF && d[k][j] < INF && d[i][k] + d[k][j] < d[i][j])
                    d[i][j] = d[i][k] + d[k][j];

    std::printf("\nFloyd 全源最短路矩阵：\n");
    for (int i = 0; i < n; ++i) {
        std::printf("  ");
        for (int j = 0; j < n; ++j) {
            if (d[i][j] >= INF) std::printf("  INF");
            else std::printf(" %4d", d[i][j]);
        }
        std::printf("\n");
    }
}

// ---------------- 拓扑排序 ----------------
static void topoSort(int n, const std::vector<std::pair<int, int>> &edges) {
    std::vector<std::vector<int>> adj(n);
    std::vector<int> indeg(n, 0);
    for (auto &e : edges) {
        adj[e.first].push_back(e.second);
        ++indeg[e.second];
    }
    std::queue<int> q;
    for (int i = 0; i < n; ++i)
        if (indeg[i] == 0) q.push(i);

    std::vector<int> order;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.push_back(u);
        for (int v : adj[u])
            if (--indeg[v] == 0) q.push(v);
    }

    std::printf("\n拓扑排序：");
    if (static_cast<int>(order.size()) != n) {
        std::printf("图中有环，无法完成拓扑排序\n");
        return;
    }
    for (int v : order) std::printf("%d ", v);
    std::printf("\n");
}

// ---------------- 关键路径 ----------------
struct Act {
    int u, v, w;
};

static void criticalPath(int n, const std::vector<Act> &acts) {
    std::vector<std::vector<int>> adj(n), radj(n);
    std::vector<int> indeg(n, 0), outdeg(n, 0);
    for (std::size_t i = 0; i < acts.size(); ++i) {
        adj[acts[i].u].push_back(static_cast<int>(i));
        radj[acts[i].v].push_back(static_cast<int>(i));
        ++indeg[acts[i].v];
        ++outdeg[acts[i].u];
    }

    // 1. 拓扑序，并顺向算 ve
    std::queue<int> q;
    for (int i = 0; i < n; ++i)
        if (indeg[i] == 0) q.push(i);

    std::vector<int> order;
    std::vector<int> ve(n, 0);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.push_back(u);
        for (int id : adj[u]) {
            int v = acts[id].v;
            if (ve[u] + acts[id].w > ve[v]) ve[v] = ve[u] + acts[id].w;
            if (--indeg[v] == 0) q.push(v);
        }
    }

    // 2. 逆拓扑序算 vl
    int total = 0;
    for (int i = 0; i < n; ++i)
        if (ve[i] > total) total = ve[i];

    std::vector<int> vl(n, total);
    for (int oi = n - 1; oi >= 0; --oi) {
        int u = order[oi];
        for (int id : adj[u]) {
            int v = acts[id].v;
            if (vl[v] - acts[id].w < vl[u]) vl[u] = vl[v] - acts[id].w;
        }
    }

    std::printf("\n关键路径：\n");
    std::printf("  事件最早时间 ve：");
    for (int i = 0; i < n; ++i) std::printf("%d ", ve[i]);
    std::printf("\n  事件最迟时间 vl：");
    for (int i = 0; i < n; ++i) std::printf("%d ", vl[i]);
    std::printf("\n  关键活动（e == l）：");

    for (std::size_t id = 0; id < acts.size(); ++id) {
        int e = ve[acts[id].u];
        int l = vl[acts[id].v] - acts[id].w;
        if (e == l)
            std::printf("a%zu(%d→%d,%d) ", id + 1, acts[id].u, acts[id].v, acts[id].w);
    }
    std::printf("\n  关键路径长度 = %d\n", total);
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
