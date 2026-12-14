// lab12-02.cpp — 城市间货物运输
//
// 题目：n 个城市（1..n），m 条单向道路，每条 s -> t 的权值为 v（可正可负）。
//       求从 src 到 dst、最多经过 k 个中转城市的最低总成本；走不到输出 unreachable。
//       「经过 k 个城市」指路径上除起点和终点之外的城市数，也就是最多走 k+1 条边。
//
// 思路：边权可能为负，不能 Dijkstra；而路径边数被限制在 k+1 以内，也不会陷入负环，
//       所以按「边数」做分层 Bellman-Ford：
//         dist[j][v] = 恰好用 j 条边从 src 到 v 的最小成本
//       每一层用上一层的值松弛所有边，转移是 dist[j][v] = min(dist[j-1][u] + w(u,v))。
//       答案取 j = 1..k+1 中 dist[j][dst] 的最小值。
//       用两个一维数组滚动，空间 O(n)。
//
// 复杂度：时间 O((k+1)·m)，空间 O(n)。n ≤ 1000、m ≤ 10000，完全够用。
//
// 测试用例（对应 main 里的 4 组）：
//   1) 题目样例：6 个城市 7 条边，2 → 6，k=1            → 0（2→5→6，2 + (-2)）
//   2) 3 个城市：1→3 权 5，1→2 权 -10，2→3 权 1，k=1     → -9（1→2→3）
//      同样数据 k=0（不许中转）                            → 5（只能走直连）
//   3) 4 个城市只有 1→2，问 1 → 4，k=5                   → unreachable
//   4) src == dst                                        → 0（一步不走）

#include <algorithm>
#include <climits>
#include <cstdio>
#include <string>
#include <vector>

struct Edge {
    int u, v, w;
};

static const long long INF = LLONG_MAX / 4;

// 返回最低成本，走不到返回 INF
static long long shortestWithLimit(int n, const std::vector<Edge> &edges,
                                   int src, int dst, int k) {
    std::vector<long long> prev(n + 1, INF), cur(n + 1, INF);
    prev[src] = 0;

    long long best = (src == dst) ? 0 : INF;

    for (int step = 1; step <= k + 1; ++step) {   // 最多 k+1 条边
        std::fill(cur.begin(), cur.end(), INF);
        bool any = false;
        for (const Edge &e : edges) {
            if (prev[e.u] >= INF) continue;
            long long cand = prev[e.u] + e.w;
            if (cand < cur[e.v]) { cur[e.v] = cand; any = true; }
        }
        if (!any) break;                          // 这一层已经没有可达的点，后面也不会有
        if (cur[dst] < best) best = cur[dst];
        prev.swap(cur);
    }
    return best;
}

static void run(int id, int n, const std::vector<Edge> &edges,
                int src, int dst, int k, const std::string &expect) {
    long long got = shortestWithLimit(n, edges, src, dst, k);
    std::string text = (got >= INF) ? "unreachable" : std::to_string(got);
    std::printf("用例 %d: %s → %s，k=%d  得到 %s，期望 %s  %s\n",
                id, std::to_string(src).c_str(), std::to_string(dst).c_str(), k,
                text.c_str(), expect.c_str(), text == expect ? "OK" : "FAIL");
}

int main() {
    std::vector<Edge> sample = {
        {1, 2, 1}, {2, 4, -3}, {2, 5, 2}, {1, 3, 5},
        {3, 5, 1}, {4, 6, 4}, {5, 6, -2},
    };
    run(1, 6, sample, 2, 6, 1, "0");

    std::vector<Edge> neg = {{1, 3, 5}, {1, 2, -10}, {2, 3, 1}};
    run(2, 3, neg, 1, 3, 1, "-9");
    run(3, 3, neg, 1, 3, 0, "5");

    std::vector<Edge> part = {{1, 2, 1}};
    run(4, 4, part, 1, 4, 5, "unreachable");

    run(5, 4, part, 2, 2, 3, "0");
    return 0;
}
