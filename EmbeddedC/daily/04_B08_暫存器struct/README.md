# 04｜用 struct 描述暫存器（B08，10～15 分鐘）

面試考點：STM32 的 `GPIOF->ODR` 就是這一招，把一整組暫存器寫成 struct，再把基底位址轉成 struct 指標。面試常追問：struct 成員為什麼要 `volatile`？欄位順序能不能亂排？

## 題目

`solution.h` 給了 `gpio_regs_t`（照 F407 手冊的順序），但**有兩個地方寫錯**，會讓後面的暫存器全部錯位。

1. 先找出 `solution.h` 的兩個錯、修好（測試會用 `offsetof` 檢查每個暫存器的偏移）。
2. 在 `solution.c` 用 struct 指標完成：

```c
void     gpio_write(gpio_regs_t *gpio, unsigned pin, bool high);  /* 用 BSRR，一次寫入 */
uint32_t gpio_get_af(const gpio_regs_t *gpio, unsigned pin);       /* 讀 AFR：pin 0～7 在 AFR[0]、8～15 在 AFR[1]，每腳 4 bit */
```

## 提示

F407 手冊（RM0090 8.4 節）的順序：MODER、OTYPER、OSPEEDR、PUPDR、IDR、ODR、BSRR、LCKR、AFRL、AFRH，每個都是 32 位元。

## 完成條件

刪掉 `/* TODO */`，Ctrl+Shift+B 看到 `All tests passed.` 就 push。
做完想一下：寫錯一個成員的型別，為什麼「後面全部」都會錯？
