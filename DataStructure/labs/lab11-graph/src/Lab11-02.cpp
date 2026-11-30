// Lab11-02.cpp — 冗余连接
//
// 题目：一棵 n 个结点（编号 1..n）的树上多了一条边，给出 n 条边，找出可以删掉的那条。
//       如果有多个答案，返回输入中最后出现的那条。
// 示例：edges = [[1,2],[1,3],[2,3]] → [2,3]
//
// 思路：并查集。按输入顺序一条条加边，如果某条边的两个端点已经属于同一个集合，
//       说明这条边会形成环，它就是答案。
//       为什么「第一条成环的边」就等于「最后出现的可删边」：成环之后再加的边只会
//       让环更多，而题目保证结果唯一到「最后出现」这个口径，按顺序扫一遍正好对上。
//
// 复杂度：时间 O(n·α(n))，接近 O(n)；空间 O(n)。
//
// 测试用例（对应 main 里的 3 组）：
//   1) [[1,2],[1,3],[2,3]]                     → [2,3]
//   2) [[1,2],[2,3],[3,4],[1,4],[1,5]]         → [1,4]
//   3) [[1,2],[2,3],[3,1]]                     → [3,1]

#include <cstdio>
#include <numeric>
#include <vector>

// 并查集：路径压缩 + 按大小合并
class DSU {
public:
    explicit DSU(int n) : parent_(n + 1), size_(n + 1, 1) {
        std::iota(parent_.begin(), parent_.end(), 0);   // parent[i] = i
    }

    int find(int x) {
        while (parent_[x] != x) {
            parent_[x] = parent_[parent_[x]];   // 路径压缩（隔代指向）
            x = parent_[x];
        }
        return x;
    }

    // 合并成功返回 true；两个点本来就在同一集合说明会成环，返回 false
    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (size_[a] < size_[b]) std::swap(a, b);
        parent_[b] = a;
        size_[a] += size_[b];
        return true;
    }

private:
    std::vector<int> parent_;
    std::vector<int> size_;
};

std::vector<int> findRedundantConnection(const std::vector<std::vector<int>> &edges) {
    DSU dsu(static_cast<int>(edges.size()));
    for (const auto &e : edges) {
        if (!dsu.unite(e[0], e[1])) return e;   // 第一条成环的边
    }
    return {};   // 题目保证一定有一条，正常走不到这里
}

static void check(int id, const std::vector<std::vector<int>> &edges,
                  const std::vector<int> &expect) {
    std::vector<int> got = findRedundantConnection(edges);
    bool ok = (got == expect);
    std::printf("用例 %d: 得到 [", id);
    for (std::size_t i = 0; i < got.size(); ++i) std::printf("%s%d", i ? "," : "", got[i]);
    std::printf("]，期望 [");
    for (std::size_t i = 0; i < expect.size(); ++i) std::printf("%s%d", i ? "," : "", expect[i]);
    std::printf("]  %s\n", ok ? "OK" : "FAIL");
}

int main() {
    check(1, {{1, 2}, {1, 3}, {2, 3}}, {2, 3});
    check(2, {{1, 2}, {2, 3}, {3, 4}, {1, 4}, {1, 5}}, {1, 4});
    check(3, {{1, 2}, {2, 3}, {3, 1}}, {3, 1});
    return 0;
}
