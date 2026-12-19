# 06 Ubuntu 单人协作交接与可验证自检说明

> **项目名称**：基于 C 语言的终端迷宫探索与寻路引擎  
> **交接时间**：2026-12-15  
> **交接目标**：从 Windows（MinGW 无 `libasan`）无缝切换到 **Ubuntu 虚拟机内的 Antigravity** 继续以「用户手写核心引擎 + AI 扮演虚拟队友 A/B」模式开发  
> **GitHub 仓库**：`https://github.com/qicheng523/terminal_game.git`

---

## §1 可验证项目快照（Ubuntu 端一键核对）

### 1.1 Git 仓库与分支基准

| 项 | 基准值 | 说明 |
| --- | --- | --- |
| Remote (`origin`) | `https://github.com/qicheng523/terminal_game.git` | 远端唯一源 |
| 当前工作分支 | `feat-engine` | 与 `origin/feat-engine` 一致 |
| `feat-engine` Commit SHA | `70ba2fc01a1a7b084f5227aa2cd56eaa432658ba` | `feat(engine): implement and verify maze_init and maze_free` |
| `main` Commit SHA | `ef58fca48973b92cd8e65c5fcd9a6c389c90aaff` | 含队友 A 早期空壳（有中文分号和返回值相反的已知 Bug，单人模式下不建议直接合入旧 `main.c`） |
| 本地未追踪文档 | `docs/03-*.md`、`docs/04-*.md`、`docs/05-*.md`、`docs/06-*.md` | **注意**：若在 Ubuntu 直接 `git clone`，这些文档不在远端，需先在 Windows 提交/推送或手动拷贝 |

### 1.2 核心源码 SHA-256 指纹（用于验证文件 100% 一致）

| 文件 | 行数 | SHA-256 |
| --- | ---: | --- |
| `include/maze.h` | 22 | `61a4683c248d39e2428408f47cbcd7456e40425659052f8685b34fb31ca614dd` |
| `src/maze.c` | 71 | `02be9334ce07e1724f1351a05f0a44874937860e36cc8bcd50906d523d66aac8` |
| `tests/test_maze.c` | 39 | `d5453b48fe6f555337a4d1bc07cec9379b4779653b28a98bb2cea04242642ea4` |

### 1.3 Ubuntu 端一键环境准备与快照验证命令

在 Ubuntu 虚拟机终端执行以下命令，**全部通过即代表交接无损、环境就绪**：

```bash
# 1) 安装编译、ASan 运行库、Make、Valgrind、Git
sudo apt update && sudo apt install -y build-essential valgrind git

# 2) 克隆或进入仓库并切到 feat-engine 分支
# git clone https://github.com/qicheng523/terminal_game.git
# cd terminal_game
git checkout feat-engine

# 3) 验证 Commit SHA
git rev-parse HEAD
# 期望输出: 70ba2fc01a1a7b084f5227aa2cd56eaa432658ba

# 4) 验证核心文件 SHA-256 指纹（3 项均应显示 OK）
sha256sum -c <<'EOF'
61a4683c248d39e2428408f47cbcd7456e40425659052f8685b34fb31ca614dd  include/maze.h
02be9334ce07e1724f1351a05f0a44874937860e36cc8bcd50906d523d66aac8  src/maze.c
d5453b48fe6f555337a4d1bc07cec9379b4779653b28a98bb2cea04242642ea4  tests/test_maze.c
EOF

# 5) 验证工具链支持 -fsanitize=address 与零警告编译
gcc -std=c11 -Wall -Wextra -Werror -fsanitize=address -g -Iinclude \
    tests/test_maze.c src/maze.c -o /tmp/verify_maze && /tmp/verify_maze && rm -f /tmp/verify_maze

# 6) 验证 Valgrind 可用
valgrind --version
```

> **提示**：由于原文件在 Windows 创建（可能含 CRLF 换行符），若 `git clone` 启用了 `core.autocrlf` 导致换行符转为 LF，文件 SHA-256 会变化（属正常现象），此时以第 3 步 Commit SHA 和第 5 步 ASan 编跑通过为准。建议在 Ubuntu 中统一使用 LF 换行符。

---

## §2 严格协作分工红线（Ubuntu Antigravity 必须遵守）

1. **引擎核心 100% 由用户手写（绝对红线）**
   - `src/maze.c`（`maze_init`、`maze_free`、`maze_cell`、`maze_set_cell`、`maze_generate`）和 `src/solver.c`（`solver_bfs`、`path_free`）由用户 100% 独立手写。
   - 无论用户怎么卡壳，AI **严禁直接替用户写出这两个文件的完整函数实现**。
   - AI 只能：画内存布局图、讲数据结构/算法思路、或对用户代码做严苛 Code Review（专查野指针、数组越界、整数溢出、内存泄漏、Double Free、未定义行为、编译警告）。
