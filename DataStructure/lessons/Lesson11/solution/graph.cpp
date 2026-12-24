// Lesson11/src/graph.cpp
// 四个实验：邻接表、DFS/BFS 遍历、连通分量、最小生成树（Prim 与 Kruskal）。
// 对应学案 11 第六节。
// 构建：g++ -O2 -std=c++17 src/graph.cpp -o output/graph.exe

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <queue>
#include <vector>

const int MAXN = 8;
const int INF = 1e9;

// ---------------- 邻接矩阵 / 邻接表 ----------------
int n = 6;
int w[MAXN][MAXN];                 // 0 表示无边
std::vector<int> adj[MAXN];        // 邻接表（存邻居，按编号排序）

struct Edge { int u, v, w; };
std::vector<Edge> edges;

static void addEdge(int u, int v, int weight) {
    w[u][v] = w[v][u] = weight;
    adj[u].push_back(v);
    adj[v].push_back(u);
    edges.push_back({u, v, weight});
}

static void printAdjList() {
    for (int i = 0; i < n; ++i) {
        std::sort(adj[i].begin(), adj[i].end());
        std::printf("%d:", i);
        for (int j : adj[i]) std::printf(" %d(%d)", j, w[i][j]);
        std::printf("\n");
    }
}

// ---------------- DFS / BFS ----------------
static bool seen[MAXN];
static std::vector<int> dfsOrder, bfsOrder;

static void dfs(int u) {
    seen[u] = true;
    dfsOrder.push_back(u);
    for (int v : adj[u])
        if (!seen[v]) dfs(v);
}

static void bfs(int start) {
    std::queue<int> q;
    std::memset(seen, 0, sizeof(seen));
    q.push(start);
    seen[start] = true;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        bfsOrder.push_back(u);
        for (int v : adj[u]) {
            if (!seen[v]) {
                seen[v] = true;
                q.push(v);
            }
        }
    }
}

// ---------------- Prim ----------------
static void prim(int start) {
    std::vector<int> low(n, INF), from(n, -1);
    std::vector<bool> used(n, false);
    low[start] = 0;
    int total = 0;

    std::printf("Prim：");
    for (int k = 0; k < n; ++k) {
        int u = -1;
        for (int i = 0; i < n; ++i)
            if (!used[i] && (u == -1 || low[i] < low[u])) u = i;
        used[u] = true;
        total += low[u];
        if (from[u] != -1) std::printf(" %d-%d(%d)", from[u], u, low[u]);

        for (int v = 0; v < n; ++v) {
            if (!used[v] && w[u][v] && w[u][v] < low[v]) {
                low[v] = w[u][v];
                from[v] = u;
            }
        }
    }
    std::printf("  总权值 %d\n", total);
}

// ---------------- Kruskal（并查集） ----------------
struct DSU {
    int p[MAXN];
    explicit DSU(int cnt) { for (int i = 0; i < cnt; ++i) p[i] = i; }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        p[a] = b;
        return true;
    }
};

static void kruskal() {
    std::vector<Edge> es = edges;
    std::sort(es.begin(), es.end(), [](const Edge &a, const Edge &b) {
        return a.w != b.w ? a.w < b.w : (a.u != b.u ? a.u < b.u : a.v < b.v);
    });

    DSU d(n);
    int total = 0, picked = 0;
    std::printf("Kruskal：");
    for (const Edge &e : es) {
        if (d.unite(e.u, e.v)) {
            std::printf(" %d-%d(%d)", e.u, e.v, e.w);
            total += e.w;
            if (++picked == n - 1) break;
        }
    }
    std::printf("  总权值 %d\n", total);
}

// ---------------- 连通分量 ----------------
static int countComponents(int nodeCount, const std::vector<std::pair<int, int>> &edgeList) {
    std::vector<std::vector<int>> g(nodeCount);
    for (auto &e : edgeList) {
        g[e.first].push_back(e.second);
        g[e.second].push_back(e.first);
    }
    std::vector<bool> vis(nodeCount, false);
    int comps = 0;
    for (int i = 0; i < nodeCount; ++i) {
        if (vis[i]) continue;
        ++comps;
        std::queue<int> q;
        q.push(i);
        vis[i] = true;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : g[u])
                if (!vis[v]) { vis[v] = true; q.push(v); }
        }
    }
    return comps;
}

int main() {
    // 6 顶点带权图（10 条边）：0-1(6) 0-2(1) 0-3(5) 1-2(5) 1-4(3)
    //                           2-3(5) 2-4(6) 2-5(4) 3-5(2) 4-5(6)
    addEdge(0, 1, 6);
    addEdge(0, 2, 1);
    addEdge(0, 3, 5);
    addEdge(1, 2, 5);
    addEdge(1, 4, 3);
    addEdge(2, 3, 5);
    addEdge(2, 4, 6);
    addEdge(2, 5, 4);
    addEdge(3, 5, 2);
    addEdge(4, 5, 6);

    std::printf("=== 实验 1：邻接表（顶点 0..5）===\n");
    printAdjList();

    std::printf("\n=== 实验 2：DFS 与 BFS（从 0 出发）===\n");
    std::memset(seen, 0, sizeof(seen));
    dfs(0);
    bfs(0);
    std::printf("DFS：");
    for (int v : dfsOrder) std::printf("%d ", v);
    std::printf("\nBFS：");
    for (int v : bfsOrder) std::printf("%d ", v);
    std::printf("\n");

    std::printf("\n=== 实验 3：连通分量 ===\n");
    // 8 个顶点：1-2-3 一串，4-5 一对，6-7 一对，8 孤立
    std::vector<std::pair<int, int>> compEdges = {{0, 1}, {1, 2}, {3, 4}, {5, 6}};
    std::printf("边：0-1 1-2 3-4 5-6，顶点 0..7 → 连通分量个数 = %d\n",
                countComponents(8, compEdges));

    std::printf("\n=== 实验 4：最小生成树 ===\n");
    prim(0);
    kruskal();
    return 0;
}
