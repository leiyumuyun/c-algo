# 1. 两数之和（Two Sum）

- 力扣题号：**1**　难度：**简单**　标签：数组、哈希表
- 题目页（2026-12-18 联网核对，HTTP 200）：<https://leetcode.cn/problems/two-sum/>

## 题目

给定一个整数数组 `nums` 和一个整数目标值 `target`，在数组中找出**和为目标值**的那**两个**整数，返回它们的数组下标（顺序不限）。
题目保证每种输入只对应一个答案，且同一个元素不能使用两次。

| 示例 | 输入 | 输出 |
| --- | --- | --- |
| 1 | `nums = [2,7,11,15]`, `target = 9` | `[0,1]` |
| 2 | `nums = [3,2,4]`, `target = 6` | `[1,2]` |
| 3 | `nums = [3,3]`, `target = 6` | `[0,1]` |

约束：`2 <= nums.length <= 10^4`，`-10^9 <= nums[i] <= 10^9`，`-10^9 <= target <= 10^9`。

## 思路（本仓库里的解法：暴力枚举）

外层 `i` 从 `0` 走到 `numsSize-1`，内层 `j` 从 `i+1` 走到 `numsSize-1`，
第一个满足 `nums[i] + nums[j] == target` 的 `(i, j)` 就是答案：
先把 `*returnSize` 置为 `2`，再用 `malloc` 申请 2 个 `int` 存下标返回。
两层循环都走完仍未命中时，`*returnSize = 0` 并返回 `NULL`。

## 复杂度（直接从代码读出，非估计值）

- 时间：`O(n^2)` —— 双层循环，最坏情况要把所有数对检查一遍
- 额外空间：`O(1)` —— 除返回的 2 个 `int` 外不额外申请

题目「进阶」要求 `O(n)` 的解法（哈希表）：**TODO，本次未实现**，且不能改动本文件的算法逻辑。

## 力扣 C 接口注意事项

- `returnSize` 必须赋值：有解写 `2`，无解写 `0`（题目保证有解，但无解分支仍要写对）
- 返回的数组由**调用方**释放：力扣自动释放，本地在 `test.c` 里 `free`
- 无解返回 `NULL`，不要返回未初始化的指针
- `solution.c` 与力扣提交内容**字节一致**（SHA256 `454EA2ED…1AEBDE`，413 字节，16 行 CRLF），
  里面**没有** `#include <stdlib.h>`（力扣环境自带）；本地编译靠 `Makefile` 的
  `-include stdlib.h` 补上，因此**手动敲 gcc 时别漏这个参数**

## 本地编译运行

Windows（本机没装 `make`，用 Dev-C++ 自带的 `mingw32-make`）：

```powershell
mingw32-make test     # 编译并运行
mingw32-make clean    # 清理 test.exe
```

WSL / Linux：

```bash
make test
make clean
```

不想用 Makefile 时，等价命令：

```bash
gcc -Wall -Wextra -g -include stdlib.h solution.c test.c -o test.exe
./test.exe
```

预期输出（2026-12-18 在本机与 WSL 双端实跑，均为此结果）：

```
ex1    target=9   -> returnSize=2 res=[0,1]  expect=[0,1]  PASS
ex2    target=6   -> returnSize=2 res=[1,2]  expect=[1,2]  PASS
ex3    target=6   -> returnSize=2 res=[0,1]  expect=[0,1]  PASS
extra  target=100 -> returnSize=0 res=NULL  expect=NULL  PASS

result: ALL PASS (failed cases: 0)
```

> 说明：这是**本地**运行结果，不代表力扣平台的提交通过记录。

## 文件说明

| 文件 | 作用 |
| --- | --- |
| `solution.c` | 力扣提交版，只有核心函数，直接整份粘到力扣即可 |
| `test.c` | 本地入口：前向声明 + 4 个用例 + `free`，只含 ASCII 字符 |
| `Makefile` | `gcc -Wall -Wextra -g`，目标 `all` / `test` / `clean` |

## TODO

- [ ] 进阶：哈希表 `O(n)` 解法（若要做，另开文件，保留本文件暴力解）
- [ ] 力扣提交记录与耗时击败比例：待补
- [ ] 个人心得：TODO 由作者补充