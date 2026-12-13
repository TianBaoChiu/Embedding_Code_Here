# 02｜const 參數與唯讀查表（T14，10～15 分鐘）

面試考點：API 參數寫 `const` 是給呼叫端的承諾「我不會改你的資料」；查表加 `static const`，在 MCU 上會放進 Flash（.rodata），不佔 RAM。

## 題目

在 `solution.c` 完成兩個函式：

```c
const char *find_char(const char *s, char c);   /* 回傳 s 裡第一個 c 的位址，找不到回傳 NULL */
uint8_t     seg7_code(uint8_t digit);           /* 0～9 回傳七段顯示器的段碼，其他回傳 0x00 */
```

- `find_char`：用指標走訪，不用 `s[i]`。`c` 是 `'\0'` 時，回傳字串結尾那個 `'\0'` 的位址。
- `seg7_code`：在函式裡宣告一張 `static const uint8_t table[10]`（段碼見下），查表回傳。

```
0:0x3F 1:0x06 2:0x5B 3:0x4F 4:0x66 5:0x6D 6:0x7D 7:0x07 8:0x7F 9:0x6F
```

## 提示

`find_char` 回傳型別是 `const char *`，因為你拿到的是唯讀字串，回傳出去也不能讓人改它。

## 完成條件

刪掉 `/* TODO */`，Ctrl+Shift+B 看到 `All tests passed.` 就 push。
做完想一下：table 拿掉 `const` 會跑去哪一段記憶體？拿掉 `static` 呢？
