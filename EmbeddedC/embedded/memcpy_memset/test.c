#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "solution.h"
#include "test_assert.h"

/* test.c 可以用 memcmp 驗證結果；限制只針對 solution.c。 */

static void test_memset_zero(void)
{
    unsigned char buf[8] = { 1, 2, 3, 4, 5, 6, 7, 8 };
    const unsigned char expect[8] = { 0, 0, 0, 0, 0, 6, 7, 8 };

    ASSERT_TRUE(my_memset(buf, 0, 5U) == buf);
    ASSERT_EQ(0, memcmp(buf, expect, sizeof(buf)));
}

static void test_memset_pattern(void)
{
    unsigned char buf[4] = { 0 };

    ASSERT_TRUE(my_memset(buf, 0xAB, sizeof(buf)) == buf);
    ASSERT_EQ(0xAB, buf[0]);
    ASSERT_EQ(0xAB, buf[3]);
}

static void test_memset_value_truncated(void)
{
    unsigned char buf[2] = { 0 };

    my_memset(buf, 0x1FF, sizeof(buf));
    ASSERT_EQ(0xFF, buf[0]);
    ASSERT_EQ(0xFF, buf[1]);
}

static void test_memset_int_array(void)
{
    uint32_t arr[3] = { 0 };

    my_memset(arr, 1, sizeof(arr));
    ASSERT_EQ(0x01010101UL, arr[0]); /* 不是 1：memset 是一個 byte 一個 byte 填 */
    ASSERT_EQ(0x01010101UL, arr[2]);
}

static void test_memset_zero_length(void)
{
    unsigned char buf[2] = { 7, 7 };

    ASSERT_TRUE(my_memset(buf, 0, 0U) == buf);
    ASSERT_EQ(7, buf[0]);
}

static void test_memcpy_bytes(void)
{
    const char src[] = "ABCDEF";
    char dst[] = "xxxxxx";

    ASSERT_TRUE(my_memcpy(dst, src, 3U) == dst);
    ASSERT_EQ(0, memcmp(dst, "ABCxxx", 6U));
}

typedef struct
{
    uint8_t id;
    uint16_t len;
    uint32_t crc;
} packet_t;

static void test_memcpy_struct(void)
{
    const packet_t src = { 0x12, 0x3456, 0x89ABCDEFUL };
    packet_t dst = { 0, 0, 0 };

    ASSERT_TRUE(my_memcpy(&dst, &src, sizeof(src)) == &dst);
    ASSERT_EQ(0x12, dst.id);
    ASSERT_EQ(0x3456, dst.len);
    ASSERT_EQ(0x89ABCDEFUL, dst.crc);
}

static void test_memcpy_zero_length(void)
{
    const char src[] = "AB";
    char dst[] = "xy";

    ASSERT_TRUE(my_memcpy(dst, src, 0U) == dst);
    ASSERT_EQ('x', dst[0]);
}

int main(void)
{
    test_memset_zero();
    test_memset_pattern();
    test_memset_value_truncated();
    test_memset_int_array();
    test_memset_zero_length();
    test_memcpy_bytes();
    test_memcpy_struct();
    test_memcpy_zero_length();

    return TEST_REPORT();
}
