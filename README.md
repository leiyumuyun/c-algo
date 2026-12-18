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

## 两处副本（同一份内容，两个位置）

- Windows 工作副本：`E:\deepseek cube\c-algo`
- WSL 副本：`~/projects/c-algo`（Ubuntu 26.10，gcc 15.3.0，make 4.4.1）

两边各自是独立 git 仓库，**不要直接互相 `git push`**；改完手动同步一次：

```bash
# Windows -> WSL
rsync -rlt --no-perms --no-owner --no-group --exclude '.git' --exclude '*.exe' \
      "/mnt/e/deepseek cube/c-algo/" ~/projects/c-algo/

# WSL -> Windows
rsync -rlt --no-perms --no-owner --no-group --exclude '.git' --exclude '*.exe' \
      ~/projects/c-algo/ "/mnt/e/deepseek cube/c-algo/"
```

`--no-perms` 不是可选项：`/mnt/e` 是 drvfs 挂载，权限一律 777，
用 `rsync -a` 会把 777 拷进 WSL 仓库，`git status` 立刻变成一片 `M`。
WSL 仓库已设 `core.fileMode false` 兜底。

## 当前状态

- 已入库：力扣 1. 两数之和（1 题）
- 未入库：课程作业（`course/` 下暂无作业，等第一次作业加入）
- 远端：**尚未配置**，两个仓库都只有本地提交