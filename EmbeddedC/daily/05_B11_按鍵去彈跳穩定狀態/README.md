# 05｜按鍵去彈跳：判斷穩定狀態（B11 第 1 步，10～15 分鐘）

面試考點：機械按鍵按下時，訊號會在幾 ms 內 0、1 亂跳。面試常問「怎麼去彈跳」，標準答案是「定時取樣，連續 N 次一樣才算數」。這題先做這一步，明天 06 再加「按下事件只報一次」。

## 題目

每 10 ms 呼叫一次 `debounce_update()`，傳入按鍵目前讀到的電位（`raw`，按下＝true）。
**連續 3 次讀到一樣的值**，才更新 `stable`；不到 3 次就維持舊的 `stable`。

```c
typedef struct {
    bool    stable;   /* 去彈跳後的狀態（一開始 false） */
    bool    last_raw; /* 上一次讀到的值 */
    uint8_t count;    /* last_raw 已經連續幾次 */
} debounce_t;

void debounce_init(debounce_t *d);
bool debounce_update(debounce_t *d, bool raw);   /* 回傳更新後的 stable */
```

## 提示

每次進來先比 `raw` 和 `last_raw`：一樣就 count 加一，不一樣就重新從 1 算。count 到 3 就把 stable 設成 raw。

## 完成條件

刪掉 `/* TODO */`，Ctrl+Shift+B 看到 `All tests passed.` 就 push。
做完想一下：N 選 3、取樣 10 ms，按鍵反應最慢要多久？N 取太大或太小各有什麼問題？
