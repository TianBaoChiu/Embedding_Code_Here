# memcpy、memset｜自己實作記憶體複製與填值（題庫 B06）

韌體裡清 buffer、初始化 struct、把封包抄進傳送 buffer，都靠這兩個函式。這題練的是用 `void *` 接任何型別，再轉成 `unsigned char *` 一個 byte 一個 byte 操作，並分清楚「n 是 byte 數，不是元素數」。

## 開工前 5 分鐘

不看答案，重寫上週的 `my_strcpy`（寫在紙上或空白檔都可以），寫完再開始這題。

## 要完成的 API

在 `solution.c` 完成：

```c
void *my_memset(void *dst, int value, size_t n);
void *my_memcpy(void *dst, const void *src, size_t n);
```

- `my_memset`：把 `dst` 開始的 `n` 個 byte 都設成 `(unsigned char)value`，回傳 `dst`。
- `my_memcpy`：把 `src` 開始的 `n` 個 byte 複製到 `dst`，回傳 `dst`。呼叫端保證兩塊不重疊（重疊的情況是 memmove 那題）。

## 限制條件

- `solution.c` 不可 include `<string.h>`，不呼叫 `memset`、`memcpy` 等函式。
- 用指標走訪，不用暫存 buffer、不用 heap。
- `n == 0` 時不可讀寫任何 byte，直接回傳 `dst`。

## 測試要點

- memset 填 0、填 0xAB；只動前 n 個 byte，後面不變
- memset 的 value 傳 0x1FF 時只取低 8 bit（0xFF）
- memset 用在 int 陣列：每個 byte 都是 1，int 值是 0x01010101
- memcpy 抄 char 陣列、抄 struct；只動前 n 個 byte
- `n = 0`：不動任何 byte
- 兩個函式的回傳值都等於 `dst`

## 反思題（做完在對話裡口頭講就好）

1. `memset(arr, 1, sizeof(arr))` 能把 int 陣列每個元素設成 1 嗎？為什麼？
2. 為什麼參數是 `void *`，實作時要轉成 `unsigned char *`？
3. memcpy 和 memmove 差在哪？什麼時候一定要用 memmove？

## 完成條件

VS Code 開 `EmbeddedC`，打開這題的 solution.c 按 Ctrl+Shift+B，或在 `EmbeddedC` 下執行：

```bash
mingw32-make t=embedded/memcpy_memset
```

最後顯示 `All tests passed.` 即完成。
