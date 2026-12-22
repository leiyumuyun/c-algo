/*
 * Local test harness for LeetCode 4. Median of Two Sorted Arrays.
 *
 * Convention: the core function lives only in solution.c (byte-identical to
 * what you paste into LeetCode). This file only forward-declares it, feeds it
 * int arrays and compares the returned median with a small tolerance.
 *
 * ex1/ex2 are the examples on the problem page. The rest are boundaries:
 * empty side (NULL is legal here because every nums[] read is guarded by the
 * i==0 / i==m / j==0 / j==n sentinels), duplicates, fully disjoint arrays,
 * the +-1e6 value extremes and an interleaved 9-element case.
 *
 * This file is pure ASCII on purpose: no GBK/UTF-8 headache in a Windows
 * console. Chinese notes live in README.md.
 */

#include <stdio.h>
#include <stdlib.h>

/* Core function, implemented in solution.c. Signature is LeetCode's; do not change. */
double findMedianSortedArrays(int* nums1, int nums1Size, int* nums2, int nums2Size);

static void print_arr(const int *v, int n)
{
    int i;

    putchar('[');
    for (i = 0; i < n; i++)
        printf("%s%d", (i == 0) ? "" : ",", v[i]);
    putchar(']');
}

static int nearly_equal(double x, double y)
{
    double d = x - y;

    if (d < 0)
        d = -d;
    return d < 1e-9;
}

static int expect(const char *name, int *a, int na, int *b, int nb, double exp)
{
    double got = findMedianSortedArrays(a, na, b, nb);
    int ok = nearly_equal(got, exp);

    printf("%-6s ", name);
    print_arr(a, na);
    printf(" + ");
    print_arr(b, nb);
    printf(" -> %.5f  expect=%.5f  %s\n", got, exp, ok ? "PASS" : "FAIL");
    return ok;
}

int main(void)
{
    int fail = 0;

    /* ex1 (official): [1,3] + [2] -> 2.0. m > n here, so the leading swap runs. */
    int a1[] = {1, 3};
    int b1[] = {2};

    /* ex2 (official): [1,2] + [3,4] -> 2.5 (even total, average across the cut) */
    int a2[] = {1, 2};
    int b2[] = {3, 4};

    /* e1: empty nums1 -> 1.0  (i stays 0, both sentinels on the nums1 side) */
    int b3[] = {1};

    /* e2: empty nums2 after the swap -> 2.0 */
    int a4[] = {2};

    /* e3: empty nums1, even total -> 2.5 */
    int b5[] = {2, 3};

    /* dup: duplicates across both sides -> 1.0 */
    int a6[] = {1, 1};
    int b6[] = {1};

    /* dis: fully disjoint [1,2] + [3] -> 2.0 (drives the right = i - 1 branch) */
    int a7[] = {1, 2};
    int b7[] = {3};

    /* ext: value extremes -1e6 and 1e6 meet at the cut -> 0.0 */
    int a8[] = {-1000000, -1};
    int b8[] = {1, 1000000};

    /* mix: interleaved, odd total 9, median 5.0 sits at the partition edge */
    int a9[] = {1, 4, 7, 9};
    int b9[] = {2, 3, 5, 6, 8};

    fail += !expect("ex1", a1, 2, b1, 1, 2.0);
    fail += !expect("ex2", a2, 2, b2, 2, 2.5);
    fail += !expect("e1", NULL, 0, b3, 1, 1.0);
    fail += !expect("e2", a4, 1, NULL, 0, 2.0);
    fail += !expect("e3", NULL, 0, b5, 2, 2.5);
    fail += !expect("dup", a6, 2, b6, 1, 1.0);
    fail += !expect("dis", a7, 2, b7, 1, 2.0);
    fail += !expect("ext", a8, 2, b8, 2, 0.0);
    fail += !expect("mix", a9, 4, b9, 5, 5.0);

    printf("\nresult: %s (failed cases: %d)\n",
           (fail == 0) ? "ALL PASS" : "FAIL", fail);
    return (fail == 0) ? 0 : 1;
}
