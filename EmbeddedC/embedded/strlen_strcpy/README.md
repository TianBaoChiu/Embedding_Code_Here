# strlen、strcpy｜自己實作字串長度與複製（題庫 B03）

C 的字串只是「一串 char，最後一個是 `'\0'`」，沒有記錄長度。韌體裡解析 UART 指令、組 log 字串都靠這個約定。這題練的是**用指標走訪記憶體**，以及搞清楚「指標本身」和「指標指到的東西」的差別。

## 要完成的 API

在 `solution.c` 完成：

```c
size_t my_strlen(const char *s);
char *my_strcpy(char *dst, const char *src);
```

- `my_strlen`：回傳 `s` 的長度，不含結尾的 `'\0'`。
- `my_strcpy`：把 `src` 連同結尾的 `'\0'` 複製到 `dst`，回傳 `dst`（一開始的位址）。

## 限制條件

- `solution.c` 不可 include `<string.h>`，不呼叫 `strlen`、`strcpy` 等函式。
- **用指標走訪**（`p++`、`*p`），不用 `s[i]` 的陣列索引寫法。
- 呼叫端保證：指標不是 NULL、`dst` 夠大、兩塊不重疊。

## 測試要點

- 空字串 `""`：長度 0；複製後 `dst[0] == '\0'`
- 一般字串、單一字元
- 中間帶空白的字串
- `my_strcpy` 的回傳值等於 `dst` 一開始的位址
- 複製會連 `'\0'` 一起寫入，且不會寫超過 `'\0'` 之後的位置

## 反思題（做完在對話裡口頭講就好）

1. `my_strcpy` 裡你一邊走一邊 `dst++`，最後為什麼不能直接 `return dst;`？
2. 參數 `src` 為什麼是 `const char *`？如果寫成 `char *const src` 意思差在哪？
3. 如果 `dst` 不夠大，會發生什麼事？在 MCU 上可能壞到誰？`strncpy`、`strlcpy` 各怎麼處理，代價是什麼？

## 完成條件

在 `EmbeddedC` 目錄下執行：

```bash
mingw32-make t=embedded/strlen_strcpy
```

最後顯示 `All tests passed.` 即完成。做完 push，再到「陪練 C 語言」串說一聲。
