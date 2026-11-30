// lab10-03.cpp — 字母异位词分组
//
// 题目：给定字符串数组，把所有字母异位词（字母相同、顺序不同）分到同一组。
// 示例：["eat","tea","tan","ate","nat","bat"]
//       → [["eat","tea","ate"], ["tan","nat"], ["bat"]]
//
// 思路：给每个字符串算一个「与顺序无关」的 key，异位词的 key 必然相同。
//   做法一：把字符串排序，key 就是排好序的串，O(L log L)。
//   做法二：统计 26 个字母的出现次数，拼成 key，O(L)。这里用做法二，
//           因为它在长字符串上更快，也顺便展示了计数法的写法。
//
// 复杂度：时间 O(n·L)，空间 O(n·L)，n 为字符串个数，L 为平均长度。
//
// 测试用例（对应 main 里的 3 组）：
//   1) ["eat","tea","tan","ate","nat","bat"] → 3 组，分别是 3/2/1 个
//   2) [""]                                  → 1 组，组内一个空串
//   3) ["a"]                                 → 1 组
//   另外会打印分组内容，便于肉眼核对。

#include <algorithm>
#include <cstdio>
#include <string>
#include <unordered_map>
#include <vector>

std::vector<std::vector<std::string>> groupAnagrams(const std::vector<std::string> &strs) {
    std::unordered_map<std::string, std::vector<std::string>> buckets;

    for (const std::string &s : strs) {
        int cnt[26] = {0};
        for (char c : s) ++cnt[c - 'a'];      // 只考虑小写字母

        // 用 "出现次数" 序列作为 key，比如 "1#0#2#..." 这种形式
        std::string key;
        key.reserve(52);
        for (int i = 0; i < 26; ++i) {
            key += std::to_string(cnt[i]);
            key += '#';
        }
        buckets[key].push_back(s);
    }

    std::vector<std::vector<std::string>> out;
    out.reserve(buckets.size());
    for (auto &kv : buckets) out.push_back(kv.second);

    // 哈希表遍历顺序不固定，排序一下让输出稳定，方便对比
    for (auto &g : out) std::sort(g.begin(), g.end());
    std::sort(out.begin(), out.end());
    return out;
}

static void printGroups(const std::vector<std::vector<std::string>> &groups) {
    std::printf("[");
    for (std::size_t i = 0; i < groups.size(); ++i) {
        std::printf("%s[", i ? " " : "");
        for (std::size_t j = 0; j < groups[i].size(); ++j) {
            std::printf("%s\"%s\"", j ? " " : "", groups[i][j].c_str());
        }
        std::printf("]");
    }
    std::printf("]\n");
}

static void check(int id, const std::vector<std::string> &strs, std::size_t expectGroups) {
    auto groups = groupAnagrams(strs);
    std::printf("用例 %d: %zu 组（期望 %zu）  %s\n",
                id, groups.size(), expectGroups,
                groups.size() == expectGroups ? "OK" : "FAIL");
    printGroups(groups);
}

int main() {
    check(1, {"eat", "tea", "tan", "ate", "nat", "bat"}, 3);
    check(2, {""}, 1);
    check(3, {"a"}, 1);
    return 0;
}
