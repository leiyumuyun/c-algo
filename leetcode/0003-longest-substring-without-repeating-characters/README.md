# 3. 无重复字符的最长子串

- 题目：[力扣 3. 无重复字符的最长子串](https://leetcode.cn/problems/longest-substring-without-repeating-characters/)（中等）
- 原文件：`leetcode/未整理/0003.c` → 原样复制为 `solution.c`，**字节未改**（SHA256 一致）

## 思路

滑动窗口 + 「字符上次出现位置」表，`right` 单向前进，`left` 只在必要时跳：

1. `last_pos[256]` 记录每个字节值最后一次出现的下标，初始全 `-1` 表示没出现过。
2. 对每个 `right`，取 `c = (unsigned char)s[right]`。若 `last_pos[c] >= left`——即这个字符的上一次出现**还在窗口 `[left, right]` 内**——窗口才会与它冲突，把 `left` 跳到 `last_pos[c] + 1`。
3. 上一次出现已在窗口外（`last_pos[c] < left`）时 `left` 原地不动，这是本题的关键守卫（见注意事项 3）。
4. 每步更新 `last_pos[c] = right`，再用窗口长 `right - left + 1` 刷 `max`。

## 复杂度

- 时间：O(n)，n = `strlen(s)`。`right` 从 0 单调走到 n-1，每步常数次数组读写；外层没有嵌套循环（初始化循环固定 256 步，与 n 无关）。
- 空间：O(1)。栈上一个定长 `int last_pos[256]`（约 1 KB），不随输入长度增长，也不新建任何结果结构。严格说是 O(min(n, 256))。

## 注意事项

1. **`strlen` 需要 `<string.h>`，提交文件里却没有**：力扣 C 环境自动注入，本地靠 Makefile 的 `-include string.h`。双端实测：WSL gcc 15.3 不注入直接 `error: implicit declaration of function 'strlen'` 编译失败；本机 gcc 4.9.2 不注入报 2 条 warning（含 `incompatible implicit declaration of built-in function 'strlen'`），能链接但违反仓库 0 警告规则。隐式声明还会把返回类型当成 `int`，不只是刷警告的事。
2. **`(unsigned char)` 转换**：`char` 默认带符号，>127 的字节会变负数，`last_pos[c]` 就越界了。本题输入保证是 ASCII（字母、数字、符号、空格）触发不到，但这个写法是对的防御习惯。
3. **`last_pos[c] >= left` 守卫是这题的灵魂**：去掉判断直接 `left = last_pos[c] + 1`，`"abba"` 会算出 3（末尾 `a` 的旧位置 0 早已出窗，`left` 却被拉回 1），正确答案是 2。用例 `abba` 和 `tmmzuxt` 就是冲着这个分支补的。
4. **`-std=c99` 为一致性保留，非编译必需**：本提交的声明都在块首，实测 gcc 4.9.2 不带该参数也 0 警告编过（与 0002 不同，那份代码有语句后声明）。
5. 空串直接走 `len = 0`，不进循环，返回 `max = 0`，与边界用例 `empty` 一致。

## 编译与运行

```bash
mingw32-make test    # Windows：Dev-C++ 自带的 mingw32-make（没有 make）
make test            # WSL / Linux
make clean
```

预期输出（Windows gcc 4.9.2 与 WSL gcc 15.3 双端实测，输出一致）：

```
ex1      "abcabcbb" -> 3  expect=3  PASS
ex2      "bbbbb" -> 1  expect=1  PASS
ex3      "pwwkew" -> 3  expect=3  PASS
empty    "" -> 0  expect=0  PASS
abba     "abba" -> 2  expect=2  PASS
tmmzuxt  "tmmzuxt" -> 5  expect=5  PASS

result: ALL PASS (failed cases: 0)
```

前三个用例是题目页的示例（已联网核对）；后三个是补的边界：空串、重复位在窗外的陷阱串 `abba`、答案落在串尾的 `tmmzuxt`。
