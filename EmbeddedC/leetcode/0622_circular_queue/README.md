# LC 622｜Design Circular Queue

依照 LeetCode C 版的 API 設計一個固定容量 `k` 的環形佇列。結構的欄位由你自己設計，練習索引回繞、滿與空的判斷，以及配置與釋放記憶體。

LeetCode 原題：<https://leetcode.com/problems/design-circular-queue/>

## 要完成的 API

`solution.h` 只宣告不完整型別 `MyCircularQueue`，**欄位請在 `solution.c` 內自行定義**：

```c
struct MyCircularQueue
{
    /* 自行設計 */
};
```

在 `solution.c` 完成：

```c
MyCircularQueue *myCircularQueueCreate(int k);
bool myCircularQueueEnQueue(MyCircularQueue *obj, int value);
bool myCircularQueueDeQueue(MyCircularQueue *obj);
int myCircularQueueFront(MyCircularQueue *obj);
int myCircularQueueRear(MyCircularQueue *obj);
bool myCircularQueueIsEmpty(MyCircularQueue *obj);
bool myCircularQueueIsFull(MyCircularQueue *obj);
void myCircularQueueFree(MyCircularQueue *obj);
```

| 函式 | 行為 |
|---|---|
| `Create(k)` | 建立容量為 `k` 的佇列 |
| `EnQueue(value)` | 放入佇列尾端；已滿時回傳 `false` |
| `DeQueue()` | 從佇列前端移除一個元素；為空時回傳 `false` |
| `Front()` | 回傳前端元素；為空時回傳 `-1` |
| `Rear()` | 回傳尾端元素；為空時回傳 `-1` |
| `IsEmpty()`、`IsFull()` | 回傳佇列是否為空、是否已滿 |
| `Free()` | 釋放佇列使用的所有記憶體 |

## 限制條件

- `1 <= k <= 1000`，`0 <= value <= 1000`，最多呼叫 3000 次。
- 允許使用 `malloc`／`free`（LeetCode C 版 API 的要求），但 `Free` 必須釋放 `Create` 配置的所有記憶體。
- 除了 `Create` 與 `Free`，每個操作都必須是 O(1)。
- 不可用逐項搬移資料的方式模擬佇列。

## 測試要點

`k = 3`：

1. 連續放入 `1`、`2`、`3` 都成功
2. 放入 `4` 失敗
3. `Rear` 為 `3`，且佇列已滿
4. 取出一個元素成功
5. 再放入 `4` 成功
6. `Rear` 為 `4`

## 反思題

1. 你用什麼方式區分「空」與「滿」？如果 head 與 tail 相等，這兩種狀態要怎麼分辨？還有哪些替代設計？
2. `Rear` 的索引在回繞時怎麼算？如果 tail 剛好在索引 0，你的公式會不會算出負數或越界？
3. 你的 `Ring_Buffer` 練習和 `EmbeddedC` 的舊題都不使用 heap。在 MCU 上，固定大小的靜態陣列和 `malloc` 各有什麼風險？

## 完成條件

在 `EmbeddedC` 目錄下執行：

```bash
mingw32-make t=leetcode/0622_circular_queue
```

最後顯示 `All tests passed.` 即完成。
