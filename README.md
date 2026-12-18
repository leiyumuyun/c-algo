# c-algo —— C 语言刷题与课程作业

把「力扣刷题」和「课程作业」分开放的两个区域，一套目录约定 + 一套编译约定。

```
c-algo/
├── leetcode/                  # 力扣刷题：核心函数与本地测试入口分离
│   ├── README.md              # 题目索引
│   └── 0001-two-sum/
│       ├── solution.c         # 力扣提交版（只有核心函数）
│       ├── test.c             # 本地 main + 测试用例
│       ├── Makefile           # gcc -Wall -Wextra -g；all / test / clean
│       └── README.md          # 链接、思路、复杂度、注意事项
└── course/                    # 课程作业：保留老师要求的完整 main
    └── README.md
```

## 索引

| 分区 | 项目 | 语言要点 | 目录 |
| --- | --- | --- | --- |
| 力扣 | 1. 两数之和（简单） | 暴力枚举 `O(n²)`；`returnSize` 语义、`malloc`/`free` | [`leetcode/0001-two-sum`](./leetcode/0001-two-sum/) |
| 课程作业 | 暂无 | — | [`course/`](./course/) |

## 编译约定

- 统一 `gcc -Wall -Wextra -g`，**0 警告**才算通过
- Windows 本机**没有 `make`**，用 Dev-C++ 自带的 `mingw32-make`；WSL / Linux 用 `make`
- 编译产物（`*.exe`、`*.o`、`a.out`、`build/`）一律不入库，见 `.gitignore`
- 用了数学函数（`sqrt`/`pow`）时把 `-lm` 写在源文件**之后**

## 目录约定

- 力扣：`leetcode/<题号 4 位>-<英文名>/`，例如 `0001-two-sum`
- 课程：`course/hwN/`，保留 `main.c` 与原输入输出格式

## 编码与换行

- 源码 `*.c` / `*.h`：CRLF（与原题解保持字节一致）
- `Makefile` / `*.md` / `*.sh`：LF
- 以上由 `.gitattributes` 固化，不要手工混用（CRLF 的 Makefile 在 Linux 下会报 `missing separator`）

## 三处入口（同一份内容）

| 入口 | 路径 | 说明 |
|---|---|---|
| GitHub | https://github.com/leiyumuyun/c-algo | public，`main` 分支，2026-12-18 建库 |
| Windows 工作副本 | `E:\deepseek cube\c-algo` | 主要编辑位置；push 通过 `core.sshCommand = wsl.exe -e ssh` 借 WSL 的钥匙 |
| WSL 副本 | `~/projects/c-algo` | 原生 SSH 推送；gcc 15.3.0 / make 4.4.1 |

**桌面入口**：`C:\Users\lei\Desktop\大学\大一上\leetcode` 是指向本仓库 `leetcode/` 的
**目录联接（junction）**，不是拷贝 —— 在那个文件夹里加题，等于直接写进仓库，
不会出现"桌面上一份、仓库里一份"的不同步。删掉联接本身不会删仓库文件。

移动/重建联接（不需要管理员）：
```powershell
cmd /c mklink /J "C:\Users\lei\Desktop\大学\大一上\leetcode" "E:\deepseek cube\c-algo\leetcode"
```

## 同步规则（重要）

三个位置各自是独立 git 仓库，指向同一个 GitHub 仓库。**同一时间只在一处改、改完 push**，
另一处 `git pull --ff-only`；不要在两边各写一半再合并，会绕在一个来回里。

## 当前状态

- 已推送：`main` 3 个提交，力扣 1 题（1. 两数之和）
- `course/` 目前只有占位 README，课程作业还没导入
- 桌面 `大学\大一上\leetcode` 已联接到本仓库 `leetcode/`