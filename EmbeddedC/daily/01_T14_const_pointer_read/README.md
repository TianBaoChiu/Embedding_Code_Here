# 01｜const 和指標：看宣告判斷能改什麼（T14，10 分鐘）

面試考點：筆試很愛給一排 `const` 宣告，問哪一行會編不過。核心只有一件事：**const 修飾的是「指標本身」還是「指到的東西」**。這跟你 A01、strcpy 卡過的「指標本身 vs 指到的東西」是同一件事。

## 題目

下面 6 個宣告，每個都接兩行：`*p = 1;`（改指到的東西）和 `p = &y;`（改指標本身）。
判斷每一個宣告「哪一行可以編過」，把答案代號填進 `solution.c` 的 `answers[]`。

```c
int x = 0, y = 0;

/* 0 */ int *p = &x;
/* 1 */ const int *p = &x;
/* 2 */ int const *p = &x;
/* 3 */ int *const p = &x;
/* 4 */ const int *const p = &x;
/* 5 */ const int *p = (const int *)&x;   /* 指到的 x 本身不是 const */
```

答案代號（定義在 `solution.h`）：
- `BOTH_OK`：兩行都能編過
- `ONLY_PTR`：只能改指標本身（`p = &y;` 可以，`*p = 1;` 不行）
- `ONLY_DATA`：只能改指到的東西（`*p = 1;` 可以，`p = &y;` 不行）
- `NONE`：兩行都不行

## 提示

從變數名稱往左讀：`int *const p` 讀成「p 是一個 const 指標，指向 int」。

## 完成條件

把 `/* TODO */` 那行刪掉、填好答案，Ctrl+Shift+B 看到 `All tests passed.` 就 push。
做完想一下（週一口頭講）：第 5 個的 x 明明不是 const，為什麼還是不能透過 p 改？
