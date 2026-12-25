# NOTES · 数据结构（全学期）交接

> 给下一个会话 / 另一台电脑用。读完这一页就够，不要再去读课件原文和学案全文。
> 最后更新：2026-12-25

## 一句话现状

复旦《数据结构》全学期材料已完成：13 讲学案（chapter-1 到 chapter-6-2 是期中前 8 讲；chapter-7-1 到 chapter-9 是期中后 5 讲），13 次 lab 的代码，两个项目（PJ1 Zuma、PJ2 胜者树排名），期中 + 期末的总复习与冲刺稿，22 个可视化动画，课件末尾作业题汇总。

仓库：`git@github.com:Kehao-XU/codingFile.git` 的 `DataStructure/`，分支 `main`，本文写时最新提交 `d42d9c5`（`git log -1` 看实际）。

## 换电脑继续

```powershell
git clone git@github.com:Kehao-XU/codingFile.git
cd codingFile/DataStructure
```

**1. 不在 git 里的东西**（被 `.gitignore` 排除，需要从旧电脑拷过去或重新生成）：

- `课件/` —— 13 份 chapter pptx 原件（二进制，不入库）。拷过来后用 `python tools/extract_pptx.py 课件/*.pptx` 重新生成 `material/*.txt`。
- `material/` —— 课件抽取文本 + 试卷（`material/exams/` 里有 2011/2012/2023/2025 期中，2012/2023/2024 期末）。不想拷的话按 `lessons/期中总复习.md`、`lessons/期末总复习.md` 里的链接重新下载，再用 `pdftotext -enc UTF-8 输入.pdf 输出.txt` 抽文本。
- `.vscode/` —— 本机编辑器配置（编译到 `output/` 的任务、UTF-8 终端、g++ IntelliSense）。要同样体验就从旧电脑 `DataStructure/.vscode/` 拷过去，里面 `C:/msys64/...` 的路径按新机器改。
- 所有 `output/`、`build/`、`*.exe` —— 编译产物，重新编译即可。
- `projects/zuma/zuma_25303050130.zip` —— 提交包，没入库。

**2. 工具**：Windows + MSYS2 mingw64。需要 `g++`（C++17，系统 PATH 里）；python 3 只用于 `tools/extract_pptx.py`（纯标准库）；node 只用于 `tools/viz_check.js`（可选）；`pdftotext`（MiKTeX 自带）用于抽试卷 PDF。检查 `g++ --version`，缺的话在 MSYS2 终端里装：

```
pacman -S --needed mingw-w64-x86_64-gcc mingw-w64-x86_64-gdb
```

**3. GitHub 认证**：旧电脑用 `~/.ssh/id_rsa`（已在 GitHub 注册）。新电脑生成一把新 key 贴到 GitHub → Settings → SSH and GPG keys；不配 SSH 就用 HTTPS + PAT。

**4. 全局 OpenCode 配置**不在仓库：旧机 `C:\Users\29606\.config\opencode\AGENTS.md`（Bella 设定 + 三条工作规则：对话纯文本数学、文档 KaTeX；开 lab 前先列全量依赖并逐项验证；编译产物不进源码目录）。要延续同样的工作方式，一并拷过去。

## 目录

| 路径 | 内容 |
|---|---|
| `lessons/Lesson1`–`Lesson13/` | 学案 `学案NN_*.md` + `src/`（TODO 骨架）+ `solution/`（参考答案）+ `log/`（实测日志）+ `output/`（exe，忽略） |
| `lessons/期中总复习.md`、`期中冲刺.md` | 期中八讲汇总 / 精简版（速查 + 填空 + 手算 + 默写 + 简答） |
| `lessons/期末总复习.md`、`期末冲刺.md` | 期末（第 9–13 讲）汇总 + 前半学期速查 + 30 条易错点 + 期末真题分析 / 精简版 |
| `lessons/课后习题.md` | 13 份 PPT 末尾「作业」页的题目 |
| `lessons/viz/index.html` | 22 个自包含 HTML 动画（期中前内容），双击即看，无外部依赖 |
| `labs/lab01-…lab13-sort/` | 13 次 lab：`src/` + `output/`（exe）；索引在 `labs/README.md` |
| `projects/zuma/` | PJ1（Zuma），CMake 工程 |
| `projects/pj2-ranking/` | PJ2（胜者树动态排名），含对照实验、报告、测试数据 |
| `projects/PJ2需求文档.pdf` | PJ2 题目 |
| `labs/Lab12.pptx`、`labs/Lab13.pptx` | 最后两次 lab 的题目（Lab10/Lab11 的 pptx 不在仓库） |
| `tools/extract_pptx.py`、`tools/viz_check.js` | 课件抽取 / 动画几何检查 |
| `HANDOFF.md` | 本文件 |

