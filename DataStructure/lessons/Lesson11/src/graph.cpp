// Lesson11/src/graph.cpp
// 四个实验：邻接表、DFS/BFS 遍历、连通分量、最小生成树（Prim 与 Kruskal）。
// 对应学案 11 第六节。
// 构建：g++ -O2 -std=c++17 src/graph.cpp -o output/graph.exe
//
// 练习骨架：TODO 处自己补，参考答案在 solution/graph.cpp。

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

// TODO: 深度优先搜索，从 u 出发。先标记 u 并记入 dfsOrder，
//       然后按 adj[u] 的顺序访问所有没见过的邻居（递归）。
//       自测：这个图从 0 出发应得到 0 1 2 3 5 4（先走编号小的）。
static void dfs(int u) {
    // TODO
}

// TODO: 广度优先搜索，从 start 出发，用队列。标记数组 seen 先清零。
//       自测：从 0 出发应得到 0 1 2 3 4 5。
static void bfs(int start) {
    // TODO
}

// ---------------- Prim ----------------
// TODO: 邻接矩阵上的 Prim 算法，从 start 开始。
//       维护 low[v]（v 到当前生成树的最小边权）和 from[v]（这条边从谁连过来）。
//       每轮挑一个未加入且 low 最小的顶点，累加权值并打印 from-u(权值)，
//       再用它去更新其他顶点的 low。
//       自测：这个图从 0 出发，总权值 15（第一轮选出 0-2(1)）。
static void prim(int start) {
    // TODO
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

// TODO: Kruskal 算法。把 edges 按权值从小到大排序，
//       依次尝试每条边：两端不在同一并查集就选它并合并，直到选满 n-1 条。
//       自测：这个图总权值 15（第一条选的是 0-2(1)）。
static void kruskal() {
    // TODO
}

// ---------------- 连通分量 ----------------
// TODO: 统计无向图的连通分量个数。对每个未访问的顶点做一次 BFS/DFS，
//       连通分量数加一。
//       自测：8 个顶点、边 0-1 1-2 3-4 5-6 → 4 个分量（0/1/2、3/4、5/6、7）。
static int countComponents(int nodeCount, const std::vector<std::pair<int, int>> &edgeList) {
    // TODO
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
