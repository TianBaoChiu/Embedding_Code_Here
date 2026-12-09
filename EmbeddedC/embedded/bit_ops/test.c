#include <stdbool.h>
#include <stdint.h>

#include "solution.h"
#include "test_assert.h"

static void test_set(void)
{
    ASSERT_EQ(0x00000001UL, bit_set(0x00000000UL, 0U));
    ASSERT_EQ(0x80000000UL, bit_set(0x00000000UL, 31U));
    ASSERT_EQ(0xF0F0F0F8UL, bit_set(0xF0F0F0F0UL, 3U));
    ASSERT_EQ(0xF0F0F0F0UL, bit_set(0xF0F0F0F0UL, 4U)); /* 已經是 1 */
}

static void test_clear(void)
{
    ASSERT_EQ(0xFFFFFFFEUL, bit_clear(0xFFFFFFFFUL, 0U));
    ASSERT_EQ(0x7FFFFFFFUL, bit_clear(0xFFFFFFFFUL, 31U));
    ASSERT_EQ(0xF0F0F0E0UL, bit_clear(0xF0F0F0F0UL, 4U));
    ASSERT_EQ(0xF0F0F0F0UL, bit_clear(0xF0F0F0F0UL, 3U)); /* 已經是 0 */
}

static void test_toggle(void)
{
    ASSERT_EQ(0x00000100UL, bit_toggle(0x00000000UL, 8U));
    ASSERT_EQ(0x00000000UL, bit_toggle(0x00000100UL, 8U));
    ASSERT_EQ(0x7FFFFFFFUL, bit_toggle(0xFFFFFFFFUL, 31U));
}

static void test_test(void)
{
    ASSERT_TRUE(bit_test(0x00000001UL, 0U));
    ASSERT_TRUE(bit_test(0x80000000UL, 31U));
    ASSERT_TRUE(!bit_test(0xFFFFFFFEUL, 0U));
    ASSERT_TRUE(!bit_test(0x7FFFFFFFUL, 31U));
}

static void test_field_get(void)
{
    /* MODER：PF7 在 bit 14～15，值 01 表示輸出 */
    const uint32_t moder = 0x00004000UL;

    ASSERT_EQ(1, field_get(moder, 14U, 2U));
    ASSERT_EQ(0, field_get(moder, 12U, 2U));
    ASSERT_EQ(0xAB, field_get(0x00AB0000UL, 16U, 8U));
    ASSERT_EQ(0xF, field_get(0xF0000000UL, 28U, 4U));
}

static void test_field_set(void)
{
    /* 把 PF7 設成輸出（01），其他腳位不能被動到 */
    ASSERT_EQ(0xFFFF7FFFUL, field_set(0xFFFFFFFFUL, 14U, 2U, 0x1U));
    ASSERT_EQ(0x00004000UL, field_set(0x00000000UL, 14U, 2U, 0x1U));
    ASSERT_EQ(0x12CD5678UL, field_set(0x12345678UL, 16U, 8U, 0xCDU));
    ASSERT_EQ(0xA0000000UL, field_set(0x00000000UL, 28U, 4U, 0xAU));
}

static void test_field_set_value_too_wide(void)
{
    /* value 0x7 放進 2 bit 寬的欄位：只留低 2 bit（11），旁邊的欄位不能被蓋到 */
    ASSERT_EQ(0x0000C000UL, field_set(0x00000000UL, 14U, 2U, 0x7U));
    ASSERT_EQ(0x0000BFFFUL, field_set(0x00003FFFUL, 14U, 2U, 0x6U)); /* 0x6 只留 10 */
}

int main(void)
{
    test_set();
    test_clear();
    test_toggle();
    test_test();
    test_field_get();
    test_field_set();
    test_field_set_value_too_wide();

    return TEST_REPORT();
}