## 学案 / 代码约定（改之前先读）

1. **学案结构**：概念骨架 → 重点小节（只详写考试密度高的）→ 代价表 → 动手 → 易错点 → 自测 → 一句话带走 → 延伸阅读。不写"很重要""要注意"这类空话，同一件事只说一遍。
2. **符号先定义后使用**：不能出现没定义的变量。例如求和里要写明"m = ⌊log₂n⌋，r = 0..m 表示外层第 r+1 次执行"。
3. **数学记号**：文档内全部 KaTeX。行内 `$...$`，独立 `$$...$$`。禁止 Unicode 上下标（`n₀`、`2ⁿ`）；裸下划线必须进数学并补花括号（`a_ij` → `$a_{ij}$`）；代码块和行内代码不动；代码标识符、文件路径、链接 URL 里保留 `_`。（这条只管写进文件的内容；**对话里一律纯文本**，终端不渲染 LaTeX。）
4. **旁注体例**：`> 旁注｜……` 放可跳过的展开，`延伸阅读` 放外链。每讲 1-3 处，不要泛滥。
5. **代码**：C++17，C 风格，不依赖第三方库；`g++ -O2 -std=c++17 -Wall` 必须零警告；输出写进 `log/*.txt`，学案里的数字必须与实测一致。
6. **图示**：AVL 旋转这类图必须把提到的结点都画出来，图中结点高度要对得上（学案 10 返工过两次，就是因为图里没有 D/E 却写了高度）。

## 学案与课件的对应

- 期中前：chapter-1→L1、2-1→L2、2-2→L3、**chapter-3→L4 串**、**chapter-4→L5 栈和队列**、chapter-5→L6 递归和广义表、6-1→L7 树与二叉树、6-2→L8 二叉树续。
- 期中后：7-1→L9 搜索、7-2→L10 AVL 与哈希、8-1→L11 图、8-2→L12 图（二）、9→L13 排序。

## lab 清单

- `lab09-bst`：`lab9-01/02/03.cpp`（范围和、第 k 小、迭代器）
- `lab10-hash-containers`：`lab10-01/02/03.cpp`（差值限定、最长连续序列、异位词分组）
- `lab11-graph`：`Lab11-01/02/03.cpp`（钥匙和房间、冗余连接、最小费用连通）
- `lab12-graph-topo`：`lab12-01/02/03.cpp`（分组拓扑、限中转最短路、并行课程）
- `lab13-sort`：`Lab13-01/02/03.cpp`（相对排序、最大数、逆序对）

编译：在各自 lab 目录下 `g++ -O2 -std=c++17 -Wall src/xxx.cpp -o output/xxx.exe`；VS Code 里打开某个 cpp 按 `Ctrl+Shift+B` 自动编到 `output/` 并运行。提交：三个 cpp 压成「学号-姓名-labN.zip」（大小写按 PPT 要求：Lab11、Lab13 用大写 `Lab`）。

## PJ2 怎么跑

```bash
cd projects/pj2-ranking
g++ -O2 -std=c++17 src/main.cpp  -o output/pj2.exe
g++ -O2 -std=c++17 src/bench.cpp -o output/bench.exe
output/pj2.exe data/players.txt data/ops.txt      # 用 data/sample_output.txt 对照
output/bench.exe 100                               # 对照实验，结果在 data/bench_result.txt
```

注意 `new` 命令会往 `data/players.txt` 追加一行（题目要求）；跑完 `ops.txt` 要把 players.txt 还原成 5 行。

## 已完成的关键数字（可直接引用，不必重跑）

