#ifndef SOLUTION_H
#define SOLUTION_H

#include <stdbool.h>

/* 不完整型別：欄位在 solution.c 內定義，test.c 只透過指標操作。 */
typedef struct MyCircularQueue MyCircularQueue;

MyCircularQueue *myCircularQueueCreate(int k);
bool myCircularQueueEnQueue(MyCircularQueue *obj, int value);
bool myCircularQueueDeQueue(MyCircularQueue *obj);
int myCircularQueueFront(MyCircularQueue *obj);
int myCircularQueueRear(MyCircularQueue *obj);
bool myCircularQueueIsEmpty(MyCircularQueue *obj);
bool myCircularQueueIsFull(MyCircularQueue *obj);
void myCircularQueueFree(MyCircularQueue *obj);

#endif /* SOLUTION_H */
