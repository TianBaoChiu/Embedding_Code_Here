# LC 206｜Reverse Linked List

反轉單向鏈結串列，分別用迭代與遞迴兩種方式實作。練習指標操作，以及在改寫 `next` 之前保存必要的資訊。

LeetCode 原題：<https://leetcode.com/problems/reverse-linked-list/>

## 要完成的 API

節點型別定義在 `solution.h`：

```c
struct ListNode
{
    int val;
    struct ListNode *next;
};
```

在 `solution.c` 完成：

```c
struct ListNode *reverseList(struct ListNode *head);          /* 迭代版 */
struct ListNode *reverseListRecursive(struct ListNode *head); /* 遞迴版 */
```

兩個函式都回傳反轉後串列的新 head。

## 限制條件

- 節點數量 0～5000，`-5000 <= val <= 5000`。
- 原地反轉：只能改寫既有節點的 `next`，不可配置新節點，也不可修改 `val`。
- 迭代版的額外空間為 O(1)；遞迴版的呼叫深度為 O(n)。
- 兩個版本的時間都是 O(n)。
- 測試的節點放在 stack 上，因此函式內不可 `free` 節點。

## 測試要點

兩個版本都要通過：

- `head == NULL` → 回傳 `NULL`
- 單一節點 → 回傳同一個節點，且其 `next` 為 `NULL`
- 5 個節點 `1→2→3→4→5` → `5→4→3→2→1`，最後一個節點的 `next` 為 `NULL`

## 反思題

1. 迭代版每一輪需要同時記住哪幾個節點？如果少記一個，會在哪一步把串列弄斷？
2. 遞迴版的「最小問題」是什麼？回到上一層時，要怎麼把目前的節點接到已反轉的部分後面？
3. 在 stack 只有幾 KB 的 MCU 上，遞迴版處理 5000 個節點可能發生什麼事？韌體程式通常怎麼避免？

## 完成條件

在 `EmbeddedC` 目錄下執行：

```bash
mingw32-make t=leetcode/0206_reverse_list
```

最後顯示 `All tests passed.` 即完成。
