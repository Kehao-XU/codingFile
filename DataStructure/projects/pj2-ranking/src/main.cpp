// main.cpp — PJ2 动态竞赛排名与成绩追踪（胜者树）
//
// 设计要点：
//   * 选手信息存在 players 数组里，按输入顺序排列，下标就是叶子编号。
//   * 胜者树用数组存储：tree[1] 是全体第一名，叶子从 tree[leafCount] 开始。
//   * 内部节点只存「两个孩子里排名更靠前的那个选手的下标」，-1 表示该位置无有效选手。
//   * 编号 → 叶子的映射用 unordered_map<std::string,int>。
//   * 每次 update / withdraw / restore 只沿该选手的叶子到根这条路径重算，O(log n)。
//
// 编译：g++ -O2 -std=c++17 -Wall src/main.cpp -o output/pj2.exe
// 运行：output/pj2.exe data/players.txt            （交互输入命令）
//       output/pj2.exe data/players.txt data/ops.txt（从文件批量执行）

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

// ---------------- 数据 ----------------
struct Player {
    std::string id;
    std::string name;
    int score = 0;
    bool active = true;   // T = 参赛，F = 退赛
};

// ---------------- 胜者树 ----------------
class WinnerTree {
public:
    // 比较次数，供对照实验使用；正常运行时只是个数
    long long comparisons = 0;

    WinnerTree() : leafCount_(1) { tree_.assign(2, -1); }

    // 用现有 players 建树。人多于容量时自动扩容重建。
    void build(std::vector<Player> &players) {
        int need = static_cast<int>(players.size());
        int cap = 1;
        while (cap < need) cap <<= 1;

        leafCount_ = cap;
        tree_.assign(static_cast<std::size_t>(2 * cap), -1);
        masked_.assign(static_cast<std::size_t>(cap), false);

        for (int i = 0; i < need; ++i) tree_[cap + i] = i;
        for (int p = cap - 1; p >= 1; --p) tree_[p] = better(tree_[2 * p], tree_[2 * p + 1], players);
    }

    // 外部新增选手后调用：容量够就把新叶子接上并重算路径，不够就整体重建。
    void addLeaf(std::vector<Player> &players, int newIndex) {
        int need = static_cast<int>(players.size());
        if (need > leafCount_) {
            build(players);          // 容量翻倍，O(n)，只在扩容时发生
            return;
        }
        masked_.resize(static_cast<std::size_t>(leafCount_), false);
        tree_[leafCount_ + newIndex] = newIndex;
        updatePath(newIndex, players);
    }

    // 某选手的成绩或状态变了：只重算叶子到根这一条路径
    void updatePath(int playerIndex, std::vector<Player> &players) {
        int p = (leafCount_ + playerIndex) / 2;
        while (p >= 1) {
            tree_[p] = better(tree_[2 * p], tree_[2 * p + 1], players);
            p /= 2;
        }
    }

    // 当前第一名；无有效选手返回 -1
    int winner() const { return tree_[1]; }

    // 用胜者树取前 k 名：取一个就把它在树里临时屏蔽，重算路径后再取下一个，
    // 取完统一恢复。全程不排序，也不改动选手数据。
    std::vector<int> topK(int k, std::vector<Player> &players) {
        std::vector<int> result;
        std::vector<int> hid;
        for (int t = 0; t < k; ++t) {
            int w = tree_[1];
            if (w < 0) break;
            result.push_back(w);
            masked_[w] = true;
            hid.push_back(w);
            updatePath(w, players);
        }
        for (int w : hid) {          // 恢复：解开屏蔽并重算路径
            masked_[w] = false;
            updatePath(w, players);
        }
        return result;
    }

    int leafCount() const { return leafCount_; }

    // 按层打印，每层一行，节点里只显示编号（按堆数组顺序，方便对照下标）
    void show(const std::vector<Player> &players) const {
        int from = 1;
        int level = 0;
        while (from < 2 * leafCount_) {
            int to = std::min(2 * from, 2 * leafCount_);
            std::cout << "第 " << level << " 层: ";
            for (int i = from; i < to; ++i) {
                std::cout << nodeLabel(tree_[i], players);
                if (i + 1 < to) std::cout << "  ";
            }
            std::cout << '\n';
            from = to;
            ++level;
        }
    }

private:
    std::vector<int> tree_;        // 1 起，tree[1] 是根
    std::vector<bool> masked_;     // topK 临时屏蔽
    int leafCount_ = 1;

