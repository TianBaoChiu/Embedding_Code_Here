#include <stdint.h>

#include "solution.h"
#include "test_assert.h"

static void test_zero(void)
{
    ASSERT_EQ(0, hammingWeight(0U));
}

static void test_single_bits(void)
{
    ASSERT_EQ(1, hammingWeight(1U));
    ASSERT_EQ(1, hammingWeight(UINT32_C(0x80000000)));
}

static void test_common_value(void)
{
    ASSERT_EQ(3, hammingWeight(11U));
}

static void test_all_bits_set(void)
{
    ASSERT_EQ(32, hammingWeight(UINT32_C(0xFFFFFFFF)));
}

int main(void)
{
    test_zero();
    test_single_bits();
    test_common_value();
    test_all_bits_set();

    return TEST_REPORT();
}
