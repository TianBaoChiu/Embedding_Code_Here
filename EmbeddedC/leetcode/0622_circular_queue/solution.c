#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>

#include "solution.h"

/* TODO: 在此定義 struct MyCircularQueue 的欄位。 */

MyCircularQueue *myCircularQueueCreate(int k)
{
    /* TODO: 配置並初始化容量為 k 的佇列。 */
    (void)k;

    return NULL;
}

bool myCircularQueueEnQueue(MyCircularQueue *obj, int value)
{
    /* TODO */
    (void)obj;
    (void)value;

    return false;
}

bool myCircularQueueDeQueue(MyCircularQueue *obj)
{
    /* TODO */
    (void)obj;

    return false;
}

int myCircularQueueFront(MyCircularQueue *obj)
{
    /* TODO */
    (void)obj;

    return 0;
}

int myCircularQueueRear(MyCircularQueue *obj)
{
    /* TODO */
    (void)obj;

    return 0;
}

bool myCircularQueueIsEmpty(MyCircularQueue *obj)
{
    /* TODO */
    (void)obj;

    return false;
}

bool myCircularQueueIsFull(MyCircularQueue *obj)
{
    /* TODO */
    (void)obj;

    return false;
}

void myCircularQueueFree(MyCircularQueue *obj)
{
    /* TODO: 釋放 Create 配置的所有記憶體。 */
    (void)obj;
}
