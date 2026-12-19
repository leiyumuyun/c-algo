/*
 * Shared type for LeetCode 2. Add Two Numbers.
 *
 * On LeetCode the editor predeclares this struct and it is NOT part of what
 * you submit. Locally the Makefile injects this header with
 * `-include solution.h`, so solution.c stays byte-identical to the submission.
 *
 * ASCII only on purpose: no GBK/UTF-8 headache in a Windows console.
 */
#ifndef SOLUTION_H
#define SOLUTION_H

struct ListNode {
    int val;
    struct ListNode *next;
};

#endif /* SOLUTION_H */