    bool usable(int i, const std::vector<Player> &ps) const {
        return i >= 0 && ps[i].active && !masked_[i];
    }

    // 排名规则：成绩高者胜；同分编号小者胜；无效的一方输；都无效返回 -1
    int better(int a, int b, const std::vector<Player> &ps) {
        ++comparisons;
        bool oka = usable(a, ps);
        bool okb = usable(b, ps);
        if (!oka && !okb) return -1;
        if (!oka) return b;
        if (!okb) return a;
        if (ps[a].score != ps[b].score) return ps[a].score > ps[b].score ? a : b;
        return ps[a].id < ps[b].id ? a : b;
    }

    std::string nodeLabel(int i, const std::vector<Player> &ps) const {
        if (i < 0 || i >= static_cast<int>(ps.size())) return "--";
        if (!ps[i].active) return "--";
        return ps[i].id;
    }
};

// ---------------- 载入选手 ----------------
static bool loadPlayers(const std::string &path, std::vector<Player> &players,
                        std::unordered_map<std::string, int> &index) {
    std::ifstream in(path);
    if (!in) {
        std::printf("打不开选手文件：%s\n", path.c_str());
        return false;
    }

    std::string line;
    int lineNo = 0;
    while (std::getline(in, line)) {
        ++lineNo;
        if (line.empty() || line[0] == '#') continue;

        std::istringstream ss(line);
        std::string id, name, scoreStr, status;
        if (!std::getline(ss, id, ',') || !std::getline(ss, name, ',') ||
            !std::getline(ss, scoreStr, ',') || !std::getline(ss, status, ',')) {
            std::printf("第 %d 行格式错误，已跳过：%s\n", lineNo, line.c_str());
            continue;
        }
        if (index.count(id)) {
            std::printf("第 %d 行编号重复（%s），已跳过\n", lineNo, id.c_str());
            continue;
        }

        int score = std::atoi(scoreStr.c_str());
        if (score < 0 || score > 100) {
            std::printf("第 %d 行成绩非法（%s），已跳过\n", lineNo, scoreStr.c_str());
            continue;
        }

        Player p;
        p.id = id;
        p.name = name;
        p.score = score;
        p.active = !(status == "F" || status == "f");
        index[id] = static_cast<int>(players.size());
        players.push_back(p);
    }
    return true;
}

// ---------------- 命令处理 ----------------
static void printPlayer(const Player &p) {
    std::printf("%s %s 成绩 %d %s\n", p.id.c_str(), p.name.c_str(), p.score,
                p.active ? "参赛" : "退赛");
}

