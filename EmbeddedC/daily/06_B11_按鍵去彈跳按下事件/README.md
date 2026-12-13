# 06｜按鍵去彈跳：按下事件只報一次（B11 第 2 步，10～15 分鐘）

面試考點：主程式要的通常不是「現在是不是按著」，而是「剛剛被按了一下」。這就是邊緣偵測：比較這次和上次的穩定狀態。這也是狀態機最小的樣子。

## 題目

沿用 05 的做法（可以直接把 05 的程式抄過來），多回傳一個事件：

```c
typedef enum { KEY_EVT_NONE, KEY_EVT_PRESSED, KEY_EVT_RELEASED } key_evt_t;

void      key_init(button_t *k);
key_evt_t key_update(button_t *k, bool raw);   /* 每 10 ms 呼叫一次 */
```

- stable 從 false 變 true 的那一次，回傳 `KEY_EVT_PRESSED`。
- stable 從 true 變 false 的那一次，回傳 `KEY_EVT_RELEASED`。
- 其他時候都回傳 `KEY_EVT_NONE`。按著不放不會一直報 PRESSED。

## 提示

更新 stable 之前，先把舊的 stable 存起來，更新完再比。

## 完成條件

刪掉 `/* TODO */`，Ctrl+Shift+B 看到 `All tests passed.` 就 push。
做完想一下：這個 key_update 放在 F407 的哪裡呼叫比較好：SysTick ISR、TIM 中斷、還是一個 10 ms 的 task？各有什麼代價？
