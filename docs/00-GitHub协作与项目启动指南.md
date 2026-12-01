# 00 GitHub 协作与项目启动指南

> **项目名称**：基于 C 语言的终端迷宫探索与寻路引擎
> **文档版本**：v1.0
> **文档用途**：大一团队从零开始的 GitHub 协作实操手册。教大家把本地 `终端迷宫游戏` 工程搬上 GitHub、加队友、配 `.gitignore`、首次推送，以及一套**绝对不冲突**的多人分支工作流。
> **适用对象**：成员 C、A、B。开工第一天照做即可，命令可**即拷即用**。
> **建议顺序**：先读 §1 建仓库 → §2 配 `.gitignore` → §3 首次 Push → 队友按 §4 加入 → 之后日常按 §5 铁律协作。

> **一句话总纲**：`main` 分支永远只放**能编译、能跑**的代码；每个人只在**自己的功能分支**上写代码，写完用 **Pull Request** 合回 `main`。这样哪怕三个人同时改，也几乎不可能冲突。

---

## §1 第 0 步：在 GitHub 网页上创建仓库

### 1.0 前置准备（三个人都先做）

- [ ] 三个人各自在 [github.com](https://github.com) 注册一个账号，**记牢用户名和密码**（用户名会成为队友邀请你的凭据）。
- [ ] 想好仓库由谁当 "Owner"（仓库主）。**建议由 C 当仓库主**——C 是引擎核心、最早开工，也方便后续统一管理。Owner 的账号就是"主人"，其他两人是"协作者"。
- [ ] 约定好 Owner 的 GitHub 用户名，发给另外两人。

> 为什么要有账号？因为 GitHub 仓库必须挂在某个人的账号名下，而协作者加入需要"用户名 / 邮箱"来精确邀请，不能光靠口头说"你拉我一下"。

### 1.1 建仓库：网页点哪里

1. 浏览器打开 [github.com](https://github.com)，**登录 Owner 的账号**。
2. 点页面**右上角的 `+` 号**，下拉菜单里点 **`New repository`**（新建仓库）。
3. 按下面的表格填写表单：

| 表单项 | 怎么填 | 为什么 |
| --- | --- | --- |
| **Owner** | 下拉框保持默认（就是你自己的账号） | 仓库挂在你自己名下 |
| **Repository name** | 建议填 `terminal-maze` | 见下方"仓库名建议" |
| **Description**（可选） | 填一句 `C 语言终端迷宫游戏（课程团队项目）` | 方便老师和队友一眼看懂 |
| **Public / Private** | 建议选 **Private**（私有） | 见下方"Public 与 Private 的区别" |
| **Add a README file** | **不要勾** | 本地已经有 `README.md`，勾了会重复 |
| **Add .gitignore** | **不要勾** | 我们自己在本地写 C 语言专属的（见 §2） |
| **Choose a license** | **不选** | 课程项目通常不需要开源协议 |

4. 点绿色大按钮 **`Create repository`**。

> ⚠️ **最重要的坑在这里**：**一定不要勾 "Add a README file"、"Add .gitignore"、"Choose a license"**。因为本地 `终端迷宫游戏` 里已经有代码和文档了，如果网页上先自动生成了一份 `README.md`，第一次 Push 时会因为"两边都有历史"而报错拒绝。空仓库 + 本地已有文件，第一次 Push 才最顺。

### 1.2 仓库名建议

| 建议名 | 说明 |
| --- | --- |
| `terminal-maze`（推荐） | 全小写、连字符连接，英文、无空格，一看就懂 |
| `maze-engine` | 也可以，对应项目里的"引擎"定位 |
| `maze-game` | 可以，但容易和其他游戏混淆 |

**命名红线（为什么这么要求）**：

- 只用**小写字母、数字、连字符 `-`**，不要用中文、空格、下划线开头。
- 中文/空格在 URL 里会被转义成乱码，克隆和推送时容易出岔子。
- 本仓库是**代码仓库**，名字要短、稳、全队统一，方便拼 URL。

### 1.3 Public 与 Private 的区别（选哪个）

| 对比项 | Public（公开） | Private（私有） |
| --- | --- | --- |
| 谁能看 | 全互联网任何人 | 只有你 + 你邀请的协作者 |
| 谁能改 | 只有协作者（别人只能看、只能 Fork） | 只有协作者 |
| 适合场景 | 开源、个人作品集、想让别人看到 | 课程作业、团队项目、不想被查重/被抄 |
| 费用 | 免费 | 免费（GitHub 已对个人开放免费私有仓库） |

> **本课程建议选 Private**：代码是三个人的团队作业，公开会带来查重风险，别人还可能"顺手"把代码抄走。私有仓库只有被邀请的人能看，最安全。等答辩结束、想放到简历作品集时，再去 Settings 里改成 Public 也不迟。

### 1.4 邀请两位队友成为 Collaborators（协作者）

> 私有仓库**必须先把队友加为 Collaborators**，否则队友连看都看不到，更别说 clone、push 了。这一步由 Owner（C）在网页操作。

1. 在刚建好的仓库页面，点顶部的 **`Settings`**（设置）标签。
2. 左侧菜单往下找到 **`Collaborators`**（旧版界面在 "Access" → "Collaborators"，新版直接叫 "Collaborators"），点进去。
3. 点中间的绿色按钮 **`Add people`**。
4. 在弹出的框里输入**队友 A 的 GitHub 用户名**（或注册邮箱），点搜索结果里的那个人，再点 **`Add A to this repository`**。
5. 同样操作，把**队友 B** 也加进来。
6. 此时 A、B 的邮箱会收到一封 **邀请邮件**，他们需要**登录自己的 GitHub 点 "Accept invitation"（接受邀请）**，才算正式加入。

> 验证是否成功：邀请被接受后，Owner 回到 `Settings → Collaborators`，能看到 A、B 的头像，状态是绿色的（不再是 "Pending invite" 灰色待定）。**没看到绿色状态 = 还没加成功，队友先别急着 clone。**

---

## §2 第 1 步：配置 C 语言专属 `.gitignore`

### 2.1 为什么 `.o`、`.exe`、`build/` 绝对不能传上去

先用大白话讲清楚：**Git 记录的是"源码"，不是"你电脑上编译出来的垃圾产物"。** C 项目编译时会生成一堆机器码文件，这些东西：

| 产物 | 是什么 | 为什么不能传 |
| --- | --- | --- |
| `*.o` / `*.obj` | 编译 `.c` 得到的中间目标文件 | 换台机器、换个人，重新 `make` 就能生成；传上去只会让仓库无限膨胀 |
| `*.exe` / `maze` / `a.out` | 最终可执行文件（二进制） | 体积大、和平台/机器绑定，你 Windows 编的 `.exe` 到队友 Linux 上根本没用，还可能触发查毒/查重误判 |
| `build/` | 整个编译产物目录 | 里面全是上面那些 `.o`、`.exe`，属于"本地垃圾箱"，不该进版本库 |

**传上去的后果**：

- 仓库越滚越大，clone 一次要下载几十 MB 无意义的二进制。
- 三个人 `pull` 下来一堆互相不兼容的 `.o`/`.exe`，编译报"undefined reference"还查不出来原因。
- 提交历史里全是"又编译了一次"的垃圾提交，老师评审/查重时看到一堆二进制很减分。
- 严重时还会把**内存检测、路径信息、本机用户名**等隐私带进公开历史。

**一句话结论**：`.gitignore` 就是一张"告诉 Git 哪些东西别管"的清单。写完它，`git add .` 时这些产物会被**自动跳过**，眼不见心不烦。

### 2.2 谁来写：B（守门员）

`.gitignore` 是 B 的职责（见 `README.md` 分工表）。**B 在 §3 首次 Push 之前，先把这份文件建好**，否则第一次 `git add .` 会把产物全带进去。

### 2.3 完整 `.gitignore` 内容（直接复制）

> 文件位置：`终端迷宫游戏/.gitignore`（在项目根目录下新建）。

```gitignore
# ===== 编译产物（C 项目最核心的忽略项） =====
*.o
*.obj
*.a
*.so
*.dll
*.exe
*.out

# ===== 本项目最终可执行文件 =====
# Windows 下是 maze.exe，Linux/WSL 下是 maze
maze
maze.exe

# ===== 编译产物目录 =====
build/
dist/

# ===== 内存检测 / 调试残留 =====
vgcore.*
core
core.*

# ===== 编辑器与操作系统文件 =====
.vscode/
.idea/
*.swp
*~
.DS_Store
Thumbs.db
```

### 2.4 验证 `.gitignore` 是否生效

以后每次 `git add .` 之后，用下面这条确认"该忽略的都没进暂存区"：

```bash
git status
```

期望看到：输出里**没有** `build/`、`*.o`、`maze`、`maze.exe` 这些文件；如果已经编译过产生了产物，它们会**完全不出现**（而不是显示成 "modified"）。

> 如果某文件已经**被提交过一次**，之后再补 `.gitignore` 就晚了——Git 会继续追踪它。这种情况的急救方法见 §6 场景 5。

---

## §3 第 2 步：把本地 `终端迷宫游戏` 关联到 GitHub 并首次 Push

> 本步由 **Owner（C）** 在自己电脑上操作。前提：§1 建好了空仓库、§2 的 `.gitignore` 已经就位。

### 3.1 逐条命令（在终端里照抄，按顺序执行）

> ⚠️ 先把终端 `cd` 到项目根目录。Windows 用 Git Bash 或 PowerShell，Linux/WSL 用普通终端。下面以 Windows Git Bash 为例（`$` 是提示符，**不用输入**）。

```bash
# 1) 进入项目根目录（改成你自己的实际路径）
cd "/d/dsh-workspaces/课表排程工作区/终端迷宫游戏"

# 2) 确认走对了目录：能看到 README.md、docs、include 等
pwd
ls -la

# 3) 初始化 Git 仓库（会在目录里生成隐藏的 .git 文件夹）
git init
# 期望输出：Initialized empty Git repository in .../.git/

# 4) 配置提交人身份（第一次用 Git 才需要，全局只配一次）
git config --global user.name  "你的名字"
git config --global user.email "你的 GitHub 注册邮箱"

# 5) 把默认分支名改成 main（老版本 git 默认叫 master，GitHub 默认叫 main）
git branch -M main

# 6) 把所有文件加入暂存区（.gitignore 会自动过滤产物）
git add .

# 7) 检查暂存区：确认没有 build/、*.o、maze 混进来
git status
# 期望看到：一排绿色的 "new file: ..."（README.md、.gitignore、docs、include 等），没有红色产物

# 8) 提交第一个版本
git commit -m "init: 项目骨架与文档首次提交"
# 期望输出：若干行 file changed ... 最后一行 "create mode ..."

# 9) 关联远程仓库（把下面 URL 换成你在 §1 建仓库后复制的 HTTPS 地址）
git remote add origin https://github.com/你的用户名/terminal-maze.git

# 10) 验证远程地址配对了没
git remote -v
# 期望看到两行：origin  ... (fetch) / origin  ... (push)，URL 和你复制的完全一致

# 11) 首次推送，并建立本地 main 与远端 main 的追踪关系
git push -u origin main
# 期望输出：Counting objects ... Writing objects ... To https://github.com/... * [new branch] main -> main
```

### 3.2 第一次 Push 时的登录认证（大一最常卡的一步）

推到 `git push -u origin main` 时，GitHub 会要求你**证明"你真的是仓库主人"**。有三种情况，对号入座：

| 情况 | 你看到的 | 怎么办 |
| --- | --- | --- |
| **A. 浏览器弹窗**（Windows/macOS 装了 Git Credential Manager） | 自动弹出一个浏览器/窗口让你登录 GitHub | 点 "Sign in with your browser"，登录你的 GitHub 账号并**授权**即可，之后会记住你 |
| **B. 要求输入用户名 + 密码** | `Username for 'https://github.com':` 然后 `Password:` | 用户名填 GitHub 用户名；**密码那里不能填账号密码**（GitHub 已停用），要填 **Personal Access Token（PAT）**，见下方 |
| **C. 直接报 403 / authentication failed** | `remote: Support for password authentication was removed...` | 同样要用 **PAT** 代替密码 |

**Personal Access Token（PAT）怎么拿（只做一次，以后复用）**：

1. GitHub 右上角头像 → **`Settings`** → 左侧最底部 **`Developer settings`**。
2. 左侧 **`Personal access tokens`** → **`Tokens (classic)`** → **`Generate new token (classic)`**。
3. 起个名字（如 `maze-laptop`），**有效期**选 90 天或更久，勾选权限 **`repo`**（以及 `workflow` 可不勾）。
4. 拉到最下面点 **`Generate token`**，**立刻复制**那串 `ghp_` 开头的字符串（**只显示这一次**，关了就找不回，只能重新生成）。
5. 回到终端，`Password:` 那一行直接**粘贴这串 token**（粘贴时不显示字符是正常的），回车即可。

> 💡 **进阶选项（可选）**：如果不想每次输 token，可以用 SSH 方式（生成一对 `id_ed25519` 密钥，把公钥贴到 GitHub Settings → SSH and GPG keys），并把远程地址换成 `git@github.com:用户名/terminal-maze.git`。SSH 更省心，但配置步骤更多；本指南默认 HTTPS + PAT，够用且简单。

### 3.3 成功标志（全部满足才算首次 Push 成功）

1. 终端 `git push -u origin main` 没有报错，出现 `* [new branch] main -> main`。
2. 刷新 GitHub 仓库网页，能看到 `README.md`、`docs/`、`include/` 等文件已经躺在里面。
3. 网页左上角当前分支显示 **`main`**。

> 到这一步，**仓库主 C 的部分就完成了**，可以截图发给 A、B："仓库已就位，去 §4 拉代码。"

---

## §4 第 3 步：队友 A 和 B 如何加入并拉取代码

> 本步由 **A 和 B** 各自在自己电脑上操作。前提：两人已经在邮件里 **Accept 邀请**（§1.4），Owner 在 Settings 里确认两人状态是绿色。

### 4.1 队友克隆（clone）步骤

```bash
# 1) 进入一个你想放项目的父目录（例如家目录下的 projects 文件夹）
cd ~
mkdir -p projects
cd projects

# 2) 克隆仓库（URL 从 GitHub 仓库主页的绿色 Code 按钮复制，HTTPS 那个）
git clone https://github.com/你的用户名/terminal-maze.git

# 3) 进入克隆出来的目录
cd terminal-maze
```

### 4.2 克隆后的检查清单（逐条打勾）

- [ ] `ls -la` 能看到 `README.md`、`docs/`、`include/`、`.gitignore` 等，和 Owner 电脑上一致。
- [ ] `git remote -v` 显示的 `origin` 是仓库的 HTTPS 地址。
- [ ] `git log --oneline` 至少能看到一条 `init: 项目骨架与文档首次提交` 的提交记录。
- [ ] `git branch` 当前在 `main` 分支（前面带 `*`）。
- [ ] `git status` 显示 `nothing to commit, working tree clean`（工作区干净，没被改过）。

### 4.3 克隆后先验证"环境能跑通"

> 拉下来只是第一步，**还要证明这套代码在你机器上能编译能跑**，否则后面的协作全是空谈。以本项目的空壳工程为例：

```bash
# 编译并运行（Windows 用 mingw32-make；Linux/WSL 用 make）
make clean && make all && ./maze

# 期望看到：
# SKELETON OK
```

- 如果打印出 `SKELETON OK`，说明环境打通，可以开始领分支写代码（§5）。
- 如果报 "command not found: make" 或编译报错，先停下来装环境/对齐环境，**别急着改代码**（参考 `docs/02-阶段一开工指南与骨架搭建手册.md` §1.1 的"环境玄学"）。

---

## §5 第 4 步：大一团队绝对不冲突的"分支协作铁律"

### 5.0 先说清：为什么直接都在 `main` 上改必打架

想象三个人都在同一张纸上画画：C 画到一半、A 也画、B 也画，最后纸上一团糟，谁也不知道哪笔是谁的。Git 的分支就是给每人发一张**自己的草稿纸**，画完了再"盖章合并"回主稿。这样：

- 每个人在自己的分支上随便改、随便提交，**互不影响**。
- 主分支 `main` 永远保持"能编译能跑"的干净状态，随时可以演示/交作业。
- 合并时 Git 能自动把"各改各的文件"拼起来，只有"两个人改了同一行"才会真的冲突——而这套铁律会让这种情况几乎不发生。

### 5.1 三条铁律（贴在群里，人人遵守）

> **铁律一**：`main` 是"净土"，**任何人永远不直接在 `main` 上写代码、不直接在 `main` 上 `git commit`**。`main` 上的代码只能通过合并分支进入。
>
> **铁律二**：每个人只用**自己的专属分支**，只碰**自己负责的文件**（见 5.2 映射表）。
>
> **铁律三**：每天开始写代码前，先 `git pull` 同步一次 `main`；写完一小块就 `git commit`，不要攒一大堆再提交。

### 5.2 分支与人、文件的一一映射（照这个来）

| 成员 | 角色 | 专属分支名 | 只碰这些文件 | 不碰 |
| --- | --- | --- | --- | --- |
| **C** | 引擎核心 | `feat-engine` | `include/maze.h`、`src/maze.c`、`include/solver.h`、`src/solver.c` | 不碰 `ui.*`、`main.c`、`Makefile`、`tests/` |
| **A** | 终端交互与渲染 | `feat-ui` | `include/ui.h`、`src/ui.c`、`src/main.c` | 不碰 `maze.c`、`solver.c`、`Makefile`、`tests/` |
| **B** | 构建与质量保障 | `feat-build` | `Makefile`、`.gitignore`、`tests/`、`README.md` | 不碰 `maze.c`、`solver.c`、`ui.c`、`main.c` |

> 🔑 **关键点：头文件是"共享契约"**。`include/*.h` 的任何改动，都会影响别人编译。所以：**谁的头文件归谁管**（C 的 `maze.h`/`solver.h`、A 的 `ui.h`），但改动签名前必须**三人群里确认**（呼应 `docs/01` §1.2 的"接口冻结"红线）。只要各改各的文件，合并几乎零冲突。

### 5.3 每个人的标准工作流（以 A 的 `feat-ui` 为例，人人照做）

```bash
# ① 切回 main，并拉取远端最新代码（铁律三：先同步）
git checkout main
git pull origin main
# 期望：Already up to date. 或者 Fast-forward 拉下新提交

# ② 从最新 main 上，拉出自己的专属分支
git checkout -b feat-ui
# 期望：Switched to a new branch 'feat-ui'

# ③ 写代码……（只改 ui.h / ui.c / main.c）

# ④ 本地先自测通过（编译 + 跑测试），确认没问题再提交
make clean && make all && ./maze

# ⑤ 提交（小步提交，一句话说清这次改了什么）
git add src/ui.c src/main.c include/ui.h
git commit -m "[ui] 完成终端清屏与迷宫绘制第一版"

# ⑥ 把自己的分支推到 GitHub（第一次 push 要 -u 建立追踪）
git push -u origin feat-ui
# 期望：* [new branch] feat-ui -> feat-ui

# ⑦ 打开 GitHub 仓库网页，发起 Pull Request（PR），让队友 review 后合并（见 5.4）
```

### 5.4 如何提 Pull Request（PR）——"申请把分支合进 main"

1. 推完分支后，打开 GitHub 仓库主页，通常会看到一条黄色的提示 **`feat-ui had recent pushes`**，点旁边的 **`Compare & pull request`** 按钮（没有提示就手动点顶部的 **`Pull requests`** → **`New pull request`**）。
2. 确认方向正确：**base（目标）选 `main`，compare（来源）选 `feat-ui`**。箭头应该是 `main ← feat-ui`。
3. 填标题和说明，例如：
   - 标题：`[ui] 完成清屏与迷宫绘制第一版`
   - 说明：`实现 ui_clear / ui_draw；自测 make clean && make all 通过，SKELETON OK。请 B review。`
4. 点绿色 **`Create pull request`**。
5. 通知队友来 review：让对方看代码、点 **`Files changed`** 检查改动，没问题就点 **`Merge pull request`** → **`Confirm merge`**。合并后可以顺手 **`Delete branch`** 删掉远端这个功能分支（本地分支过会儿也删，见 5.5）。

> **为什么要走 PR 而不是直接合并**：PR 等于"开工前先给队友过目"，B 能顺手把关 DoD（0 warning、测试通过），还能在网页上看到这次到底改了哪些行。这是团队协作的"质检关卡"，坚持走 PR，翻车率大幅下降。

### 5.5 合并后如何更新本地 `main`（每个人都要做）

> 队友把 `feat-ui` 合并进 `main` 后，你自己（和其他人）的本地 `main` 还是旧的，要拉一次：

```bash
git checkout main
git pull origin main

# 清理：本地和远端都可以删掉已经合并完的 feat-ui 分支
git branch -d feat-ui          # 删本地分支（-d 会在没合并时报错保护你）
```

> 下次再开新功能，回到 §5.3 的①，重新 `git checkout -b feat-ui` 起新分支即可。**分支是"用完就丢的一次性草稿纸"，不要死守一个分支反复用。**

### 5.6 为什么这套能"绝对不冲突"（给队友的解释）

- **各改各的文件**：C 改 `maze.c`、A 改 `ui.c`、B 改 `Makefile`，三人改的文件**没有交集**，Git 合并时能自动拼接，不会冲突。
- **唯一的交集是头文件**：只要遵守"改签名先群聊"，就不会有人偷偷改掉别人依赖的接口。
- **先 pull 再开工**：每次从最新 `main` 上拉分支，保证你的起点和别人已经合并的成果一致，不会"基于旧代码瞎改"。

---

## §6 常见 Git 翻车现场与一句话急救卡

> 遇到问题先别慌，按"现象"对号入座。**急救卡里 `#` 开头的命令，先复制执行，看输出再判断下一步。**

### 6.1 推不上去 / 说远端有新提交（non-fast-forward）

**现象**：

```text
! [rejected]  main -> main (non-fast-forward)
hint: Updates were rejected because the remote contains work that you do not have locally.
```

**一句话急救**：远端有别人的新提交，先拉再推。

```bash
git pull origin main --rebase   # 或 git pull origin main
# 解决可能出现的冲突后，再：
git push origin main
```

### 6.2 合并时出现 `CONFLICT`（冲突）

**现象**：合并/拉取时提示 `CONFLICT (content): Merge conflict in xxx.c`。

**一句话急救**：冲突就是"你和别人改了同一处"。打开报错的那个文件，找到 Git 标记的冲突块，**手动保留正确的代码**，删掉 `<<<<<<<`、`=======`、`>>>>>>>` 这三行标记，保存后：

```bash
git add 冲突的文件
git commit -m "merge: 解决 xxx.c 的冲突"
```

> 冲突块长这样，`<<<<<<<` 和 `=======` 之间是你本地的版本，`=======` 和 `>>>>>>>` 之间是别人的版本，二选一或都留，删掉标记行即可：
>
> ```text
> <<<<<<< HEAD
>    你改的代码
> =======
>    别人改的代码
> >>>>>>> feat-ui
> ```

### 6.3 忘记建分支，直接在 `main` 上改了一堆代码

**现象**：写完才发现 `git branch` 显示自己在 `main` 上。

**一句话急救**：把已经写好的改动"搬家"到一个新分支上，`main` 恢复干净。

```bash
# 不要 commit！直接开新分支（未提交的改动会跟着过去）
git checkout -b feat-ui
git add .
git commit -m "[ui] 你的改动说明"
git push -u origin feat-ui
```

> 如果**已经在 `main` 上 commit 过了**，也没关系，先把那次提交挪走：

```bash
git branch feat-ui            # 把当前 main 指向的提交也标记为 feat-ui
git reset --hard origin/main  # 本地 main 退回远端最新（⚠️ 会丢掉 main 上多出来的提交，但已存到 feat-ui）
git checkout feat-ui
git push -u origin feat-ui
```

### 6.4 没配 `remote` 就 push，或 remote 地址配错了

**现象**：

```text
fatal: No configured push destination.
fatal: 'origin' does not appear to be a git repository
```

**一句话急救**：先看再改——查当前地址、错了就重设。

```bash
git remote -v                                   # 看 origin 是什么
git remote set-url origin https://github.com/你的用户名/terminal-maze.git   # 改对地址
git push -u origin main
```

### 6.5 已经把 `*.o`、`*.exe`、`build/` 提交进仓库了

**现象**：仓库里出现了这些产物文件，`git status` 还一直追踪它们。

**一句话急救**：先让 Git "停止追踪"，再删掉，最后让 `.gitignore` 生效。

```bash
git rm -r --cached build        # 只从 Git 追踪里移除，不删本地文件
git rm --cached src/*.o maze maze.exe 2>/dev/null || true
git commit -m "chore: 从仓库移除编译产物"
# 确认 .gitignore 里已有对应规则（§2.3），以后就不会再进仓库
```

### 6.6 clone 下来编译不过 / 环境报错

**现象**：别人能跑，你 clone 下来 `make` 报错或 `command not found: make`。

**一句话急救**：这通常**不是代码问题，是环境没对齐**。先查编译器，再对齐平台命令。

```bash
gcc --version        # 确认编译器存在
make --version       # Windows 上可能要换成 mingw32-make
```

> Windows 用 `mingw32-make`，可执行文件是 `maze.exe`，运行 `./maze.exe`；Linux/WSL 用 `make` 和 `./maze`。详见 `docs/02` §4.3。

### 6.7 认证失败（403 / 密码不能用）

**现象**：

```text
remote: Support for password authentication was removed on August 13, 2021.
fatal: Authentication failed for 'https://github.com/...'
```

**一句话急救**：GitHub 早就禁止用"账号密码"推 HTTPS 了，改用 **Personal Access Token** 当密码，或走浏览器登录授权。PAT 生成步骤见 §3.2。

### 6.8 手滑提交了，想撤销

| 你想干嘛 | 一句话命令 |
| --- | --- |
| 撤销最后一次 commit，但**保留**代码改动 | `git reset --soft HEAD~1` |
| 撤销最后一次 commit，**连改动一起丢** | `git reset --hard HEAD~1`（慎用） |
| 撤销 `git add`（把文件从暂存区拿出来） | `git restore --staged 文件名` 或 `git reset 文件名` |
| 把某个文件恢复到上次提交的样子 | `git checkout -- 文件名`（慎用，会丢当前改动） |

### 6.9 `git add .` 把不该传的也加进去了

**现象**：`git status` 里出现一堆本不想提交的文件（如临时文件、`.vscode/`）。

**一句话急救**：从暂存区拿掉，改好 `.gitignore` 再加。

```bash
git reset               # 把所有文件从暂存区撤回（不删本地改动）
# 补好 .gitignore 规则后，再：
git add .
```

### 6.10 把 `main` 搞乱了，想回到远端最新（兜底大招）

**现象**：本地 `main` 被改得乱七八糟，只想回到和 GitHub 上一致的状态。

**一句话急救**：⚠️ 这条会**丢掉本地 `main` 上所有未推送的改动**，执行前确认这些改动已经存在某个分支里或确实不要了。

```bash
git fetch origin
git reset --hard origin/main
```

> 每次"兜底大招"前，先 `git status` 看清楚会丢什么；不确定就先 `git branch backup-main` 备份一个分支再动手。

---

## §7 即拷即用：发到群里的协作启动通知

> 下面是三段**可直接复制**的群消息，由 Owner（C）在完成 §3 首次 Push 后发出。发之前确认 `docs/00-GitHub协作与项目启动指南.md` 已发到群里。

### 7.1 群公告（全员）

> 【迷宫引擎 · GitHub 协作启动】@所有人
>
> 仓库已建好（私有仓库）：`https://github.com/C的GitHub用户名/terminal-maze`
>
> 协作铁律就三条，贴在群里谁都别违反：
> 1. `main` 只放能编译能跑的代码，**任何人不直接在 main 上写代码**。
> 2. 各用各的分支、各改各的文件：C=`feat-engine`，A=`feat-ui`，B=`feat-build`。
> 3. 每天开工前先 `git pull origin main`，写完一小块就 commit。
>
> 完整操作看 `docs/00-GitHub协作与项目启动指南.md`，命令照着抄即可。卡住 30 分钟就群里喊，别一个人憋。

### 7.2 发给 A、B 的加入消息

> 【迷宫引擎 · 加入仓库】@A @B
>
> 1. 先查邮箱，接受 GitHub 的 Collaborator 邀请（点 Accept invitation）。
> 2. 接受后在自己电脑上执行（URL 换成上面群公告里的）：
>    ```
>    git clone https://github.com/C的GitHub用户名/terminal-maze.git
>    cd terminal-maze
>    make clean && make all && ./maze
>    ```
> 3. 看到 `SKELETON OK` 就说明环境通了，回群报一声"我通了"。
>
> 之后按 §5 领自己的分支开工，千万别直接在 main 上改。

### 7.3 发到群里的"每日开工 & 收工"口诀

> 开工：`git checkout main && git pull origin main && git checkout -b feat-你的模块`
>
> 收工：`git add 你改的文件 && git commit -m "[模块] 一句话" && git push -u origin feat-你的模块`，然后去网页发 PR。

---

> **最后一句**：Git 不可怕，可怕的是三个人"各凭感觉乱搞"。只要守住"main 是净土 + 各人各分支 + 先 pull 后写"这三条，大一团队的协作基本不会翻车。真翻车了，回 §6 对号入座，一条命令救回来。
