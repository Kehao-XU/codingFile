// bench.cpp — PJ2 对照实验：胜者树 vs 数组遍历
//
// 两种方法使用完全相同的初始数据和操作序列（同一随机种子生成）：
//   每轮「修改一名选手成绩，然后查询第一名」，重复 M 次。
// 统计口径：调用一次优先级比较规则算一次比较，涉及空结果的比较也计入。
//
// 编译：g++ -O2 -std=c++17 -Wall src/bench.cpp -o output/bench.exe
// 运行：output/bench.exe            （默认规模 4 / 64 / 4096，各 100 轮）
//       output/bench.exe 200        （自定义操作轮数）

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <random>
#include <string>
#include <vector>

struct Player {
    std::string id;
    int score = 0;
    bool active = true;
};

static long long g_cmp = 0;   // 全局比较计数

// 与 main.cpp 完全一致的排名规则：成绩高者胜，同分编号小者胜，无效方输
static int better(int a, int b, const std::vector<Player> &ps) {
    ++g_cmp;
    bool oka = a >= 0 && ps[a].active;
    bool okb = b >= 0 && ps[b].active;
    if (!oka && !okb) return -1;
    if (!oka) return b;
    if (!okb) return a;
    if (ps[a].score != ps[b].score) return ps[a].score > ps[b].score ? a : b;
    return ps[a].id < ps[b].id ? a : b;
}

// ---------- 数组方法 ----------
static int arrayWinner(const std::vector<Player> &ps) {
    int best = -1;
    for (int i = 0; i < static_cast<int>(ps.size()); ++i) best = better(best, i, ps);
    return best;
}

// ---------- 胜者树方法 ----------
class Tree {
public:
    void build(const std::vector<Player> &ps) {
        int n = static_cast<int>(ps.size());
        leaf_ = 1;
        while (leaf_ < n) leaf_ <<= 1;
        tree_.assign(static_cast<std::size_t>(2 * leaf_), -1);
        for (int i = 0; i < n; ++i) tree_[leaf_ + i] = i;
        for (int p = leaf_ - 1; p >= 1; --p) tree_[p] = better(tree_[2 * p], tree_[2 * p + 1], ps);
    }

    void update(int i, const std::vector<Player> &ps) {
        int p = (leaf_ + i) / 2;
        while (p >= 1) {
            tree_[p] = better(tree_[2 * p], tree_[2 * p + 1], ps);
            p /= 2;
        }
    }

    int winner() const { return tree_[1]; }

private:
    std::vector<int> tree_;
    int leaf_ = 1;
};

int main(int argc, char **argv) {
    int rounds = (argc > 1) ? std::atoi(argv[1]) : 100;
    const int sizes[] = {4, 64, 4096};
    const unsigned seed = 20261201;

    std::printf("PJ2 对照实验  轮数=%d  随机种子=%u\n", rounds, seed);
    std::printf("%8s %10s %12s %12s %12s %12s\n",
                "规模", "方法", "构建比较", "操作比较", "总比较", "用时(ms)");

    for (int n : sizes) {
        // 初始数据：同一份，两种方法共用
        std::mt19937 rng(seed + n);
        std::vector<Player> ps(static_cast<std::size_t>(n));
        for (int i = 0; i < n; ++i) {
            char buf[16];
            std::snprintf(buf, sizeof(buf), "%06d", i + 1);
            ps[i].id = buf;
            ps[i].score = static_cast<int>(rng() % 101);
            ps[i].active = true;
        }

        // 操作序列：提前生成，两种方法逐条使用
        std::vector<std::pair<int, int>> ops(static_cast<std::size_t>(rounds));
        for (int r = 0; r < rounds; ++r)
            ops[r] = {static_cast<int>(rng() % n), static_cast<int>(rng() % 101)};

        // ----- 胜者树 -----
        g_cmp = 0;
        auto t0 = std::chrono::steady_clock::now();
        Tree tree;
        tree.build(ps);
        long long treeBuild = g_cmp;
        g_cmp = 0;
        std::vector<int> treeRes(static_cast<std::size_t>(rounds));
        for (int r = 0; r < rounds; ++r) {
            ps[ops[r].first].score = ops[r].second;
            tree.update(ops[r].first, ps);
            treeRes[r] = tree.winner();   // 查根，0 次比较
        }
        long long treeOps = g_cmp;
        auto t1 = std::chrono::steady_clock::now();
        double treeMs = std::chrono::duration<double, std::milli>(t1 - t0).count();

        // ----- 数组（同一份初始数据，重新生成以便公平）-----
        std::mt19937 rng2(seed + n);
        std::vector<Player> ps2(static_cast<std::size_t>(n));
        for (int i = 0; i < n; ++i) {
            char buf[16];
            std::snprintf(buf, sizeof(buf), "%06d", i + 1);
            ps2[i].id = buf;
            ps2[i].score = static_cast<int>(rng2() % 101);
            ps2[i].active = true;
        }

        g_cmp = 0;
        auto t2 = std::chrono::steady_clock::now();
        long long arrayBuild = g_cmp;          // 建数组不比较
        int arrayFirst = arrayWinner(ps2);     // 首次查询算构建阶段
        arrayBuild = g_cmp;
        (void)arrayFirst;
        g_cmp = 0;
        std::vector<int> arrayRes(static_cast<std::size_t>(rounds));
        for (int r = 0; r < rounds; ++r) {
            ps2[ops[r].first].score = ops[r].second;   // 更新 O(1)，不比较
            arrayRes[r] = arrayWinner(ps2);            // 每次全表扫描
        }
        long long arrayOps = g_cmp;
        auto t3 = std::chrono::steady_clock::now();
        double arrayMs = std::chrono::duration<double, std::milli>(t3 - t2).count();

        // 每一步结果必须一致
        int diff = 0;
        for (int r = 0; r < rounds; ++r) if (treeRes[r] != arrayRes[r]) ++diff;

        std::printf("%8d %10s %12lld %12lld %12lld %12.3f\n",
                    n, "胜者树", treeBuild, treeOps, treeBuild + treeOps, treeMs);
        std::printf("%8d %10s %12lld %12lld %12lld %12.3f\n",
                    n, "数组", arrayBuild, arrayOps, arrayBuild + arrayOps, arrayMs);
        std::printf("%8s %10s %12s\n", "", "结果一致性", diff == 0 ? "全部一致" : "存在差异");
    }
    return 0;
}
