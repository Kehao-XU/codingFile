// Lab11-01.cpp — 钥匙和房间
//
// 题目：n 个房间编号 0..n-1，一开始只有 0 号房间是开的。rooms[i] 是进入 i 号房间
//       能拿到的钥匙，每把钥匙对应一个房间号。判断能否进入所有房间。
// 示例 1：rooms = [[1],[2],[3],[]]        → true
// 示例 2：rooms = [[1,3],[3,0,1],[2],[0]] → false（进不了 2 号）
//
// 思路：从 0 号出发做一次图遍历（DFS 或 BFS），能走到的房间数等于 n 就返回 true。
//       这是「有向图可达性」问题，边是 i → rooms[i] 中的每个房间。
//       用显式栈写，避免递归深度过大的问题。
//
// 复杂度：时间 O(n + e)，e 为钥匙总数；空间 O(n)。
//
// 测试用例（对应 main 里的 4 组）：
//   1) [[1],[2],[3],[]]          → true
//   2) [[1,3],[3,0,1],[2],[0]]   → false
//   3) [[0]]                     → true   （0 号房间里就有 0 号钥匙）
//   4) [[1],[],[2],[]]           → false  （0→1 之后没有钥匙了，2、3 号进不去）

#include <cstdio>
#include <vector>

bool canVisitAllRooms(const std::vector<std::vector<int>> &rooms) {
    int n = static_cast<int>(rooms.size());
    if (n == 0) return true;

    std::vector<bool> seen(n, false);
    std::vector<int> stack;
    stack.push_back(0);
    seen[0] = true;
    int count = 1;                    // 已经能进 1 个房间

    while (!stack.empty()) {
        int r = stack.back();
        stack.pop_back();
        for (int key : rooms[r]) {    // 拿到的每把钥匙都试一下
            if (!seen[key]) {
                seen[key] = true;
                ++count;
                stack.push_back(key);
            }
        }
    }
    return count == n;
}

static void check(int id, const std::vector<std::vector<int>> &rooms, bool expect) {
    bool got = canVisitAllRooms(rooms);
    std::printf("用例 %d: 得到 %s，期望 %s  %s\n",
                id, got ? "true" : "false", expect ? "true" : "false",
                got == expect ? "OK" : "FAIL");
}

int main() {
    check(1, {{1}, {2}, {3}, {}}, true);
    check(2, {{1, 3}, {3, 0, 1}, {2}, {0}}, false);
    check(3, {{0}}, true);
    check(4, {{1}, {}, {2}, {}}, false);
    return 0;
}
