#include <stdbool.h>
#include <stdint.h>

#include "solution.h"
#include "test_assert.h"

static void test_empty(void)
{
    ring_t rb;
    uint8_t out = 0xAA;

    rb_init(&rb);
    ASSERT_TRUE(rb_is_empty(&rb));
    ASSERT_TRUE(!rb_is_full(&rb));
    ASSERT_TRUE(!rb_get(&rb, &out));
    ASSERT_EQ(0xAA, out); /* 空的時候不動 out */
}

static void test_fifo_order(void)
{
    ring_t rb;
    uint8_t out = 0;

    rb_init(&rb);
    ASSERT_TRUE(rb_put(&rb, 'A'));
    ASSERT_TRUE(rb_put(&rb, 'B'));
    ASSERT_TRUE(!rb_is_empty(&rb));
    ASSERT_TRUE(rb_get(&rb, &out));
    ASSERT_EQ('A', out);
    ASSERT_TRUE(rb_get(&rb, &out));
    ASSERT_EQ('B', out);
    ASSERT_TRUE(rb_is_empty(&rb));
}

static void test_full(void)
{
    ring_t rb;

    rb_init(&rb);
    for (uint8_t i = 0; i < RB_SIZE - 1U; i++)
    {
        ASSERT_TRUE(rb_put(&rb, i));
    }
    ASSERT_TRUE(rb_is_full(&rb));
    ASSERT_TRUE(!rb_put(&rb, 99)); /* 第 8 個放不進去 */
}

static void test_wrap_around(void)
{
    ring_t rb;
    uint8_t out = 0;

    rb_init(&rb);
    /* 放 5 取 5，讓 head、tail 走到後面 */
    for (uint8_t i = 0; i < 5U; i++)
    {
        (void)rb_put(&rb, i);
        (void)rb_get(&rb, &out);
    }
    /* 再放 7 個，會繞回 0 */
    for (uint8_t i = 10; i < 17U; i++)
    {
        ASSERT_TRUE(rb_put(&rb, i));
    }
    ASSERT_TRUE(rb_is_full(&rb));
    for (uint8_t i = 10; i < 17U; i++)
    {
        ASSERT_TRUE(rb_get(&rb, &out));
        ASSERT_EQ(i, out);
    }
    ASSERT_TRUE(rb_is_empty(&rb));
}

int main(void)
{
    test_empty();
    test_fifo_order();
    test_full();
    test_wrap_around();

    return TEST_REPORT();
}
