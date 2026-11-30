// lab10-01.cpp — 存在重复元素 III（题目里写的是「AVL」，实质是滑动窗口 + 有序集合）
//
// 题目：给定整数数组 nums 和 indexDiff、valueDiff，判断是否存在两个不同下标 i、j，满足
//     |i - j| <= indexDiff  且  |nums[i] - nums[j]| <= valueDiff
// 示例 1：nums = [1,2,3,1], indexDiff = 3, valueDiff = 0  → true   （(0,3) 都是 1）
// 示例 2：nums = [1,5,9,1,5,9], indexDiff = 2, valueDiff = 3 → false
//
// 思路：维护一个大小不超过 indexDiff 的滑动窗口，窗口里存当前下标之前、距离不超过
//       indexDiff 的那些值，用 std::set 有序保存。对每个新元素 x，只要能在窗口里找到
//       一个落在 [x - valueDiff, x + valueDiff] 的数，就成立。
//       用 lower_bound(x - valueDiff) 找到下界，再看这个值是否 <= x + valueDiff。
//
// 复杂度：O(n log k)，k = indexDiff；空间 O(k)。
// 用 long long 是为了防止 nums[i] ± valueDiff 溢出 int。
//
// 测试用例（对应 main 里的 4 组）：
//   1) [1,2,3,1],        3, 0  → true
//   2) [1,5,9,1,5,9],    2, 3  → false
//   3) [1,2,3,1],        2, 0  → false  （唯一相等的一对下标差 3 > 2）
//   4) [-1,-1],          1, 0  → true

#include <algorithm>
#include <cstdio>
#include <set>
#include <vector>

bool containsNearbyAlmostDuplicate(const std::vector<int> &nums, int indexDiff, int valueDiff) {
    std::set<long long> win;          // 滑动窗口，元素有序
    for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
        long long x = nums[i];

        // 找窗口里第一个 >= x - valueDiff 的数
        auto it = win.lower_bound(x - valueDiff);
        if (it != win.end() && *it <= static_cast<long long>(x) + valueDiff)
            return true;              // 存在满足 |差| <= valueDiff 的邻居

        win.insert(x);
        if (static_cast<int>(win.size()) > indexDiff)
            win.erase(nums[i - indexDiff]);   // 把滑出窗口的那个值删掉
    }
    return false;
}

static void check(int id, const std::vector<int> &nums, int indexDiff, int valueDiff, bool expect) {
    bool got = containsNearbyAlmostDuplicate(nums, indexDiff, valueDiff);
    std::printf("用例 %d: indexDiff=%d valueDiff=%d  得到 %s，期望 %s  %s\n",
                id, indexDiff, valueDiff, got ? "true" : "false",
                expect ? "true" : "false", got == expect ? "OK" : "FAIL");
}

int main() {
    check(1, {1, 2, 3, 1}, 3, 0, true);
    check(2, {1, 5, 9, 1, 5, 9}, 2, 3, false);
    check(3, {1, 2, 3, 1}, 2, 0, false);
    check(4, {-1, -1}, 1, 0, true);
    return 0;
}
