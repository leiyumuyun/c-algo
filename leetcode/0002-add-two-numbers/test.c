/*
 * Local test harness for LeetCode 2. Add Two Numbers.
 *
 * Convention: the core function lives only in solution.c (byte-identical to
 * what you paste into LeetCode). This file only forward-declares it, builds
 * test cases, calls it and prints the result.
 *
 * Lists here are built from plain int arrays in "reversed digits" order, which
 * is exactly how LeetCode stores the numbers.
 *
 * This file is pure ASCII on purpose: no GBK/UTF-8 headache in a Windows
 * console. Chinese notes live in README.md.
 */

#include <stdio.h>
#include <stdlib.h>
#include "solution.h"

/* Core function, implemented in solution.c. Signature is LeetCode's; do not change. */
struct ListNode* addTwoNumbers(struct ListNode* l1, struct ListNode* l2);

static struct ListNode *build(const int *v, int n)
{
    struct ListNode *head = NULL, **tail = &head;
    int i;

    for (i = 0; i < n; i++) {
        struct ListNode *node = malloc(sizeof *node);
        node->val = v[i];
        node->next = NULL;
        *tail = node;
        tail = &node->next;
    }
    return head;
}

static void free_list(struct ListNode *h)
{
    while (h != NULL) {
        struct ListNode *next = h->next;
        free(h);
        h = next;
    }
}

static void print_list(const struct ListNode *h)
{
    int first = 1;

    putchar('[');
    for (; h != NULL; h = h->next) {
        printf("%s%d", first ? "" : ",", h->val);
        first = 0;
    }
    putchar(']');
}

static void print_ints(const int *v, int n)
{
    int i;

    putchar('[');
    for (i = 0; i < n; i++)
        printf("%s%d", (i == 0) ? "" : ",", v[i]);
    putchar(']');
}

static int list_equal(const struct ListNode *h, const int *exp, int n)
{
    int i = 0;

    for (; h != NULL && i < n; h = h->next, i++)
        if (h->val != exp[i])
            return 0;
    return (h == NULL && i == n);
}

static int expect(const char *name, const int *a, int na, const int *b, int nb,
                  const int *exp, int nexp)
{
    struct ListNode *la = build(a, na);
    struct ListNode *lb = build(b, nb);
    struct ListNode *res = addTwoNumbers(la, lb);
    int ok = list_equal(res, exp, nexp);

    printf("%-6s ", name);
    print_list(la);
    printf(" + ");
    print_list(lb);
    printf(" -> ");
    print_list(res);
    printf("  expect=");
    print_ints(exp, nexp);
    printf("  %s\n", ok ? "PASS" : "FAIL");

    free_list(la);
    free_list(lb);
    free_list(res);   /* the caller owns the returned list, here as on LeetCode */
    return ok;
}

int main(void)
{
    int fail = 0;

    /* Example 1: l1 = [2,4,3], l2 = [5,6,4] -> [7,0,8]  (342 + 465 = 807) */
    const int a1[] = {2, 4, 3};
    const int b1[] = {5, 6, 4};
    const int e1[] = {7, 0, 8};

    /* Example 2: l1 = [0], l2 = [0] -> [0] */
    const int a2[] = {0};
    const int b2[] = {0};
    const int e2[] = {0};

    /* Example 3: l1 = [9,9,9,9,9,9,9], l2 = [9,9,9,9] -> [8,9,9,9,0,0,0,1]
     * The longest case: l1 is longer AND the final carry has to be appended. */
    const int a3[] = {9, 9, 9, 9, 9, 9, 9};
    const int b3[] = {9, 9, 9, 9};
    const int e3[] = {8, 9, 9, 9, 0, 0, 0, 1};

    /* Extra: l1 = [1], l2 = [9,9] -> [0,0,1]  (1 + 99 = 100)
     * l2 is longer than l1, and the carry ripples through both remaining digits. */
    const int a4[] = {1};
    const int b4[] = {9, 9};
    const int e4[] = {0, 0, 1};

    fail += !expect("ex1", a1, 3, b1, 3, e1, 3);
    fail += !expect("ex2", a2, 1, b2, 1, e2, 1);
    fail += !expect("ex3", a3, 7, b3, 4, e3, 8);
    fail += !expect("extra", a4, 1, b4, 2, e4, 3);

    printf("\nresult: %s (failed cases: %d)\n",
           (fail == 0) ? "ALL PASS" : "FAIL", fail);
    return (fail == 0) ? 0 : 1;
}
