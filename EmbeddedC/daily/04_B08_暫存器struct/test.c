#include <stddef.h>
#include <string.h>

#include "solution.h"
#include "test_assert.h"

static void test_layout(void)
{
    ASSERT_EQ(0x00, offsetof(gpio_regs_t, MODER));
    ASSERT_EQ(0x04, offsetof(gpio_regs_t, OTYPER));
    ASSERT_EQ(0x08, offsetof(gpio_regs_t, OSPEEDR));
    ASSERT_EQ(0x0C, offsetof(gpio_regs_t, PUPDR));
    ASSERT_EQ(0x10, offsetof(gpio_regs_t, IDR));
    ASSERT_EQ(0x14, offsetof(gpio_regs_t, ODR));
    ASSERT_EQ(0x18, offsetof(gpio_regs_t, BSRR));
    ASSERT_EQ(0x1C, offsetof(gpio_regs_t, LCKR));
    ASSERT_EQ(0x20, offsetof(gpio_regs_t, AFR));
    ASSERT_EQ(0x28, sizeof(gpio_regs_t));
}

static void test_write(void)
{
    gpio_regs_t g;

    memset((void *)&g, 0, sizeof(g));
    gpio_write(&g, 7U, true);
    ASSERT_EQ(0x00000080UL, g.BSRR);
    gpio_write(&g, 7U, false);
    ASSERT_EQ(0x00800000UL, g.BSRR);
    ASSERT_EQ(0, g.ODR);
}

static void test_af(void)
{
    gpio_regs_t g;

    memset((void *)&g, 0, sizeof(g));
    g.AFR[0] = 0x70000000UL; /* PA7 = AF7 */
    g.AFR[1] = 0x00000770UL; /* PA9、PA10 = AF7（USART1） */
    ASSERT_EQ(7, gpio_get_af(&g, 7U));
    ASSERT_EQ(0, gpio_get_af(&g, 0U));
    ASSERT_EQ(7, gpio_get_af(&g, 9U));
    ASSERT_EQ(7, gpio_get_af(&g, 10U));
    ASSERT_EQ(0, gpio_get_af(&g, 8U));
}

int main(void)
{
    test_layout();
    test_write();
    test_af();

    return TEST_REPORT();
}
