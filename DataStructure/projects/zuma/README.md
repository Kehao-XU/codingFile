# 祖玛彩球连锁消除（命令行版）

数据结构课程 Project 1。彩球在轨道上排成链，玩家把手中彩球插入指定位置，形成 3 个及以上同色连续球即消除，
并可继续触发连锁消除；每个有效回合等待区会放入一个彩球。

- 需求：[Project 1 - Zuma.md](<./Project 1 - Zuma.md>)
- 架构与规则裁定：[ARCHITECTURE.md](./ARCHITECTURE.md)

---

## 1. 数据结构设计（本项目重点）

| # | 数据结构 | 使用位置 | 选择理由 | 复杂度 |
| --- | --- | --- | --- | --- |
| 1 | **双向链表** `std::list<Ball>` | 轨道球链 `Track` | 任意位置插入 O(1)（`FIRE n`）；消除时一次区间删除 `erase(first,last)`；插入/删除**不使其他节点迭代器失效**，连锁时可安全持有断点两侧迭代器；`prev/next` 双向遍历正是"向左、向右收集同色段"所需 | 定位 O(N)、插入 O(1)、区间删除 O(k) |
| 2 | **队列** `std::deque<Ball>`（FIFO 语义） | 等待区 `FeedQueue` | 等待区严格先进先出，`pop_front` 对应"球滚入轨道"；底层用 `deque` 而非 `std::queue`，因为界面要**只读遍历**尚未入轨的球（`std::queue` 不提供迭代器） | 出入队 O(1)、显示遍历 O(m) |
| 3 | **环形缓冲** `std::string` + 取模游标 | 弹药 `AmmoGenerator` | 弹药是无限循环序列，`cursor = (cursor+1) % len` 直接建模"取完从头再来"，无需扩容或重复拷贝 | O(1)，空间 O(len) |
| 4 | **栈（LIFO）** `std::vector<GameState>` 尾部进出 | 撤销历史 `Game::history_` | 撤销只可能"最近一次最先撤"，与栈同构；尾部 `push/pop` 摊还 O(1)，容量上限 64 丢弃最旧快照 | O(1) 摊还 |
| 5 | **哈希表** `std::unordered_map<char, ColorInfo>` | 颜色表 `ColorRegistry` | 颜色字母 → 显示样式按键查表，渲染时每球一次；未注册颜色走兜底分支而**不抛异常** | O(1) 平均 |
| 6 | **向量** `std::vector` | 关卡菜单、连锁记录、状态快照 | 元素少、需顺序遍历或下标访问 | — |

**三条关键结论**

- **轨道为什么不用数组 / `vector`**：数组在中间插入、区间删除都要整体搬移（O(N)），且 `erase` 之后所有
  迭代器失效；而连锁消除必须在删除后继续使用"断点两侧"的迭代器。链表一次解决这两个问题，代价只是
  失去随机访问——本项目的定位只需从表头走一遍（O(N)，N ≤ 几十），完全可以接受。
- **消除/连锁怎么用链表**：以种子球为基准，向左、向右各扩展一次收集极大同色段（`CollectRun`）；段长 ≥ 3
  就整段 `erase`，**先记下左右邻居**，删除后若两侧同色，则以右侧球作为下一轮种子继续（连锁）。
- **撤销为什么是"栈 + 快照"**：`GameState` 把轨道、等待区、弹药游标、手持球、计分打包成可拷贝的值对象，
  每个合法回合开始前入栈；`UNDO` 就是弹栈恢复，一次回到上一回合开始前。

## 2. 构建与运行

```powershell
powershell -ExecutionPolicy Bypass -File .\build.ps1   # Windows 一键编译并复制 levels/
.\build\zuma.exe                                       # 自动扫描 levels/ 弹出关卡菜单
.\build\zuma.exe levels\level1.txt                     # 直接进入指定关卡
.\build\zuma_tests.exe                                 # 运行单元测试
```

也可用 CMake（`cmake -S . -B build && cmake --build build`）或单条 `g++` 命令，详见 `ARCHITECTURE.md` 第 6 节。

## 3. 命令与规则（概要）

| 命令 | 说明 |
| --- | --- |
| `FIRE <n>` / `F` | 把当前球插入到位置 `n` 之前，`1 ≤ n ≤ 轨道长度+1`（`n = 长度+1` 即放到入口端） |
| `DROP` / `D` | 丢弃当前球（不触发消除，但仍算一个有效回合） |
| `SHOW` / `S` | 重绘当前状态 |
| `UNDO` / `U` | 撤销上一回合（可连续撤销，最多 64 步） |
| `HELP` / `H` / `?` | 帮助页；看完输入任意其他命令即返回游戏 |
| `QUIT` / `Q` / `EXIT` | 退出本局 |

- **回合顺序**：操作 →（仅 `FIRE`）普通消除与全部连锁 → 等待区入 1 球 → 更新手持球 → 判胜负。
- **消除**：与插入球相连的同色段 ≥ 3 即消除；断点两侧重新合并成 ≥ 3 则继续连锁。
- **胜负**：轨道与等待区同时清空 → 胜；**回合末**轨道长度 > `MAX_LENGTH` → 负（插入造成的瞬时超限不算）。
- **计分**：第 r 轮消除 k 个球得 `k × 10 × r`（连锁倍率递增）；非法输入不消耗彩球、不推进回合。

### 关卡文件

```text
NAME=新手关            # 可选，缺省用文件名
ACTIVE=RRBBRR          # 开局已在轨道的彩球
FEED=GBYPRGBGYRBPYG    # 之后依次进入轨道的彩球
AMMO=BBGYRRGBYPRG      # 弹药循环规律
MAX_LENGTH=12          # 轨道上限（1..999）
```

支持 `#` 注释、空行、BOM 与 CRLF；字段缺失或非法会给出文件名 + 行号。

## 4. 目录与测试

```text
zuma/
├─ src/core/     领域层：Track / EliminationEngine / FeedQueue / AmmoGenerator /
│                ScoreBoard / Level / LevelLoader / Game / ColorRegistry / GameState
├─ src/cli/      表现层：CommandParser / ConsoleView / ConsoleApp
├─ src/util/     文本工具与 ANSI 探测
├─ tests/        单元测试（自建轻量框架，无第三方依赖）
├─ levels/       level1.txt / level2.txt / demo.txt（教学关，`FIRE 3` 一次演示消除+连锁+胜利）
└─ build.ps1 / CMakeLists.txt
```

测试覆盖：链表轨道的插入/删除/边界、多轮连锁（含链首链尾）、弹药循环周期、等待区 FIFO、
关卡解析的各类非法输入、回合流水线（含"非法输入零副作用"与"瞬时超限不判负"）、撤销与历史栈、
渲染与清屏开关。当前 **390 项检查全部通过**，`-Wall -Wextra` 零警告。
