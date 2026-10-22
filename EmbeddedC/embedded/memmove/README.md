# memmove｜自己實作記憶體搬移

韌體常在同一塊 buffer 內搬移資料，例如把 UART 接收 buffer 中已處理的位元組往前挪。來源與目的地重疊時，簡單的逐 byte 複製可能在讀到資料前就先把它覆蓋掉。請在不依賴標準函式庫的前提下，實作行為與 `memmove` 相同的函式。

## 要完成的 API

在 `solution.c` 完成：

```c
void *my_memmove(void *dst, const void *src, size_t n);
```

- 把 `src` 開始的 `n` 個 byte 複製到 `dst`。
- 即使兩塊區域重疊，複製結果也必須等於「先把來源完整讀出，再寫入目的地」。
- 回傳 `dst`。

## 限制條件

- `solution.c` 不可使用標準函式庫：不 include `<string.h>`，不呼叫 `memcpy`、`memmove` 等函式。
- 不使用 heap，也不使用暫存 buffer；額外空間 O(1)。
- 時間 O(n)。
- `n == 0` 時不可讀寫任何 byte，直接回傳 `dst`。
- 呼叫端保證 `dst` 與 `src` 在 `n > 0` 時是有效指標。

## 測試要點

- 兩塊區域不重疊
- 重疊，且 `dst` 在 `src` 之前
- 重疊，且 `dst` 在 `src` 之後
- `n = 0`：buffer 不變，回傳 `dst`
- 每個情況都檢查回傳值是否等於 `dst`

## 反思題

1. 重疊時，`dst` 在 `src` 之前與之後，分別會在哪一步發生「資料尚未讀取就被覆蓋」？請用測試裡的實際 buffer 畫出來說明。
2. 為什麼參數是 `void *`，但實作時需要轉成 `unsigned char *`？用 `uint32_t *` 一次搬 4 byte 會遇到哪些問題？
3. 標準函式庫同時提供 `memcpy` 與 `memmove`。在 DMA 搬移或對效能敏感的韌體程式裡，什麼時候值得選擇 `memcpy`？

## 完成條件

在 `EmbeddedC` 目錄下執行：

```bash
mingw32-make t=embedded/memmove
```

最後顯示 `All tests passed.` 即完成。
