# 位元運算｜set、clear、toggle、檢查與讀寫欄位

韌體每天都在做這件事：設定 GPIO 的 MODER、打開 RCC 的時鐘、讀狀態暫存器的旗標。做法都一樣，只動要改的那幾個 bit，其他 bit 一律不能碰到。這題練的是 `|`、`&`、`~`、`^`、`<<` 這幾個運算子，以及「mask」的觀念。

## 開工前 5 分鐘

不看答案，重寫上週的 `my_memcpy`（寫在紙上或空白檔都可以），寫完再開始這題。

## 要完成的 API

在 `solution.c` 完成（`reg` 是暫存器目前的值，回傳改完的新值；`bit` 從 0 數到 31）：

```c
uint32_t bit_set(uint32_t reg, unsigned bit);      /* 把第 bit 位設成 1 */
uint32_t bit_clear(uint32_t reg, unsigned bit);    /* 把第 bit 位清成 0 */
uint32_t bit_toggle(uint32_t reg, unsigned bit);   /* 把第 bit 位反轉 */
bool     bit_test(uint32_t reg, unsigned bit);     /* 第 bit 位是不是 1 */

/* 欄位：從第 pos 位開始、寬 width 位（width 1～31） */
uint32_t field_get(uint32_t reg, unsigned pos, unsigned width);
uint32_t field_set(uint32_t reg, unsigned pos, unsigned width, uint32_t value);
```

- `field_set`：先把那一段清成 0，再把 `value` 放進去；`value` 超過欄位寬度時，多出來的 bit 要丟掉，不能蓋到旁邊的欄位。
- 例子：STM32 的 GPIOx_MODER 每個腳位佔 2 bit，PF7 設成輸出就是 `field_set(moder, 7 * 2, 2, 0x1)`。

## 限制條件

- 不用迴圈，每個函式用位元運算一兩行寫完。
- 常數 1 要寫成 `1U`（無號），想想為什麼。

## 測試要點

- set／clear／toggle 只動指定的 bit，其他 bit 不變
- bit 0 和 bit 31 都要對
- field_get 讀出 MODER 範例的欄位
- field_set 不會動到欄位外的 bit；value 太大時會被截掉

## 反思題（做完在對話裡口頭講就好）

1. `1 << 31` 和 `1U << 31` 差在哪？哪一個在 C 是未定義行為？
2. 在 MCU 上，`reg |= mask;` 這種「讀、改、寫」如果被中斷打斷，會出什麼事？STM32 的 GPIOx_BSRR 為什麼可以避免這個問題？

## 完成條件

VS Code 開 `EmbeddedC`，打開這題的 solution.c 按 Ctrl+Shift+B，或在 `EmbeddedC` 下執行：

```bash
mingw32-make t=embedded/bit_ops
```

最後顯示 `All tests passed.` 即完成。