2. **【虚拟队友 B · 质量守门员 + 关卡持久化】**
   - 根据用户提供的 `include/maze.h` 和 `include/solver.h`：
     - 清理误建的 `Makefile/` 目录与误入库的 `test_maze.exe`，配置 `.gitignore`。
     - 编写严格开启 `-std=c11 -Wall -Wextra -Werror -fsanitize=address -g` 的 `Makefile`（并配套 `valgrind` 的 `memcheck` 目标）。
     - 编写覆盖极端边界（`NULL`、`0x0`、`1x1`、`2x2`、`3x3` 最小合法尺寸、超大溢出尺寸、负坐标/越界坐标、双重释放、无解迷宫等）的 `tests/test_maze.c` 与 `tests/test_solver.c`。
     - 按 `docs/05` 物理隔离约定：在独立文件 `src/maze_io.c` 中实现 `maze_save` / `maze_load`（仅依赖 `include/maze.h` 公开接口）并维护 `assets/levels/level1.map`，绝不修改 `src/maze.c`；待用户删除 `src/maze.c` 中的两个空桩后一起链接。
3. **【虚拟队友 A · 终端 UI】**
   - **触发前提**：必须等到用户的 `maze` 与 `solver` 引擎测试全部 `ALL PASS`（且 ASan / Valgrind 0 泄漏）后再开始。
   - 仅通过用户的 `.h` 公开接口，用**大一基础 C 语法**编写极简 `src/ui.c` 和 `src/main.c`。
   - 代码中**逐处标注每一块动态内存的申请与释放配对**，方便用户逐行做 Code Review。

---

## §3 当前代码与仓库现状盘点（`feat-engine` 分支）

| 路径 | 当前状态 | 阻塞 / 待办项 |
| --- | --- | --- |
| `include/maze.h` | 已定义 `Maze` 结构体与 7 个函数声明（22 行） | 缺少返回值/字符/内存所有权契约注释；文件末尾缺换行符 |
| `src/maze.c` | 已实现 `maze_init`、`maze_free`；其余 5 个函数为空桩（71 行） | 存在第一轮 Code Review 查出的 4 处高/中危缺陷（见 §4）；待手写其余函数 |
| `tests/test_maze.c` | 仅含 4 组基础断言（39 行） | 存在复用未释放 `m` 测失败用例的隐性陷阱；待队友 B 重写为极端边界套件 |
| `include/solver.h` / `src/solver.c` | 尚未创建 | 待用户设计并冻结 `solver.h`，随后手写 `solver.c` |
| `tests/test_solver.c` | 尚未创建 | 待 `solver.h` 冻结后由队友 B 编写 |
| `include/ui.h` / `src/ui.c` / `src/main.c` | `feat-engine` 中不存在（`main` 有残缺旧壳） | 等引擎全绿后由队友 A 重新按冻结 `.h` 极简实现 |
| `Makefile` | **严重异常：被误建成了文件夹**（内含 0 B `Makefile/maze.c`） | 队友 B 第一时间删除目录并新建真正的 `Makefile` 文件 |
| `.gitignore` | 缺失 | 队友 B 创建，忽略 `build/`、`*.o`、`*.exe` 等 |
| `test_maze.exe` | 60,045 B 的 Windows 二进制文件误提交入库 | 队友 B 执行 `git rm` 清理 |
| `assets/levels/level1.map` | 0 B 空文件 | 视 `maze_save`/`maze_load` 格式确定后填充 |

---

## §4 第一轮严苛 Code Review 完整结论（用户待手改清单）

> 当前 `src/maze.c` 在 `-std=c11 -Wall -Wextra -Werror -pedantic` 下 0 warning，但存在以下 **4 个核心隐患** 与细节问题，需用户亲手修复：

1. **[高危 · 有符号整数乘法溢出 → 堆越界] `src/maze.c:16-17`**
   - `int total = m->rows * m->cols;` 在超大尺寸（如 `50000 x 50000`）下会触发有符号 `int` 溢出（UB），可能绕回成小正数导致 `malloc` 成功分配过小内存，后续 `memset`/写入造成严重堆越界。
   - **修复思路**：乘法前先用 `INT_MAX / cols`（及合理的迷宫尺寸上限）判溢出，并用 `size_t` 存储字节数。
