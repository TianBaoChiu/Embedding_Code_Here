#include <stddef.h>
#include <stdio.h>

#include "solution.h"
#include "test_assert.h"

typedef struct ListNode *(*ReverseFn)(struct ListNode *head);

/* 把 nodes[0..count-1] 依序串起來，填入 values，回傳 head。 */
static struct ListNode *build_list(struct ListNode *nodes,
                                   const int *values,
                                   size_t count)
{
    if (count == 0U)
    {
        return NULL;
    }

    for (size_t i = 0U; i < count; i++)
    {
        nodes[i].val = values[i];
        nodes[i].next = (i + 1U < count) ? &nodes[i + 1U] : NULL;
    }

    return &nodes[0];
}

/* 逐一比對串列內容；遇到 NULL 就停止，避免空殼回傳值讓測試崩潰。 */
static void assert_list_equals(const struct ListNode *head,
                               const int *expected,
                               size_t count)
{
    const struct ListNode *node = head;

    for (size_t i = 0U; i < count; i++)
    {
        ASSERT_TRUE(node != NULL);
        if (node == NULL)
        {
            return;
        }

        ASSERT_EQ(expected[i], node->val);
        node = node->next;
    }

    ASSERT_TRUE(node == NULL);
}

static void test_empty_list(ReverseFn reverse)
{
    ASSERT_TRUE(reverse(NULL) == NULL);
}

static void test_single_node(ReverseFn reverse)
{
    struct ListNode nodes[1];
    const int values[] = { 7 };
    struct ListNode *head = build_list(nodes, values, 1U);

    struct ListNode *result = reverse(head);

    ASSERT_TRUE(result == &nodes[0]);
    assert_list_equals(result, values, 1U);
}

static void test_five_nodes(ReverseFn reverse)
{
    struct ListNode nodes[5];
    const int values[] = { 1, 2, 3, 4, 5 };
    const int expected[] = { 5, 4, 3, 2, 1 };
    struct ListNode *head = build_list(nodes, values, 5U);

    struct ListNode *result = reverse(head);

    ASSERT_TRUE(result == &nodes[4]);
    assert_list_equals(result, expected, 5U);
}

static void run_all(const char *name, ReverseFn reverse)
{
    printf("== %s ==\n", name);
    test_empty_list(reverse);
    test_single_node(reverse);
    test_five_nodes(reverse);
}

int main(void)
{
    run_all("reverseList", reverseList);
    run_all("reverseListRecursive", reverseListRecursive);

    return TEST_REPORT();
}
