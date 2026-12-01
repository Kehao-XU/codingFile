# PJ2 动态竞赛排名与成绩追踪

用胜者树维护动态排名。选手信息存在数组里，树只存「谁更靠前」，每次成绩变化只重算一条从叶子到根的路径。

## 编译与运行

```bash
g++ -O2 -std=c++17 -Wall src/main.cpp  -o output/pj2.exe
g++ -O2 -std=c++17 -Wall src/bench.cpp -o output/bench.exe

# 交互模式
output/pj2.exe data/players.txt

# 按操作文件批量执行（结果见 data/sample_output.txt）
output/pj2.exe data/players.txt data/ops.txt

# 对照实验（默认 100 轮）
output/bench.exe 100
```

不带参数直接运行时，程序会依次尝试 `data/players.txt`、`../data/players.txt` 等位置，所以从 `output/` 里双击也能跑起来。

## 文件说明

| 文件 | 内容 |
|---|---|
| `src/main.cpp` | 主程序：读选手、建树、命令循环 |
| `src/bench.cpp` | 对照实验：胜者树 vs 数组遍历 |
| `data/players.txt` | 初始选手（5 人，叶子数 8，非满二叉树，含同分） |
| `data/ops.txt` | 26 条测试操作，覆盖全部命令和非法输入 |
| `data/sample_output.txt` | 用上面两个文件跑出来的完整输出 |
| `data/bench_result.txt` | 对照实验的原始结果 |
| `report.md` | 设计说明、复杂度、测试与实验报告 |

## 命令

```
winner              查看当前第一名
top k               前 k 名（用胜者树连续取，不排序）
update 编号 新成绩   修改成绩，只重算相关路径
withdraw 编号        退赛，保留成绩但不参与排名
restore 编号         恢复参赛
new 编号 姓名 成绩 T/F  新增选手，同时追加到选手文件
show                按层打印胜者树的编号
quit                退出
```

注意 `new` 会往 `data/players.txt` 追加一行。反复跑 `ops.txt` 之前先把文件恢复成 5 行，否则每跑一次多一个 0006（重复编号会被加载阶段跳过，不影响正确性，但数据会变脏）。
