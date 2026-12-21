# 终端迷宫探索与寻路游戏（Terminal Maze）

> 基于 **C11** 实现的 Linux 终端迷宫探索与 BFS 最短路寻路引擎（**v1.0 已封箱**）。  
> 零第三方依赖、严格编译零警告、ASan + UBSan + Valgrind 全链路零内存泄漏。

## 项目特性（v1.0）

- **随机迷宫生成**：基于随机 DFS（Fisher-Yates 方向洗牌）跨两格挖墙，保证外围全墙、同种子可复现，并自动搭桥消除偶数尺寸孤岛。
- **BFS 最短路径求解**：广度优先搜索 + 前驱数组 `parent` 两趟回溯反转，实时计算玩家当前位置到终点的最少步数路径。
- **关卡持久化**：支持迷宫文本格式读写（`maze_save` / `maze_load`），具备空指针、非法字符、截断、越界起终点等完整防御与 CRLF/LF 兼容。
- **彩色无闪烁终端 UI**：基于 POSIX `<termios.h>` 的免回车按键响应（支持 `WASD` 与方向键 `↑↓←→`），双宽方块 + ANSI 色彩 + `\033[H` 原地重绘 + `\033[K` 残影清除 + Unicode 边框。
- **严苛质量保障**：默认开启 `-std=c11 -Wall -Wextra -Werror -Wpedantic`，配套极端边界单元测试套件（`314 / 314` 通过）与 Valgrind 内存检测。

## 目录结构

```text
terminal_maze/
├── Makefile                    # 一键构建、运行、测试与 Valgrind 检测
├── README.md                   # 项目说明（本文件）
├── TODO.md                     # v1.1 升级待办清单
├── .gitignore                  # 忽略构建产物与临时文件
├── include/
│   ├── maze.h                  # 迷宫结构体与核心/持久化接口
│   ├── solver.h                # Path 结构体与 BFS 求解器接口
│   └── ui.h                    # 按键枚举与终端 UI 接口
├── src/
│   ├── maze.c                  # 迷宫生命周期、安全读写与随机 DFS 生成
│   ├── maze_io.c               # 关卡文件保存与加载（物理隔离模块）
│   ├── solver.c                # BFS 最短路求解与路径释放
│   ├── ui.c                    # termios 原生按键输入与 ANSI 彩色渲染
│   └── main.c                  # 游戏主循环状态机与资源收尾
├── tests/
│   ├── test_maze.c             # 迷宫与持久化极端边界测试（250 项断言）
│   └── test_solver.c           # BFS 寻路正确性与最优性测试（64 项断言）
├── assets/
│   └── levels/
│       └── level1.map          # 默认 11×13 可解关卡文件
└── docs/                       # 团队协作与交接文档（00~06）
```

## 模块职责

| 模块 | 文件 | 职责说明 |
| --- | --- | --- |
| **迷宫核心引擎** | `include/maze.h`、`src/maze.c` | 管理 `Maze.grid` 内存生命周期（防整数溢出、失败归零、防 Double Free）、行优先安全读写与随机生成 |
| **关卡持久化** | `src/maze_io.c` | 仅依赖 `maze.h` 公开接口实现文本格式存档/读档，默认读取 `assets/levels/level1.map` |
| **寻路引擎** | `include/solver.h`、`src/solver.c` | 使用 `queue` / `visited` / `parent` 临时数组执行 BFS 并返回最短路 `Path` |
| **终端交互与渲染** | `include/ui.h`、`src/ui.c` | `<termios.h>` 免回车按键映射、方向键解析、ANSI 彩色双宽渲染与退出终端还原 |
| **游戏总控** | `src/main.c` | 串联初始化、渲染、按键分发、碰撞/通关判定与退出资源清理 |

## 环境依赖

- Linux / Ubuntu（需支持 POSIX `<termios.h>` 与 ANSI 转义码）
- `gcc`（支持 C11、AddressSanitizer 与 UBSan）
- `make`
- `valgrind`（可选，用于 `make memcheck` 内存泄漏检测）

Ubuntu 快速安装依赖：

```bash
sudo apt update && sudo apt install -y build-essential valgrind git
```

## 构建、运行与测试

```bash
make all            # 编译游戏（build/maze）并运行全部 314 项单元测试
make run            # 编译并启动终端迷宫游戏
make test           # 运行 maze + solver 全部单元测试（ASan + UBSan）
make memcheck       # 运行 maze + solver 的 Valgrind 完整内存泄漏检测
make memcheck-game  # 在 Valgrind 下运行交互式游戏进行实机检测
make clean          # 清理 build/ 构建产物
```

其他常用单模块目标：`make test-init`、`make test-cell`、`make test-gen`、`make test-io`、`make test-solver`、`make check-ui`、`make game`、`make help`。

## 操作说明

| 按键 | 功能 |
| --- | --- |
| `W` / `A` / `S` / `D` 或 `↑` `↓` `←` `→` | 上 / 左 / 下 / 右移动 |
| `H` | 开关提示（实时计算玩家当前位置到终点的 BFS 最短路） |
| `R` | 使用新种子重新生成当前迷宫 |
| `K` | 将当前迷宫存档到 `build/save.map` |
| `L` | 优先读取 `build/save.map`，不存在时加载 `assets/levels/level1.map` |
| `Q` | 退出游戏并恢复终端显示 |

## v1.0 封箱验收指标

- **编译标准**：`gcc -std=c11 -Wall -Wextra -Werror -Wpedantic`（0 警告、0 错误）
- **单元测试**：`test_maze` **250 passed, 0 failed**；`test_solver` **64 passed, 0 failed**（合计 **314 / 314**）
- **内存检测（Valgrind）**：单元测试与交互实机测试均为 **`0 bytes in 0 blocks`**、**`0 errors`**

## 后续规划

待修复 Bug 与 v1.1 计划功能（战争迷雾、通关评级与计时、GPS 实时重算、多关卡递进与难度显示、命令行参数等）详见 [TODO.md](TODO.md)。
