// Lab13-02.cpp — 最大数
//
// 题目：给定一组非负整数 nums，重新排列它们的顺序（每个数不可拆分），
//       使拼成的整数最大。结果可能很大，返回字符串。
// 示例：nums = [3,30,34,5,9] → "9534330"
//
// 思路：把每个数转成字符串，定义比较规则：
//         若 a + b > b + a（字典序），则 a 应该排在 b 前面。
//       按这个规则对字符串降序排序，再依次拼接即可。
//       这是「贪心」：局部两两比较的次序可以传递，所以排序结果是全局最优。
//       特判：如果排完第一个字符串是 "0"，说明全是 0，直接返回 "0"。
//
// 复杂度：O(n·L·log n)，L 为数字位数（sort 的比较是字符串拼接比较）。
//
// 测试用例（对应 main 里的 4 组）：
//   1) [3,30,34,5,9] → "9534330"
//   2) [10,2]        → "210"
//   3) [0,0]         → "0"      （不能返回 "00"）
//   4) [1]           → "1"

#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>

static bool cmp(const std::string &a, const std::string &b) {
    return a + b > b + a;     // a 拼在 b 前面更大，就把 a 排前面
}

std::string largestNumber(const std::vector<int> &nums) {
    std::vector<std::string> s;
    s.reserve(nums.size());
    for (int x : nums) s.push_back(std::to_string(x));

    std::sort(s.begin(), s.end(), cmp);

    if (s.empty() || s[0] == "0") return "0";   // 全 0 的退化情况

    std::string result;
    for (const std::string &x : s) result += x;
    return result;
}

static void check(int id, const std::vector<int> &nums, const std::string &expect) {
    std::string got = largestNumber(nums);
    std::printf("用例 %d: 得到 %s，期望 %s  %s\n",
                id, got.c_str(), expect.c_str(), got == expect ? "OK" : "FAIL");
}

int main() {
    check(1, {3, 30, 34, 5, 9}, "9534330");
    check(2, {10, 2}, "210");
    check(3, {0, 0}, "0");
    check(4, {1}, "1");
    return 0;
}
