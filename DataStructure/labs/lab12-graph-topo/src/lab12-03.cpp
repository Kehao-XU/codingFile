// lab12-03.cpp — 并行课程
//
// 题目：n 门课（1..n），relations[j] = [prev, next] 表示 next 要先修完 prev。
//       time[i-1] 是第 i 门课要读的月数。可以同时修任意多门课，
//       求修完全部课程所需的最少月数。保证输入是无环图。
//
// 思路：DAG 上的最长路径（按结点权）。
//       一门课的完成时间 = 它自己的时长 + 所有先修课里「最晚完成」的那个时间。
//       用拓扑排序推进：入度为 0 的课可以从第 0 个月开始，
//       处理 u 时用 finish[u] 去更新每个后继 v 的 finish[v]。
//       最终答案是所有 finish 的最大值，而不是 finish[n]（最后一门不一定最晚完成）。
//
// 复杂度：O(n + e)，e 为 relations 的条数。
//
// 测试用例（对应 main 里的 4 组）：
//   1) n=3, relations=[[1,3],[2,3]], time=[3,2,5]   → 8
//      （1、2 同时开始，第 3 个月 3 可以开始，3+5=8）
//   2) n=5, relations=[[1,5],[2,5],[3,5],[3,4],[4,5]], time=[1,2,3,4,5] → 12
//   3) n=1, relations=[], time=[5]                  → 5
//   4) n=4, relations=[[1,2],[2,3],[3,4]], time=[1,2,3,4] → 10（一条链，必须串行）

#include <algorithm>
#include <cstdio>
#include <queue>
#include <vector>

long long minimumTime(int n, const std::vector<std::vector<int>> &relations,
                      const std::vector<int> &time) {
    std::vector<std::vector<int>> adj(n + 1);
    std::vector<int> indeg(n + 1, 0);

    for (const auto &r : relations) {
        adj[r[0]].push_back(r[1]);
        ++indeg[r[1]];
    }

    std::queue<int> q;
    std::vector<long long> finish(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        finish[i] = time[i - 1];              // 最早完成时间 = 自己的时长
        if (indeg[i] == 0) q.push(i);         // 没有先修课，第 0 个月就能开始
    }

    long long answer = 0;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        answer = std::max(answer, finish[u]);

        for (int v : adj[u]) {
            // v 要等所有先修课都结束，取最晚的那个
            finish[v] = std::max(finish[v], finish[u] + time[v - 1]);
            if (--indeg[v] == 0) q.push(v);
        }
    }
    return answer;
}

static void run(int id, int n, const std::vector<std::vector<int>> &relations,
                const std::vector<int> &time, long long expect) {
    long long got = minimumTime(n, relations, time);
    std::printf("用例 %d: 得到 %lld，期望 %lld  %s\n",
                id, got, expect, got == expect ? "OK" : "FAIL");
}

int main() {
    run(1, 3, {{1, 3}, {2, 3}}, {3, 2, 5}, 8);
    run(2, 5, {{1, 5}, {2, 5}, {3, 5}, {3, 4}, {4, 5}}, {1, 2, 3, 4, 5}, 12);
    run(3, 1, {}, {5}, 5);
    run(4, 4, {{1, 2}, {2, 3}, {3, 4}}, {1, 2, 3, 4}, 10);
    return 0;
}
