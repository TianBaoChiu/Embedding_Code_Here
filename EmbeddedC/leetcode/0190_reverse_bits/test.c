#include <stdint.h>

#include "solution.h"
#include "test_assert.h"

static void test_zero(void)
{
    ASSERT_EQ(0U, reverse_bits_u32(0U));
}

static void test_single_bits(void)
{
    ASSERT_EQ(UINT32_C(0x80000000), reverse_bits_u32(1U));
    ASSERT_EQ(1U, reverse_bits_u32(UINT32_C(0x80000000)));
}

static void test_common_values(void)
{
    ASSERT_EQ(UINT32_C(0xD0000000), reverse_bits_u32(11U));
    ASSERT_EQ(UINT32_C(0xE6A2C480), reverse_bits_u32(UINT32_C(0x01234567)));
}

static void test_alternating_bits(void)
{
    ASSERT_EQ(UINT32_C(0x55555555), reverse_bits_u32(UINT32_C(0xAAAAAAAA)));
    ASSERT_EQ(UINT32_C(0xAAAAAAAA), reverse_bits_u32(UINT32_C(0x55555555)));
}

static void test_all_bits_set(void)
{
    ASSERT_EQ(UINT32_MAX, reverse_bits_u32(UINT32_MAX));
}

static void test_round_trip(void)
{
    const uint32_t value = UINT32_C(0x89ABCDEF);

    ASSERT_EQ(value, reverse_bits_u32(reverse_bits_u32(value)));
}

int main(void)
{
    test_zero();
    test_single_bits();
    test_common_values();
    test_alternating_bits();
    test_all_bits_set();
    test_round_trip();

    return TEST_REPORT();
}
