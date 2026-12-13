#include <stdint.h>
#include <string.h>

#include "solution.h"
#include "test_assert.h"

/* 假的 GPIO：10 個 32 位元暫存器（MODER～AFRH） */
static volatile uint32_t fake_gpio[10];

#define FAKE(ofs) fake_gpio[(ofs) / 4U]
#define BASE ((uintptr_t)fake_gpio)

static void reset_fake(void)
{
    for (unsigned i = 0; i < 10U; i++)
    {
        fake_gpio[i] = 0U;
    }
}

static void test_set_output(void)
{
    reset_fake();
    FAKE(GPIO_MODER_OFS) = 0xFFFFFFFFUL;
    gpio_set_output(BASE, 7U);
    ASSERT_EQ(0xFFFF7FFFUL, FAKE(GPIO_MODER_OFS));

    FAKE(GPIO_MODER_OFS) = 0U;
    gpio_set_output(BASE, 0U);
    ASSERT_EQ(0x00000001UL, FAKE(GPIO_MODER_OFS));
}

static void test_bsrr(void)
{
    reset_fake();
    gpio_set_pin(BASE, 7U);
    ASSERT_EQ(0x00000080UL, FAKE(GPIO_BSRR_OFS));

    gpio_reset_pin(BASE, 7U);
    ASSERT_EQ(0x00800000UL, FAKE(GPIO_BSRR_OFS));

    gpio_set_pin(BASE, 15U);
    ASSERT_EQ(0x00008000UL, FAKE(GPIO_BSRR_OFS));
    ASSERT_EQ(0, FAKE(GPIO_ODR_OFS)); /* 沒有碰 ODR */
}

static void test_read(void)
{
    reset_fake();
    FAKE(GPIO_IDR_OFS) = 0x00000001UL; /* PA0 = KEY1 按下 */
    ASSERT_EQ(1, gpio_read_pin(BASE, 0U));
    ASSERT_EQ(0, gpio_read_pin(BASE, 13U));

    FAKE(GPIO_IDR_OFS) = 0x00002000UL; /* PC13 = KEY2 */
    ASSERT_EQ(1, gpio_read_pin(BASE, 13U));
}

int main(void)
{
    test_set_output();
    test_bsrr();
    test_read();

    return TEST_REPORT();
}