- 顺序表平均移动：插入 $n/2$、删除 $(n-1)/2$
- 最坏输入上 BF 185 次比较、KMP 82 次、BM 37 次；普通文本上 BF 59、KMP 108、BM 16
- Hanoi 移动 $2^n-1$；Fib(30) 递归调用 2,692,537 次；8 皇后 92 解
- 堆排序结果正确；Huffman 权值 {7,5,4,2} 的 WPL = 35
- Catalan $b_0..b_8$ = 1,1,2,5,14,42,132,429,1430
- 搜索：n=15 时顺序总比较 120（ASL 8.00），折半总比较 49（ASL 3.27）；BST 插入 50 30 70 20 40 60 80 树高 3，升序插入 n=1000 树高 1000
- AVL 插入 16 3 7 11 9 26 18 14 15：旋转 5 次（LL1 RR1 LR2 RL1），树高 4；哈希 8 个名字 m=26 线性探查 ASL 18/8=2.25，拉链法 13/8≈1.62
- 图（6 顶点 10 边，边表见学案 11）：DFS 0 1 2 3 5 4，BFS 0 1 2 3 4 5；Prim 与 Kruskal 总权值都是 15
- 图二：Dijkstra dist 0 10 50 30 60；拓扑 0 1 2 3 4 5；关键路径 ve 0 3 2 6 8 9、vl 0 4 2 6 8 9，关键活动 a2 a4 a6 a7 a8，长度 9
- 排序（49 38 65 97 76 13 27 49 55 4）：插入 33/45、冒泡 45/81、选择 45/24、希尔 29/57、归并 22/68、快排 33/36、堆排 41/71、基数 0/20（比较/移动）；快排有序 n=1000 比较 499500
- 哈希表 HT[13] 线性探查插入 12,23,45,57,20,03,78,31,15,36：ASLsucc = 14/10 = 1.4

## 走过的坑

- PowerShell 的 `>` 重定向会先按 936 解码外部程序输出、再写 UTF-16：中文全乱，文件也变 UTF-16。要重定向用 `cmd /c "xxx.exe > out.txt"`（字节透传，UTF-8），或者让程序自己写文件。
- 管道接 python 输出也一样按 936 解码：在脚本里 `sys.stdout.reconfigure(encoding="utf-8")`，或别用 `| Select-Object` / `| Out-File` 接。
- 源码、日志、md 统一 **UTF-8 无 BOM**，不要转 GBK：g++ 把字符串字节原样编进 exe，日志也是 UTF-8。
- 骨架文件的函数体只有 `// TODO`，`-Wall` 的 `-Wreturn-type` 警告是预期的；`solution/` 必须零警告。
- `python tools/extract_pptx.py` 的输出别经过 PowerShell 管道；`tools/viz_check.js` 抓几何问题（越界、重叠），抓不到字形。

## 上下文开销：context-report.py

路径：`C:\Users\29606\.config\opencode\scripts\context-report.py`

```powershell
python C:\Users\29606\.config\opencode\scripts\context-report.py
python ... --session ses_xxx     # 指定会话
python ... --all                 # 列出所有会话，按输入量排序
python ... --top 10              # 最大的 10 个工具输出
python ... --dir <path>          # 指定项目目录（默认当前目录）
```

脚本只读 SQLite（`~/.local/share/opencode/opencode.db`），不改数据。统计的是**字符数**；本项目的实测换算率约 1.8 字符/token（除以 1.8 约等于 token）。输出只看两处：`合计`（每轮重发字符数）和 `最大的工具输出`（用完不再回看的条目占比）。`死重` 只是下限。

## 待办

- 学期内容已齐，没有未完成材料。
- 仓库里还差两样：`labs/Lab10.pptx`、`labs/Lab11.pptx`（题目原件，代码已做完）；`projects/zuma/zuma_25303050130.zip` 未跟踪（要留备份就 `git add`）。
- 继续新内容时照旧流程：抽 PPT → 学案（同上结构）+ `solution/` + `src/` 骨架 + `log/` 实测 → 更新本文件和 README。

## 附：抽取课件文本（`tools/extract_pptx.py`）

```powershell
python tools/extract_pptx.py 课件/*.pptx --brief      # 全部重抽，只回报路径/页数/行数
python tools/extract_pptx.py 课件/chapter-9-full.pptx # 单份，回报带行号的目录
```

正文写进 `material/<stem>.txt`（已 gitignore，可随时重建），stdout 只留目录。要精确引用时按目录给的行号 grep，不要整文件读：

```powershell
grep -n "isp" material/chapter-4-full.txt
```

幻灯片顺序取自 `presentation.xml` 的 `sldIdLst`，不靠文件名。

派给子会话时就一句话：「跑 `tools/extract_pptx.py` 抽某章，把回执发我」。它读多少都不进主上下文。

坑：不要在 PowerShell 里管道接它——`| Select-Object`、`| Out-File` 会按 936 解码，中文变乱码。直接看输出，或让它写文件再用 grep。
