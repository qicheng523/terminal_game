# 终端迷宫游戏（Terminal Maze）待办清单

> **当前封箱版本**：`v1.0`（分支：`feat-engine`）  
> **封箱日期**：2026-12-21  
> **自动化提醒**：每周六 11:00（`Asia/Shanghai`）自动读取本文件并提醒未完成项

---

## 已封箱完成（v1.0 快照）

- [x] **迷宫核心引擎**（`include/maze.h` / `src/maze.c`）：`maze_init`（安全归零 + 整数溢出防御 + `3×3` 最小尺寸）、`maze_free`、`maze_cell`、`maze_set_cell`、`maze_generate`（随机 DFS 跨 2 格挖墙 + 偶数尺寸孤岛搭桥）
- [x] **关卡持久化**（`src/maze_io.c` + `assets/levels/level1.map`）：`maze_save` / `maze_load`，支持异常格式防御与 CRLF/LF 兼容，失败 0 泄漏
- [x] **BFS 最短路求解器**（`include/solver.h` / `src/solver.c`）：`solver_bfs`（3 临时数组 + 前驱回溯反转）与 `path_free`
- [x] **终端 UI 与交互**（`include/ui.h` / `src/ui.c`）：`<termios.h>` 免回车输入、方向键与 WASD 双支持、ANSI 彩色双宽方块无闪烁刷新、Unicode 框线 HUD
- [x] **游戏主循环**（`src/main.c`）：移动碰撞、实时提示开关 `H`、重开 `R`、存档 `K`、读档 `L`、退出 `Q` 与现场还原
- [x] **质量守门**：严格编译 `-std=c11 -Wall -Wextra -Werror -Wpedantic` 0 警告；`314 / 314` 单元测试全绿；ASan + UBSan + Valgrind 全链路 0 泄漏、0 错误

---

## 待办清单（v1.1 升级计划）

### 1. Bug 修复
- [ ] **修复状态栏一直显示 `"撞墙了！"` 的 Bug**（`src/main.c:138-144`）：普通移动成功且未抵达终点时，补上 `else { status_msg = "继续前进..."; }`。

### 2. 接口前置重构（为新功能腾出清爽接口）
- [ ] **升级 `include/ui.h`**：
  - 在 `UiKey` 枚举中新增 `UI_KEY_FOG`（`F` 键）和 `UI_KEY_NEXT`（`N` 键）；
  - 新增 `UiState` 结构体（封装 `player_r`、`player_c`、`steps_taken`、`best_steps`、`level`、`fog_enabled`、`elapsed_sec`、`difficulty`、`status_msg`）；
  - 将 `ui_render` 签名简化为 `void ui_render(const Maze *m, const Path *hint, const UiState *st);`。

### 3. 核心玩法与视觉增强
- [ ] **功能 1 · 战争迷雾（Fog of War）**：按 `F` 开关；在 `src/ui.c` 内层渲染循环中先计算曼哈顿距离 `abs(r - st->player_r) + abs(c - st->player_c)`，超过视野半径 `3` 时绘制暗灰迷雾 `\033[90m░░\033[0m`（不暴露墙、路和终点）。
- [ ] **功能 2 · 通关评级 + 计时器 + 理论最优步数**：开局/换关/重开/读档时调用 `solver_bfs` 算出理论最短步数 `best_steps`（算完立刻 `path_free` 防泄漏）；用 `time(NULL) - start_time` 实时计时；通关时按步数倍率评 **S / A / B / C** 级（`<=1.0x` 为 `S`，`<=1.2x` 为 `A`，`<=1.5x` 为 `B`，其余为 `C`）。
- [ ] **功能 3 · GPS 实时重算导航**：开启 `H` 提示后，每次正常移动成功且未通关时，自动释放旧 `hint` 并从新 `(player_r, player_c)` 重跑 `solver_bfs` 实时刷新最短路径。
- [ ] **功能 5 + 当前难度显示 · 多关卡递进模式**：新增 `get_level_config(int level, ...)` 阶梯表：
  - 第 1 关：`11×15` → **简单**
  - 第 2 关：`15×21` → **普通**
  - 第 3 关：`19×29` → **困难**
  - 第 4 关及以上：`23×35` → **地狱**
  - 在 HUD 顶部实时显示当前关卡与难度，按 `N` 键进入下一关（切换尺寸时先 `maze_free(&m)` 并清屏 `\033[2J`）。

### 4. 工程与发布加分项
- [ ] **命令行参数启动**：将 `main` 改为 `main(int argc, char **argv)`，支持 `./build/maze [rows] [cols] [seed]` 自定义迷宫宽高与随机种子。
- [ ] **合并主分支与打 Tag**：待 v1.1 功能定型且 `make all && make memcheck` 全绿后，将 `feat-engine` 合入 `main`（处理旧空壳冲突），打 `v1.0` / `v1.1` Git Tag 并推送到 GitHub。

---

## 随时重启常用命令

```bash
cd /home/mails/dsh_workstation/gemini/terminal_maze
make run            # 编译并启动游戏
make test           # 运行 314 项 ASan + UBSan 单元测试
make memcheck       # 运行 Valgrind 全量内存泄漏检测
make memcheck-game  # 在 Valgrind 下运行交互式游戏做实机检测
```