static void handleCommand(const std::string &line, std::vector<Player> &players,
                          std::unordered_map<std::string, int> &index,
                          WinnerTree &wt, const std::string &dataFile) {
    // 允许命令里用逗号分隔（比如 new 0006,Qian,88,T），统一换成空格再解析
    std::string normalized = line;
    for (char &c : normalized) if (c == ',') c = ' ';

    std::istringstream ss(normalized);
    std::string cmd;
    if (!(ss >> cmd)) return;

    if (cmd == "winner") {
        int w = wt.winner();
        if (w < 0) std::printf("当前没有有效选手\n");
        else { std::printf("第一名："); printPlayer(players[w]); }
    } else if (cmd == "top") {
        int k = 0;
        if (!(ss >> k) || k <= 0) { std::printf("k 必须是正整数\n"); return; }
        int active = 0;
        for (const auto &p : players) if (p.active) ++active;
        if (active == 0) { std::printf("当前没有有效选手\n"); return; }
        if (k > active) {
            std::printf("有效选手只有 %d 名，不足 %d 名，输出全部：\n", active, k);
            k = active;
        } else {
            std::printf("前 %d 名：\n", k);
        }
        auto list = wt.topK(k, players);
        for (std::size_t i = 0; i < list.size(); ++i) {
            std::printf("  %zu. ", i + 1);
            printPlayer(players[list[i]]);
        }
    } else if (cmd == "update") {
        std::string id;
        int score = 0;
        if (!(ss >> id >> score)) { std::printf("用法：update 编号 新成绩\n"); return; }
        auto it = index.find(id);
        if (it == index.end()) { std::printf("没有编号为 %s 的选手，已忽略\n", id.c_str()); return; }
        if (score < 0 || score > 100) { std::printf("成绩必须在 0..100 之间，已忽略\n"); return; }
        int idx = it->second;
        players[idx].score = score;
        wt.updatePath(idx, players);
        std::printf("已更新 %s 的成绩为 %d\n", id.c_str(), score);
    } else if (cmd == "withdraw" || cmd == "restore") {
        std::string id;
        if (!(ss >> id)) { std::printf("用法：%s 编号\n", cmd.c_str()); return; }
        auto it = index.find(id);
        if (it == index.end()) { std::printf("没有编号为 %s 的选手，已忽略\n", id.c_str()); return; }
        int idx = it->second;
        bool want = (cmd == "restore");
        if (players[idx].active == want) {
            std::printf("%s 本来就是%s状态\n", id.c_str(), want ? "参赛" : "退赛");
            return;
        }
        players[idx].active = want;
        wt.updatePath(idx, players);
        std::printf("%s 已%s\n", id.c_str(), want ? "恢复参赛" : "退赛");
    } else if (cmd == "new") {
        std::string id, name, status;
        int score = 0;
        if (!(ss >> id >> name >> score >> status)) {
            std::printf("用法：new 编号 姓名 成绩 参赛状态(T/F)\n");
            return;
        }
        if (index.count(id)) { std::printf("编号 %s 已存在，已忽略\n", id.c_str()); return; }
        if (score < 0 || score > 100) { std::printf("成绩必须在 0..100 之间，已忽略\n"); return; }
        Player p;
        p.id = id;
        p.name = name;
        p.score = score;
        p.active = !(status == "F" || status == "f");
        index[id] = static_cast<int>(players.size());
        players.push_back(p);
        wt.addLeaf(players, static_cast<int>(players.size()) - 1);
        std::printf("已新增选手 %s %s\n", id.c_str(), name.c_str());

        if (!dataFile.empty()) {      // 同步写回文件
            std::ofstream out(dataFile, std::ios::app);
            if (out) out << id << ',' << name << ',' << score << ',' << (p.active ? "T" : "F") << '\n';
        }
    } else if (cmd == "show") {
        wt.show(players);
    } else if (cmd == "quit" || cmd == "exit") {
        std::exit(0);
    } else {
        std::printf("未知命令：%s\n", cmd.c_str());
    }
}

int main(int argc, char **argv) {
    std::string dataFile;
    if (argc > 1) {
        dataFile = argv[1];
    } else {
        // 不传参数时依次尝试几个常见位置，方便从 output/ 里直接双击运行
        const char *candidates[] = {"data/players.txt", "../data/players.txt",
                                    "projects/pj2-ranking/data/players.txt"};
        for (const char *c : candidates) {
            std::ifstream probe(c);
            if (probe) { dataFile = c; break; }
        }
        if (dataFile.empty()) dataFile = "data/players.txt";
    }
    std::string opsFile = (argc > 2) ? argv[2] : "";

    std::vector<Player> players;
    std::unordered_map<std::string, int> index;
    if (!loadPlayers(dataFile, players, index)) return 1;

    WinnerTree wt;
    wt.build(players);
    std::printf("已载入 %zu 名选手，叶子数 %d\n", players.size(), wt.leafCount());

    if (!opsFile.empty()) {
        std::ifstream in(opsFile);
        if (!in) { std::printf("打不开操作文件：%s\n", opsFile.c_str()); return 1; }
        std::string line;
        while (std::getline(in, line)) {
            if (line.empty() || line[0] == '#') continue;
            std::printf("> %s\n", line.c_str());
            handleCommand(line, players, index, wt, dataFile);
        }
    } else {
        std::string line;
        std::printf("输入命令（winner / top k / update 编号 成绩 / withdraw 编号 / restore 编号 / new ... / show / quit）\n");
        while (std::getline(std::cin, line)) {
            if (line.empty()) continue;
            handleCommand(line, players, index, wt, dataFile);
        }
    }
    return 0;
}
