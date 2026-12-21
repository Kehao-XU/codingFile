// Lab13-03.cpp — 交易逆序对的总数
//
// 题目：给一段股价 record，若 i < j 且 record[i] > record[j]，则 (i, j) 是一个逆序对。
//       求逆序对总数。要求用归并排序实现。
// 示例：record = [9,7,5,4,6] → 8
//
// 思路：在归并排序的「合并」阶段顺手数。
//       左右两半各自排好序后，用两个指针 i、j 合并：
//         - 若 a[i] <= a[j]，a[i] 先归位，不产生逆序对；
//         - 若 a[i] >  a[j]，则右半的 a[j] 比左半剩下的 a[i..mid] 都小，
//           会新增 mid - i + 1 个逆序对，a[j] 先归位。
//       递归下去，每个逆序对恰好在一层合并里被数到一次。
//
// 复杂度：O(n log n) 时间，O(n) 辅助空间。n 最大 50000，结果用 long long 存。
//
// 测试用例（对应 main 里的 4 组）：
//   1) [9,7,5,4,6] → 8
//   2) [1,2,3,4]   → 0
//   3) [4,3,2,1]   → 6
//   4) [5,5,5]     → 0（相等不算逆序对）
// 另外第 5 组用 O(n^2) 暴力对拍 200 组随机小数据，保证合并计数没错。

#include <cstdio>
#include <random>
#include <vector>

static long long mergeCount(std::vector<int> &a, std::vector<int> &tmp, int l, int r) {
    if (l >= r) return 0;
    int mid = (l + r) / 2;
    long long cnt = mergeCount(a, tmp, l, mid) + mergeCount(a, tmp, mid + 1, r);

    int i = l, j = mid + 1, k = l;
    while (i <= mid && j <= r) {
        if (a[i] <= a[j]) {
            tmp[k++] = a[i++];        // 左边不大于右边，不产生逆序对
        } else {
            tmp[k++] = a[j++];        // 右边更小，左边剩下的都比它大
            cnt += mid - i + 1;
        }
    }
    while (i <= mid) tmp[k++] = a[i++];
    while (j <= r) tmp[k++] = a[j++];
    for (int t = l; t <= r; ++t) a[t] = tmp[t];
    return cnt;
}

long long reversePairs(const std::vector<int> &record) {
    std::vector<int> a = record;
    std::vector<int> tmp(a.size());
    return mergeCount(a, tmp, 0, static_cast<int>(a.size()) - 1);
}

// 暴力对拍用
static long long brute(const std::vector<int> &a) {
    long long cnt = 0;
    for (std::size_t i = 0; i < a.size(); ++i)
        for (std::size_t j = i + 1; j < a.size(); ++j)
            if (a[i] > a[j]) ++cnt;
    return cnt;
}

static void check(int id, const std::vector<int> &record, long long expect) {
    long long got = reversePairs(record);
    std::printf("用例 %d: 得到 %lld，期望 %lld  %s\n",
                id, got, expect, got == expect ? "OK" : "FAIL");
}

int main() {
    check(1, {9, 7, 5, 4, 6}, 8);
    check(2, {1, 2, 3, 4}, 0);
    check(3, {4, 3, 2, 1}, 6);
    check(4, {5, 5, 5}, 0);

    // 随机对拍：200 组，长度 0..30，值域 0..9
    std::mt19937 rng(20261221);
    int bad = 0;
    for (int t = 0; t < 200; ++t) {
        int n = static_cast<int>(rng() % 31);
        std::vector<int> a(n);
        for (int i = 0; i < n; ++i) a[i] = static_cast<int>(rng() % 10);
        if (reversePairs(a) != brute(a)) ++bad;
    }
    std::printf("用例 5: 随机对拍 200 组  %s\n", bad == 0 ? "OK" : "FAIL");
    return 0;
}
