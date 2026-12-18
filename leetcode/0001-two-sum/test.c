/*
 * Local test harness for LeetCode 1. Two Sum.
 *
 * Convention: the core function lives only in solution.c (byte-identical to
 * what you paste into LeetCode). This file only forward-declares it, builds
 * test cases, calls it and prints the result.
 *
 * This file is pure ASCII on purpose: no GBK/UTF-8 headache in a Windows
 * console. Chinese notes live in README.md.
 */

#include <stdio.h>
#include <stdlib.h>

/* Core function, implemented in solution.c. Signature is LeetCode's; do not change. */
int* twoSum(int* nums, int numsSize, int target, int* returnSize);

static void print_pair(int* a)
{
    printf("[%d,%d]", a[0], a[1]);
}

/* Expected: a solution exists, so returnSize == 2 and indices are expI/expJ. */
static int expect_solution(const char* name, int* nums, int n, int target,
                           int expI, int expJ)
{
    int returnSize = -1;
    int* res = twoSum(nums, n, target, &returnSize);
    int ok = (returnSize == 2) && (res != NULL) &&
             (res[0] == expI) && (res[1] == expJ);

    printf("%-6s target=%-3d -> returnSize=%d res=", name, target, returnSize);
    if (res != NULL)
        print_pair(res);
    else
        printf("NULL");
    printf("  expect=[%d,%d]  %s\n", expI, expJ, ok ? "PASS" : "FAIL");

    free(res);   /* the caller owns the returned array, here as on LeetCode */
    return ok;
}

/* Extra case: no pair sums to target. The problem guarantees a solution, this
 * only exercises the returnSize == 0 / NULL branch of the code. */
static int expect_no_solution(const char* name, int* nums, int n, int target)
{
    int returnSize = -1;
    int* res = twoSum(nums, n, target, &returnSize);
    int ok = (returnSize == 0) && (res == NULL);

    printf("%-6s target=%-3d -> returnSize=%d res=%s  expect=NULL  %s\n",
           name, target, returnSize, (res != NULL) ? "not-null" : "NULL",
           ok ? "PASS" : "FAIL");

    free(res);
    return ok;
}

int main(void)
{
    int fail = 0;

    /* Example 1: nums = [2,7,11,15], target = 9 -> [0,1] */
    int a1[] = {2, 7, 11, 15};
    /* Example 2: nums = [3,2,4], target = 6 -> [1,2] */
    int a2[] = {3, 2, 4};
    /* Example 3: nums = [3,3], target = 6 -> [0,1] */
    int a3[] = {3, 3};
    /* No pair sums to 100. */
    int a4[] = {1, 2, 3};

    fail += !expect_solution("ex1", a1, 4, 9, 0, 1);
    fail += !expect_solution("ex2", a2, 3, 6, 1, 2);
    fail += !expect_solution("ex3", a3, 2, 6, 0, 1);
    fail += !expect_no_solution("extra", a4, 3, 100);

    printf("\nresult: %s (failed cases: %d)\n",
           (fail == 0) ? "ALL PASS" : "FAIL", fail);
    return (fail == 0) ? 0 : 1;
}