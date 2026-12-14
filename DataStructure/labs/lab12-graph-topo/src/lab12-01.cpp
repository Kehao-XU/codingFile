// lab12-01.cpp — 项目管理
//
// 题目：n 个物品，m 个组。group[i] 是物品 i 所属的组（-1 表示不属于任何组）。
//       beforeItems[i] 列出必须排在 i 前面的物品。要求返回一个排序：
//         1) 同一组的物品必须相邻；
//         2) beforeItems 的先后关系必须满足。
//       无解返回空列表。
//
// 思路：两层拓扑排序。
//   第一层：物品级。把 beforeItems 看成有向边 u -> v，对全部物品做一次拓扑排序。
//   第二层：组级。若一条边 u -> v 跨越了两个组，就在组之间加一条边 group[u] -> group[v]，
//           对组做拓扑排序。
//   最后：按物品拓扑序把物品分发到各自的组里（这样组内顺序天然满足依赖），
//         再按组的拓扑序把各组的列表首尾相接。
//   两层的拓扑排序只要有一个排不完（有环），就说明无解。
//
//   细节：group[i] == -1 的物品互不相邻，给它们各自分配一个独立的虚拟组（编号从 m 开始），
//         这样「同组相邻」对它们就没有约束了。
//
// 复杂度：O(n + e)，e 为 beforeItems 里的边数。
//
// 测试用例（对应 main 里的 3 组）：
//   1) n=8, m=2, group=[-1,-1,1,0,0,1,0,-1],
//      before=[[],[6],[5],[6],[3,6],[],[],[]]        → 有解（样例答案 [6,3,4,1,5,2,0,7]）
//   2) 同上，但 before[4]=[3] 改成 4 必须在 6 之前     → 无解，返回 []
//   3) n=3, m=1, group=[0,0,0], before=[[],[0],[1]]    → 有解，只有 [0,1,2]

#include <algorithm>
#include <cstdio>
#include <queue>
#include <unordered_map>
#include <vector>

// 通用拓扑排序：返回排好的结点；有环时返回的个数会小于总数
static std::vector<int> topoSort(int total, const std::vector<std::vector<int>> &adj,
                                 std::vector<int> indeg) {
    std::queue<int> q;
    for (int i = 0; i < total; ++i)
        if (indeg[i] == 0) q.push(i);

    std::vector<int> order;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.push_back(u);
        for (int v : adj[u])
            if (--indeg[v] == 0) q.push(v);
    }
    return order;
}

std::vector<int> sortItems(int n, int m, std::vector<int> group,
                           const std::vector<std::vector<int>> &beforeItems) {
    // 1. 给没有组的物品分配独立的虚拟组
    for (int i = 0; i < n; ++i)
        if (group[i] == -1) group[i] = m++;

    // 2. 建两层图
    std::vector<std::vector<int>> itemAdj(n), groupAdj(m);
    std::vector<int> itemDeg(n, 0), groupDeg(m, 0);

    for (int v = 0; v < n; ++v) {
        for (int u : beforeItems[v]) {          // u 必须在 v 前面
            itemAdj[u].push_back(v);
            ++itemDeg[v];
            if (group[u] != group[v]) {          // 跨组的依赖，升到组级别
                groupAdj[group[u]].push_back(group[v]);
                ++groupDeg[group[v]];
            }
        }
    }

    // 3. 两层各排一次
    std::vector<int> itemOrder = topoSort(n, itemAdj, itemDeg);
    std::vector<int> groupOrder = topoSort(m, groupAdj, groupDeg);
    if (static_cast<int>(itemOrder.size()) != n || static_cast<int>(groupOrder.size()) != m)
        return {};                                // 有环，无解

    // 4. 按物品拓扑序分发到组里，再按组拓扑序拼接
    std::unordered_map<int, std::vector<int>> buckets;
    for (int item : itemOrder) buckets[group[item]].push_back(item);

    std::vector<int> result;
    result.reserve(n);
    for (int g : groupOrder)
        for (int item : buckets[g]) result.push_back(item);
    return result;
}

// ---------------- 测试辅助：校验答案是否合法 ----------------
static bool isValid(int n, const std::vector<int> &origGroup,
                    const std::vector<std::vector<int>> &beforeItems,
                    const std::vector<int> &order) {
    if (static_cast<int>(order.size()) != n) return false;

    std::vector<int> pos(n, -1);
    for (int i = 0; i < n; ++i) {
        if (order[i] < 0 || order[i] >= n || pos[order[i]] != -1) return false;  // 重复或越界
        pos[order[i]] = i;
    }

    // 依赖：beforeItems[v] 里的每个 u 都必须在 v 之前
    for (int v = 0; v < n; ++v)
        for (int u : beforeItems[v])
            if (pos[u] > pos[v]) return false;

    // 同组相邻：同一组的物品在顺序里的下标必须连续
    std::unordered_map<int, std::vector<int>> g2p;
    for (int i = 0; i < n; ++i)
        if (origGroup[i] != -1) g2p[origGroup[i]].push_back(pos[i]);
    for (auto &kv : g2p) {
        auto v = kv.second;
        int lo = *std::min_element(v.begin(), v.end());
        int hi = *std::max_element(v.begin(), v.end());
        if (hi - lo + 1 != static_cast<int>(v.size())) return false;
    }
    return true;
}

static void run(int id, int n, int m, const std::vector<int> &group,
                const std::vector<std::vector<int>> &beforeItems) {
    std::vector<int> got = sortItems(n, m, group, beforeItems);
    bool ok = got.empty() ? true : isValid(n, group, beforeItems, got);

    std::printf("用例 %d: ", id);
    if (got.empty()) {
        std::printf("无解 []\n");
    } else {
        std::printf("[");
        for (std::size_t i = 0; i < got.size(); ++i) std::printf("%s%d", i ? "," : "", got[i]);
        std::printf("]  合法=%s\n", ok ? "是" : "否");
    }
}

int main() {
    run(1, 8, 2, {-1, -1, 1, 0, 0, 1, 0, -1},
        {{}, {6}, {5}, {6}, {3, 6}, {}, {}, {}});
    run(2, 8, 2, {-1, -1, 1, 0, 0, 1, 0, -1},
        {{}, {6}, {5}, {6}, {3}, {}, {4}, {}});
    run(3, 3, 1, {0, 0, 0}, {{}, {0}, {1}});
    return 0;
}
