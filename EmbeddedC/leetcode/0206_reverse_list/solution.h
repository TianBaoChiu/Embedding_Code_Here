#ifndef SOLUTION_H
#define SOLUTION_H

struct ListNode
{
    int val;
    struct ListNode *next;
};

struct ListNode *reverseList(struct ListNode *head);
struct ListNode *reverseListRecursive(struct ListNode *head);

#endif /* SOLUTION_H */
