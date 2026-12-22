# 力扣刷题

每题一个目录，命名 `题号-英文名`，例如 `0001-two-sum`。
每个目录的结构固定：`solution.c`（力扣提交版，只有核心函数）+ `test.c`（本地 main 与用例）
+ `Makefile` + `README.md`（题目链接、思路、复杂度、注意事项）。
题目里带结构体/链表/树节点时，额外加 `solution.h` 放类型定义（**不写进 `solution.c`**，
用 `-include solution.h` 注入，保证提交版字节不变）。

未整理的原始 `.c` 丢进 `未整理/`（已 gitignore），整理完移到 `未整理/_archived/` 留档。

## 题目索引

| 题号 | 题目 | 难度 | 解法要点 | 目录 |
| --- | --- | --- | --- | --- |
| 1 | [两数之和](https://leetcode.cn/problems/two-sum/) | 简单 | 暴力枚举 O(n²)，进阶 O(n) 哈希表 TODO | [`0001-two-sum`](./0001-two-sum/) |
| 2 | [两数相加](https://leetcode.cn/problems/add-two-numbers/) | 中等 | 哑结点 + 逐位相加 + 进位；链表长度不等与末尾进位 | [`0002-add-two-numbers`](./0002-add-two-numbers/) |
| 3 | [无重复字符的最长子串](https://leetcode.cn/problems/longest-substring-without-repeating-characters/) | 中等 | 滑动窗口 + `last_pos[256]`；重复位在窗内才动 `left`（`abba` 陷阱） | [`0003-longest-substring-without-repeating-characters`](./0003-longest-substring-without-repeating-characters/) |
| 4 | [寻找两个正序数组的中位数](https://leetcode.cn/problems/median-of-two-sorted-arrays/) | 困难 | 二分分割短数组 `O(log min(m,n))`；`INT_MIN/MAX` 哨兵靠值域成立 | [`0004-median-of-two-sorted-arrays`](./0004-median-of-two-sorted-arrays/) |

## 新增一题的步骤

1. 把原始 `.c` 放进 `leetcode/未整理/`，文件名用四位题号（`0003.c`）
2. 建目录 `leetcode/<4 位题号>-<英文短横线名>/`，`solution.c` 原样复制（不写 `main`，字节不改）
3. 有结构体就写 `solution.h`；`test.c` 写前向声明 + 用例 + `free`
4. `Makefile` 复制同目录模板，改注释里的题名；`CFLAGS` 保持
   `-std=c99 -Wall -Wextra -g -include stdlib.h [ -include solution.h ]`
5. `README.md` 按模板写；**不确定的链接、复杂度、提交记录一律写 TODO**
6. 在上表加一行，根 `README.md` 的索引也加一行
7. `mingw32-make test` 与 `make test` 两头都跑通、0 警告，再 commit
8. 原件移到 `未整理/_archived/`
