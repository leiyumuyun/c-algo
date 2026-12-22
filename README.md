# c-algo —— C 语言刷题与课程作业

把「力扣刷题」和「课程作业」分开放的两个区域，一套目录约定 + 一套编译约定。

```
c-algo/
├── leetcode/
│   ├── README.md              # 题目索引 + 新增一题的步骤
│   ├── 未整理/                 # 收件箱：原始 .c 丢这里（已 gitignore，不进仓库）
│   │   └── _archived/         # 整理完的原件留档
│   ├── 0001-two-sum/
│   │   ├── solution.c         # 力扣提交版（只有核心函数，字节与原题解一致）
│   │   ├── test.c             # 本地 main + 测试用例
│   │   ├── Makefile           # all / test / clean
│   │   └── README.md          # 链接、思路、复杂度、注意事项
│   ├── 0002-add-two-numbers/
│   │   ├── solution.c
│   │   ├── solution.h         # 结构体定义（ListNode），本地 -include 注入
│   │   ├── test.c
│   │   ├── Makefile
│   │   └── README.md
│   ├── 0003-longest-substring-without-repeating-characters/
│   │   ├── solution.c
│   │   ├── test.c             # 无 solution.h：本题不涉及结构体
│   │   ├── Makefile           # 多一个 -include string.h（strlen 用）
│   │   └── README.md
│   └── 0004-median-of-two-sorted-arrays/
│       ├── solution.c         # 提交版自带 limits.h，零注入（实测）
│       ├── test.c
│       ├── Makefile
│       └── README.md
└── course/                    # 课程作业（另一个流程维护）
    └── README.md
```

## 索引

| 分区 | 项目 | 语言要点 | 目录 |
| --- | --- | --- | --- |
| 力扣 | 1. 两数之和（简单） | 暴力枚举 `O(n²)`；`returnSize` 语义、`malloc`/`free` | [`leetcode/0001-two-sum`](./leetcode/0001-two-sum/) |
| 力扣 | 2. 两数相加（中等） | 链表逐位相加 + 进位；哑结点、`struct ListNode` 注入 | [`leetcode/0002-add-two-numbers`](./leetcode/0002-add-two-numbers/) |
| 力扣 | 3. 无重复字符的最长子串（中等） | 滑动窗口 + `last_pos[256]`；`>= left` 守卫、`-include string.h` | [`leetcode/0003-longest-substring-without-repeating-characters`](./leetcode/0003-longest-substring-without-repeating-characters/) |
| 力扣 | 4. 寻找两个正序数组的中位数（困难） | 二分分割；哨兵依赖值域；提交版自带 `limits.h` 零注入 | [`leetcode/0004-median-of-two-sorted-arrays`](./leetcode/0004-median-of-two-sorted-arrays/) |
| 课程作业 | 暂无 | — | [`course/`](./course/) |

## 编译约定

- 统一 `gcc -Wall -Wextra -g`，**0 警告**才算通过
- `solution.c` 与力扣提交内容**字节一致**，缺的头文件/结构体一律用 `-include` 补：
  - 基础：`-include stdlib.h`（力扣会自动注入 `<stdlib.h>`，本地不会）
  - 链表题：再加 `-include solution.h`（`struct ListNode` 同理不在提交内容里）
  - 调了 `strlen` 的题：再加 `-include string.h`（力扣 C 环境注入；漏了的话 WSL gcc 15 直接 error，本机 4.9.2 报 warning）
  - 提交版**自带**所需 include 的题（如 0004 的 `limits.h`）：零注入即可编译，实测过就别硬加
- `-std=c99` 固定写进 Makefile：本机 gcc 4.9.2 不加也能编过（GNU 扩展），但固定住更可预期
- Windows 本机**没有 `make`**，用 Dev-C++ 自带的 `mingw32-make`；WSL / Linux 用 `make`
- 编译产物（`*.exe`、`*.o`、`a.out`、`build/`）一律不入库，见 `.gitignore`
- 用了数学函数（`sqrt`/`pow`）时把 `-lm` 写在源文件**之后**

## 目录约定

- 力扣：`leetcode/<题号 4 位>-<英文名>/`，例如 `0002-add-two-numbers`
- 课程：`course/hwN/`，保留 `main.c` 与原输入输出格式
- 收件箱：`leetcode/未整理/`，原始 `.c` 丢进去，整理完原件移到 `_archived/`

## 编码与换行

- 源码 `*.c` / `*.h`：CRLF（与原题解保持字节一致）
- `Makefile` / `*.md` / `*.sh`：LF
- `test.c` 的注释与输出**纯 ASCII**（Windows 控制台 / Dev-C++ 不认 UTF-8）；中文只写在 `README.md`
- 以上由 `.gitattributes` 固化，不要手工混用（CRLF 的 Makefile 在 Linux 下会报 `missing separator`）

## 三处入口（同一份内容）

| 入口 | 路径 | 说明 |
|---|---|---|
| GitHub | https://github.com/leiyumuyun/c-algo | public，`main` 分支，2026-12-18 建库 |
| Windows 工作副本 | `E:\deepseek cube\c-algo` | 主要编辑位置；push 通过 `core.sshCommand = wsl.exe -e ssh` 借 WSL 的钥匙 |
| WSL 副本 | `~/projects/c-algo` | 原生 SSH 推送；gcc 15.3.0 / make 4.4.1 |

**桌面入口**：`C:\Users\lei\Desktop\大学\leetcode` 是指向本仓库 `leetcode/` 的
**目录联接（junction）**，不是拷贝 —— 在那个文件夹里加题，等于直接写进仓库，
不会出现"桌面上一份、仓库里一份"的不同步。删掉联接本身不会删仓库文件。

移动/重建联接（不需要管理员）：

```powershell
cmd /c mklink /J "C:\Users\lei\Desktop\大学\leetcode" "E:\deepseek cube\c-algo\leetcode"
```

## 同步规则（重要）

三个位置各自是独立 git 仓库，指向同一个 GitHub 仓库。**同一时间只在一处改、改完 push**，
另一处 `git pull --ff-only`；不要在两边各写一半再合并，会绕在一个来回里。

## 当前状态

- 已推送：`main` 6 个提交，力扣 4 题（1. 两数之和 / 2. 两数相加 / 3. 无重复字符的最长子串 / 4. 寻找两个正序数组的中位数）
- `course/` 目前只有占位 README，由另一个流程维护，本仓库只管力扣部分
- 整理流程已固化成 skill：`leetcode-git-archive`（见 `~/.dsh/skills/`）
