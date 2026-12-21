// Lab13-01.cpp — 数组的相对排序
//
// 题目：给两个数组 arr1、arr2。arr2 中的元素互不相同，且都出现在 arr1 里。
//       对 arr1 排序，使 arr1 中属于 arr2 的元素按 arr2 的相对顺序排列；
//       没在 arr2 里出现过的元素按升序排在末尾。
// 示例：arr1 = [28,6,22,8,44,17], arr2 = [22,28,8,6] → [22,28,8,6,17,44]
//
// 思路：计数排序。先统计 arr1 里每个值出现的次数，然后：
//   1) 按 arr2 的顺序，把 arr2[i] 的全部出现依次放入结果；
//   2) 剩下的值按数值从小到大扫一遍，全部放入。
//   值域不大（0..1000），计数数组直接开 maxVal+1 即可。
//
// 复杂度：O(n + m + V)，V 为最大值域；空间 O(V)。
//
// 测试用例（对应 main 里的 4 组）：
//   1) [28,6,22,8,44,17], [22,28,8,6]  → [22,28,8,6,17,44]
//   2) [2,3,1,3,3,3,1],   [2]          → [2,1,1,3,3,3,3]
//   3) [1,2,3,4,5],       [5,4,3,2,1]  → [5,4,3,2,1]
//   4) [3,1,2],           [1]          → [1,2,3]

#include <cstdio>
#include <vector>

std::vector<int> relativeSortArray(const std::vector<int> &arr1, const std::vector<int> &arr2) {
    int maxVal = 0;
    for (int x : arr1)
        if (x > maxVal) maxVal = x;

    std::vector<int> cnt(maxVal + 1, 0);
    for (int x : arr1) ++cnt[x];

    std::vector<int> result;
    result.reserve(arr1.size());

    // 1. 按 arr2 的顺序输出
    for (int x : arr2) {
        while (cnt[x] > 0) {
            result.push_back(x);
            --cnt[x];
        }
    }

    // 2. 剩下的按数值升序输出
    for (int v = 0; v <= maxVal; ++v) {
        while (cnt[v] > 0) {
            result.push_back(v);
            --cnt[v];
        }
    }
    return result;
}

static bool equalVec(const std::vector<int> &a, const std::vector<int> &b) {
    if (a.size() != b.size()) return false;
    for (std::size_t i = 0; i < a.size(); ++i)
        if (a[i] != b[i]) return false;
    return true;
}

static void check(int id, const std::vector<int> &arr1, const std::vector<int> &arr2,
                  const std::vector<int> &expect) {
    std::vector<int> got = relativeSortArray(arr1, arr2);
    std::printf("用例 %d: 得到 [", id);
    for (std::size_t i = 0; i < got.size(); ++i) std::printf("%s%d", i ? "," : "", got[i]);
    std::printf("]  %s\n", equalVec(got, expect) ? "OK" : "FAIL");
}

int main() {
    check(1, {28, 6, 22, 8, 44, 17}, {22, 28, 8, 6}, {22, 28, 8, 6, 17, 44});
    check(2, {2, 3, 1, 3, 3, 3, 1}, {2}, {2, 1, 1, 3, 3, 3, 3});
    check(3, {1, 2, 3, 4, 5}, {5, 4, 3, 2, 1}, {5, 4, 3, 2, 1});
    check(4, {3, 1, 2}, {1}, {1, 2, 3});
    return 0;
}