2. **[高危 · 失败路径残留野指针 / 半初始化撕裂状态] `src/maze.c:10-21`**
   - 若调用方传入栈上未初始化的 `Maze m`，`maze_init(&m, 0, 0)` 失败返回 `0` 时 `m.grid` 仍是野指针，事后调 `maze_free(&m)` 会直接崩溃；若参数合法但 `malloc` 失败，`m->rows`/`m->cols` 已被改写而 `grid == NULL`，结构体处于撕裂状态。
   - **修复思路**：契约规定 `maze_init` 仅接收未初始化或已释放的 `Maze`；函数内先判 `m == NULL`，只要 `m != NULL` 先把所有字段归零到安全空态，再做尺寸校验与 `malloc`。同时测试代码绝不能拿已持堆内存的 `m` 重复调 `maze_init`（现有 `tests/test_maze.c:23-24` 存在该问题）。
3. **[中危 · `maze_free` 释放后元信息未归零] `src/maze.c:30-41`**
   - 释放 `m->grid` 并置 `NULL` 做得很好，但 `rows`、`cols`、`start_r/c`、`goal_r/c` 仍残留旧值，应一并重置（如 `rows = cols = 0`，起终点归 `-1` 或 `0`）。
4. **[逻辑边界 · 最小尺寸把 `3x3` 误拒了] `src/maze.c:10`**
   - 当前写的是 `rows <= 3 || cols <= 3`（把 `3x3` 拒绝了），用户已拍板 **`3x3` 算合法**，因此应改为 `< 3` 判定，并在 `maze.h` 注释写明。
5. **[模块隔离清理] `src/maze.c:61-71`**
   - `maze_save` 与 `maze_load` 交由【虚拟队友 B】在 `src/maze_io.c` 实现；当队友 B 提交 `src/maze_io.c` 时，用户需删掉 `src/maze.c` 末尾这两个空桩，避免链接期符号重定义错误。
6. **[规范与细节]**
   - `include/maze.h` 补全契约注释（返回值语义、格子字符约定、合法尺寸、越界返回值、内存所有权）。
   - `src/maze.c:17` C 语言中 `malloc` 不需要强转 `(char *)`。
   - `include/maze.h` 与 `src/maze.c` 末尾补上换行符；`maze_set_cell` 声明/定义多余空格清理。

---

## §5 已拍板的 3 条核心接口契约（已锁定，无需再问）

1. **返回值语义**：所有返回 `int` 的引擎函数统一为 **`1 = 成功，0 = 失败 / 无解`**；`maze_cell` 越界或空指针返回 **`'\0'`**。
2. **最小合法尺寸**：**`3×3` 合法**（`rows < 3 || cols < 3` 拒绝；`0×0`、`1×1`、`2×2`、负数均返回 `0`）。
3. **`maze_save` / `maze_load` 分工**：**不由用户在 `src/maze.c` 手写**，归【虚拟队友 B】在独立文件 `src/maze_io.c` 中按 `include/maze.h` 签名实现（附 `assets/levels/level1.map`）；用户手写部分聚焦 `src/maze.c` 核心 5 函数 + `src/solver.c`。

---

## §6 复制即用：给 Ubuntu Antigravity 的第一句交接指令

在 Ubuntu 的 Antigravity 打开本项目后，直接把下面这段发给它即可无缝续接：

```text
请先阅读项目中的 docs/06-Ubuntu单人协作交接与自检说明.md，并按 §1.3 执行一次快照校验。
请确认完全遵守 §2 的全部协作红线（绝对不要替我写 src/maze.c 和 src/solver.c 的完整函数实现），并按 §5 已锁定的 3 条契约执行：
1. 返回值语义：1 = 成功，0 = 失败（maze_cell 越界返回 '\0'）
2. 最小合法尺寸：3x3 合法（rows < 3 || cols < 3 拒绝）
3. maze_save / maze_load：由你作为【虚拟队友 B】在独立的 src/maze_io.c 中实现（绝不修改 src/maze.c）

确认后，请你先以【虚拟队友 B】身份：
1) 清理误建的 Makefile/ 目录和 test_maze.exe，建好 .gitignore；
2) 编写严格开启 -std=c11 -Wall -Wextra -Werror -fsanitize=address -g 的 Makefile（含 valgrind memcheck 目标）；
3) 编写覆盖极端边界（NULL、0x0、1x1、2x2、3x3 合法、超大溢出尺寸、负/越界坐标、Double Free 等）的 tests/test_maze.c。
我同步按 §4 手改 include/maze.h 和 src/maze.c，改完发你做第二轮 Code Review。
```
