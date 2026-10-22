#include <stddef.h>

#include "solution.h"
#include "test_assert.h"

static void test_leetcode_example(void)
{
    MyCircularQueue *queue = myCircularQueueCreate(3);

    /* Create 失敗時無法繼續，避免把 NULL 傳給其他函式。 */
    ASSERT_TRUE(queue != NULL);
    if (queue == NULL)
    {
        return;
    }

    ASSERT_TRUE(myCircularQueueEnQueue(queue, 1));
    ASSERT_TRUE(myCircularQueueEnQueue(queue, 2));
    ASSERT_TRUE(myCircularQueueEnQueue(queue, 3));
    ASSERT_TRUE(!myCircularQueueEnQueue(queue, 4));

    ASSERT_EQ(3, myCircularQueueRear(queue));
    ASSERT_TRUE(myCircularQueueIsFull(queue));

    ASSERT_TRUE(myCircularQueueDeQueue(queue));
    ASSERT_TRUE(myCircularQueueEnQueue(queue, 4));
    ASSERT_EQ(4, myCircularQueueRear(queue));

    myCircularQueueFree(queue);
}

int main(void)
{
    test_leetcode_example();

    return TEST_REPORT();
}
