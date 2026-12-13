# 07｜Ring buffer：放進、取出、滿和空（B07 第 1 步，15 分鐘）

面試考點：UART 中斷收到一個 byte 就放進 ring buffer，task 再慢慢取出來。這是 ISR 交資料給 task 的標準做法，面試幾乎必問「滿和空怎麼判斷」。1/16 F407 專案會直接用到這支程式。

## 題目

固定 8 格的 byte ring buffer，用「空一格」的做法判斷滿：`head` 是下一個要寫的位置，`tail` 是下一個要讀的位置。

```c
void rb_init(ring_t *rb);
bool rb_put(ring_t *rb, uint8_t data);    /* 滿了回傳 false，不寫入 */
bool rb_get(ring_t *rb, uint8_t *out);    /* 空了回傳 false，不動 *out */
bool rb_is_empty(const ring_t *rb);
bool rb_is_full(const ring_t *rb);
```

- 空：`head == tail`
- 滿：head 再往前一格就會撞到 tail。所以 8 格最多只能放 7 個。
- 走到尾巴要繞回 0。

## 提示

「往前一格」寫成 `(head + 1U) % RB_SIZE`。RB_SIZE 是 2 的次方時，也可以寫成 `& (RB_SIZE - 1U)`，想想看為什麼兩種寫法一樣。

## 完成條件

刪掉 `/* TODO */`，Ctrl+Shift+B 看到 `All tests passed.` 就 push。
做完想一下：為什麼要空一格？不空一格的話，還有什麼別的辦法分得出滿和空？
