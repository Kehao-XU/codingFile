// Lab11-03.cpp — 连接所有点的最小费用
//
// 题目：给 n 个二维点，连接两点 (xi,yi) 与 (xj,yj) 的费用是曼哈顿距离
//       |xi-xj| + |yi-yj|。求把所有点连成一棵树的最小总费用。
// 示例：points = [[0,0],[2,2],[3,10],[5,2],[7,0]] → 20
//
// 思路：完全图上的最小生成树，边权是曼哈顿距离。点只有几百个时，
//       Prim 算法用邻接矩阵（这里连矩阵都不存，直接算距离）最省事：
//       每轮挑一个离当前生成树最近的未访问点，加入并把总费用累加，
//       再用它去更新其他点的最近距离。
//
// 复杂度：时间 O(n²)，空间 O(n)。比建出 n² 条边再 Kruskal 更省内存。
//
// 测试用例（对应 main 里的 3 组）：
//   1) [[0,0],[2,2],[3,10],[5,2],[7,0]] → 20
//   2) [[3,12],[-2,5],[-4,1]]           → 18
//   3) [[0,0]]                          → 0   （只有一个点，不需要连）

#include <climits>
#include <cstdio>
#include <cstdlib>
#include <vector>

static int manhattan(const std::vector<int> &a, const std::vector<int> &b) {
    return std::abs(a[0] - b[0]) + std::abs(a[1] - b[1]);
}

int minCostConnectPoints(const std::vector<std::vector<int>> &points) {
    int n = static_cast<int>(points.size());
    if (n <= 1) return 0;

    std::vector<int> dist(n, INT_MAX);   // 各点到当前生成树的最短距离
    std::vector<bool> used(n, false);
    dist[0] = 0;

    int total = 0;
    for (int round = 0; round < n; ++round) {
        int u = -1;                       // 挑一个未访问且距离最小的点
        for (int i = 0; i < n; ++i) {
            if (!used[i] && (u == -1 || dist[i] < dist[u])) u = i;
        }

        used[u] = true;
        total += dist[u];                 // 这条边加入生成树

        for (int v = 0; v < n; ++v) {     // 用 u 去松弛其他点
            if (used[v]) continue;
            int d = manhattan(points[u], points[v]);
            if (d < dist[v]) dist[v] = d;
        }
    }
    return total;
}

static void check(int id, const std::vector<std::vector<int>> &points, int expect) {
    int got = minCostConnectPoints(points);
    std::printf("用例 %d: 得到 %d，期望 %d  %s\n",
                id, got, expect, got == expect ? "OK" : "FAIL");
}

int main() {
    check(1, {{0, 0}, {2, 2}, {3, 10}, {5, 2}, {7, 0}}, 20);
    check(2, {{3, 12}, {-2, 5}, {-4, 1}}, 18);
    check(3, {{0, 0}}, 0);
    return 0;
}
