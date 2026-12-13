#include <stdbool.h>

#include "solution.h"
#include "test_assert.h"

/* 依序餵入 raw，回傳最後一次的 stable */
static bool feed(debounce_t *d, const bool *seq, unsigned n)
{
    bool s = false;

    for (unsigned i = 0; i < n; i++)
    {
        s = debounce_update(d, seq[i]);
    }
    return s;
}

static void test_init(void)
{
    debounce_t d;

    debounce_init(&d);
    ASSERT_TRUE(d.stable == false);
    ASSERT_EQ(0, d.count);
}

static void test_clean_press(void)
{
    debounce_t d;
    const bool seq[] = { true, true };

    debounce_init(&d);
    ASSERT_TRUE(feed(&d, seq, 2U) == false); /* 只有 2 次，還不算 */
    ASSERT_TRUE(debounce_update(&d, true) == true); /* 第 3 次 */
}

static void test_bounce(void)
{
    debounce_t d;
    const bool seq[] = { true, false, true, false, true, true };

    debounce_init(&d);
    ASSERT_TRUE(feed(&d, seq, 6U) == false);       /* 最後只連續 2 次 true */
    ASSERT_TRUE(debounce_update(&d, true) == true); /* 第 3 次才算按下 */
}

static void test_release(void)
{
    debounce_t d;
    const bool press[] = { true, true, true };
    const bool rel[] = { false, true, false, false };

    debounce_init(&d);
    ASSERT_TRUE(feed(&d, press, 3U) == true);
    ASSERT_TRUE(feed(&d, rel, 4U) == true);          /* 放開途中彈跳，只連續 2 次 false */
    ASSERT_TRUE(debounce_update(&d, false) == false); /* 第 3 次才算放開 */
}

static void test_glitch(void)
{
    debounce_t d;
    const bool seq[] = { false, false, false, true, false, false };

    debounce_init(&d);
    ASSERT_TRUE(feed(&d, seq, 6U) == false); /* 單一雜訊不算按下 */
}

int main(void)
{
    test_init();
    test_clean_press();
    test_bounce();
    test_release();
    test_glitch();

    return TEST_REPORT();
}
