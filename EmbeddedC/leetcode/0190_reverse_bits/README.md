# LC 190｜Reverse Bits

實作一個適合韌體情境的 32-bit 位元反轉函式，練習用位元遮罩與位移，把來源的每個 bit 依相反順序放進結果。

LeetCode 原題：<https://leetcode.com/problems/reverse-bits/>

## 要完成的 API

在 `solution.c` 完成：

```c
uint32_t reverse_bits_u32(uint32_t value);
```

函式接收一個 32-bit 無號整數，回傳把 32 個 bit 的順序完全反轉後的數值。

```text
輸入的 bit 0 = 1，反轉後應出現在 bit 31

0x00000001 → 0x80000000
```

## 限制條件

- 固定反轉完整的 32 個 bit，前導零也算在位元位置內。
- 這是 bit reversal，不是交換 byte 順序。
- 只能用整數與位元運算，不可轉成字串。
- 不使用 compiler builtin，或其他直接完成 bit reversal 的函式。
- 不使用 heap。

## 測試要點

- `0U` 反轉後仍為 `0U`
- 單一位元：`1U` ↔ `0x80000000`
- 一般數值：`11U` → `0xD0000000`、`0x01234567` → `0xE6A2C480`
- 交錯位元：`0xAAAAAAAA` ↔ `0x55555555`
- 全部位元為 `1`：`UINT32_MAX` 反轉後不變
- 反轉兩次會還原成原值

## 反思題

1. 你的做法每一輪處理幾個 bit？迴圈次數是否和輸入值有關？為什麼這題的迴圈次數必須固定？
2. 如果把參數型別改成 `int32_t`，對負數做右移會發生什麼事？這和題目要求使用無號型別有什麼關係？
3. 如果同一個函式要在 ISR 內被大量呼叫，有哪些方法能減少執行時間？各自要付出什麼記憶體代價？

## 完成條件

在 `EmbeddedC` 目錄下執行：

```bash
mingw32-make t=leetcode/0190_reverse_bits
```

最後顯示 `All tests passed.` 即完成。
