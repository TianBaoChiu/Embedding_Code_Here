# LC 191｜Number of 1 Bits

統計 32-bit 無號整數中值為 `1` 的 bit 數量（Hamming weight）。韌體裡常用來計算狀態暫存器中有幾個旗標被設起來。

LeetCode 原題：<https://leetcode.com/problems/number-of-1-bits/>

## 要完成的 API

在 `solution.c` 完成：

```c
int hammingWeight(uint32_t n);
```

回傳 `n` 中值為 `1` 的 bit 數量，範圍是 `0`～`32`。

> LeetCode 目前的 C 版簽章參數是 `int n`；這裡改用 `uint32_t`，以符合暫存器值的韌體情境。

## 限制條件

- 輸入範圍為完整的 `uint32_t`。
- 只能用整數與位元運算，不可轉成字串。
- 不使用 `__builtin_popcount()`，或其他直接完成統計的函式。
- 不使用 heap。

## 測試要點

- `0` → `0`
- `1` → `1`
- `11`（`0b1011`）→ `3`
- `0x80000000`（只有最高位元）→ `1`
- `0xFFFFFFFF` → `32`

## 反思題

1. 你的做法迴圈次數是固定 32 次，還是和輸入有關？兩種做法各適合什麼情況？
2. 如果參數是有號的 `int`，對負數做右移可能發生什麼事？這是否會讓迴圈停不下來？
3. 如果要統計一整個 `uint32_t` 陣列（例如一塊 bitmap）的 1 bit 數量，有哪些方式可以加速？要付出什麼代價？

## 完成條件

在 `EmbeddedC` 目錄下執行：

```bash
mingw32-make t=leetcode/0191_number_of_1_bits
```

最後顯示 `All tests passed.` 即完成。
