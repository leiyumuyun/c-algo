# 力扣刷题

每题一个目录，命名 `题号-英文名`，例如 `0001-two-sum`。
每个目录的结构固定：`solution.c`（力扣提交版，只有核心函数）+ `test.c`（本地 main 与用例）
+ `Makefile` + `README.md`（题目链接、思路、复杂度、注意事项）。

## 题目索引

| 题号 | 题目 | 难度 | 解法要点 | 目录 |
| --- | --- | --- | --- | --- |
| 1 | [两数之和](https://leetcode.cn/problems/two-sum/) | 简单 | 暴力枚举 O(n²)，进阶 O(n) 哈希表 TODO | [`0001-two-sum`](./0001-two-sum/) |

## 新增一题的步骤

1. 建目录 `leetcode/<4 位题号>-<英文短横线名>/`
2. `solution.c` 放力扣提交内容（不写 `main`，与平台内容保持字节一致）
3. `test.c` 写前向声明 + 用例 + `free`；涉及 `malloc` 时记得加 `-include stdlib.h` 或自行补头文件
4. `Makefile` 复制同目录的模板，改注释里的题名即可
5. `README.md` 按模板写；**不确定的链接、复杂度、提交记录一律写 TODO**
6. 在上表加一行