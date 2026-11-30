// lab10-02.cpp — 最长连续序列
//
// 题目：给定未排序的整数数组，求最长连续元素序列的长度，要求 O(n)。
// 示例：nums = [100,4,200,1,3,2] → 4（序列 1,2,3,4）
//
// 思路：把全部数字放进哈希集合，然后只从「序列的起点」开始向上数。
//       起点就是满足 x-1 不在集合里的那个数。每个数最多被访问两次
//       （一次判断是不是起点，一次在向上的过程中被数到），所以是 O(n)。
//
// 关键点：如果不加「只从起点开始」这个限制，对每个数都往后数，最坏会退化成 O(n²)。
//        例如 1,2,3,...,n：从 1 数到 n，再从 2 数到 n……
//
// 复杂度：时间 O(n)，空间 O(n)。
//
// 测试用例（对应 main 里的 4 组）：
//   1) [100,4,200,1,3,2]      → 4
//   2) [0,3,7,2,5,8,4,6,0,1]  → 9
//   3) []                     → 0
//   4) [1,1,1,1]              → 1

#include <climits>
#include <cstdio>
#include <unordered_set>
#include <vector>

int longestConsecutive(const std::vector<int> &nums) {
    std::unordered_set<int> s(nums.begin(), nums.end());
    int best = 0;
    for (int x : s) {
        // 只从序列起点开始数；x-1 也在集合里说明 x 不是起点
        if (x != INT_MIN && s.count(x - 1)) continue;

        int y = x;
        while (y != INT_MAX && s.count(y + 1)) ++y;   // 一路往上数
        best = (y - x + 1 > best) ? y - x + 1 : best;
    }
    return best;
}

static void check(int id, const std::vector<int> &nums, int expect) {
    int got = longestConsecutive(nums);
    std::printf("用例 %d: 得到 %d，期望 %d  %s\n",
                id, got, expect, got == expect ? "OK" : "FAIL");
}

int main() {
    check(1, {100, 4, 200, 1, 3, 2}, 4);
    check(2, {0, 3, 7, 2, 5, 8, 4, 6, 0, 1}, 9);
    check(3, {}, 0);
    check(4, {1, 1, 1, 1}, 1);
    return 0;
}
