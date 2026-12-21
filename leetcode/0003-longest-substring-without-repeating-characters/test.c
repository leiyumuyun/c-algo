/*
 * Local test harness for LeetCode 3. Longest Substring Without Repeating
 * Characters.
 *
 * Convention: the core function lives only in solution.c (byte-identical to
 * what you paste into LeetCode). This file only forward-declares it, feeds it
 * test strings and compares the returned length.
 *
 * The first three cases are the examples on the problem page. The last three
 * are boundaries: empty string, a repeat that sits BEFORE the current window
 * (the `last_pos[c] >= left` guard), and an answer at the very tail.
 *
 * This file is pure ASCII on purpose: no GBK/UTF-8 headache in a Windows
 * console. Chinese notes live in README.md.
 */

#include <stdio.h>
#include <stdlib.h>

/* Core function, implemented in solution.c. Signature is LeetCode's; do not change. */
int lengthOfLongestSubstring(char* s);

static int expect(const char *name, const char *s, int exp)
{
    int got = lengthOfLongestSubstring((char *)s);
    int ok = (got == exp);

    printf("%-8s \"%s\" -> %d  expect=%d  %s\n",
           name, s, got, exp, ok ? "PASS" : "FAIL");
    return ok;
}

int main(void)
{
    int fail = 0;

    /* Example 1: s = "abcabcbb" -> 3   ("abc", also "bca"/"cab") */
    /* Example 2: s = "bbbbb"    -> 1   ("b")                     */
    /* Example 3: s = "pwwkew"   -> 3   ("wke"; "pwke" is a subsequence, not a substring) */
    fail += !expect("ex1", "abcabcbb", 3);
    fail += !expect("ex2", "bbbbb", 1);
    fail += !expect("ex3", "pwwkew", 3);

    /* Extra boundary cases:
     * empty   -> 0  (len == 0, the right loop never runs, max stays 0)
     * abba    -> 2  (when the trailing 'a' is seen, left == 2 but last_pos['a']
     *                == 0 lies behind the window; without the `>= left` guard
     *                left would jump back to 1 and the answer wrongly becomes 3)
     * tmmzuxt -> 5  ("mzuxt" sits at the very tail; the second 't' has the old
     *                last_pos == 0, exercising the same guard the other way)
     */
    fail += !expect("empty", "", 0);
    fail += !expect("abba", "abba", 2);
    fail += !expect("tmmzuxt", "tmmzuxt", 5);

    printf("\nresult: %s (failed cases: %d)\n",
           (fail == 0) ? "ALL PASS" : "FAIL", fail);
    return (fail == 0) ? 0 : 1;
}
