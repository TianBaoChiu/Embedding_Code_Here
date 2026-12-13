# 03｜用位址巨集讀寫暫存器（B08，10～15 分鐘）

面試考點：「給你一個暫存器位址，怎麼用 C 讀寫它？」標準答案就是 `*(volatile uint32_t *)(addr)`。面試官一定追問：為什麼要 `volatile`？

## 題目

真的暫存器在 F407 上才有，這裡用一塊陣列假裝成 GPIO（`base` 是它的位址）。F407 的 GPIO 暫存器偏移：

| 暫存器 | 偏移 |
|---|---|
| MODER | 0x00 |
| IDR | 0x10 |
| ODR | 0x14 |
| BSRR | 0x18 |

1. 在 `solution.h` 已經給好 `REG32(addr)` 的名字，你在 `solution.c` 最上面把它的定義寫出來（刪掉 `/* TODO */` 那行，換成 `#define`）。
2. 用 `REG32` 完成：

```c
void     gpio_set_output(uintptr_t base, unsigned pin);  /* MODER 該腳 2 bit 設成 01，其他腳不動 */
void     gpio_set_pin(uintptr_t base, unsigned pin);     /* 用 BSRR 把該腳拉高 */
void     gpio_reset_pin(uintptr_t base, unsigned pin);   /* 用 BSRR 把該腳拉低 */
uint32_t gpio_read_pin(uintptr_t base, unsigned pin);    /* 讀 IDR，該腳是 1 回傳 1 */
```

## 提示

`gpio_set_output` 就是你上次寫的 field_set：pos = pin × 2，width = 2，value = 1。

## 完成條件

Ctrl+Shift+B 看到 `All tests passed.` 就 push。
做完想一下：`REG32` 拿掉 `volatile`，在開 -O2 的 F407 上讀 IDR 的迴圈會出什麼事？
