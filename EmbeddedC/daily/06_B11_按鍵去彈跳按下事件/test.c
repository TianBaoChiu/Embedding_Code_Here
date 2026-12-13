#include <stdbool.h>

#include "solution.h"
#include "test_assert.h"

static void test_press_once(void)
{
    button_t k;

    key_init(&k);
    ASSERT_EQ(KEY_EVT_NONE, key_update(&k, true));
    ASSERT_EQ(KEY_EVT_NONE, key_update(&k, true));
    ASSERT_EQ(KEY_EVT_PRESSED, key_update(&k, true));
    for (int i = 0; i < 10; i++) /* 按著不放 */
    {
        ASSERT_EQ(KEY_EVT_NONE, key_update(&k, true));
    }
}

static void test_release_once(void)
{
    button_t k;

    key_init(&k);
    for (int i = 0; i < 3; i++)
    {
        (void)key_update(&k, true);
    }
    ASSERT_EQ(KEY_EVT_NONE, key_update(&k, false));
    ASSERT_EQ(KEY_EVT_NONE, key_update(&k, true)); /* 放開時彈跳 */
    ASSERT_EQ(KEY_EVT_NONE, key_update(&k, false));
    ASSERT_EQ(KEY_EVT_NONE, key_update(&k, false));
    ASSERT_EQ(KEY_EVT_RELEASED, key_update(&k, false));
    ASSERT_EQ(KEY_EVT_NONE, key_update(&k, false));
}

static void test_bounce_no_event(void)
{
    button_t k;
    int events = 0;
    const bool seq[] = { true, false, true, false, false, true, false, false, false };

    key_init(&k);
    for (unsigned i = 0; i < sizeof(seq) / sizeof(seq[0]); i++)
    {
        if (key_update(&k, seq[i]) != KEY_EVT_NONE)
        {
            events++;
        }
    }
    ASSERT_EQ(0, events);
}

int main(void)
{
    test_press_once();
    test_release_once();
    test_bounce_no_event();

    return TEST_REPORT();
}
