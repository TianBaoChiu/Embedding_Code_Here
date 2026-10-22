#include <stddef.h>
#include <string.h>

#include "solution.h"
#include "test_assert.h"

/* test.c 可以用 memcmp 驗證結果；限制只針對 solution.c。 */

static void test_no_overlap(void)
{
    const char src[] = "ABCDEF";
    char dst[] = "xxxxxx";

    ASSERT_TRUE(my_memmove(dst, src, 6U) == dst);
    ASSERT_EQ(0, memcmp(dst, "ABCDEF", 6U));
    ASSERT_EQ(0, memcmp(src, "ABCDEF", 6U));
}

static void test_overlap_dst_before_src(void)
{
    char buf[] = "ABCDEFGHIJ";

    /* buf[2..7] 搬到 buf[0..5] */
    ASSERT_TRUE(my_memmove(buf, buf + 2, 6U) == buf);
    ASSERT_EQ(0, memcmp(buf, "CDEFGHGHIJ", 10U));
}

static void test_overlap_dst_after_src(void)
{
    char buf[] = "ABCDEFGHIJ";

    /* buf[0..5] 搬到 buf[2..7] */
    ASSERT_TRUE(my_memmove(buf + 2, buf, 6U) == buf + 2);
    ASSERT_EQ(0, memcmp(buf, "ABABCDEFIJ", 10U));
}

static void test_zero_length(void)
{
    char buf[] = "ABCDEF";

    ASSERT_TRUE(my_memmove(buf + 1, buf, 0U) == buf + 1);
    ASSERT_EQ(0, memcmp(buf, "ABCDEF", 6U));
}

int main(void)
{
    test_no_overlap();
    test_overlap_dst_before_src();
    test_overlap_dst_after_src();
    test_zero_length();

    return TEST_REPORT();
}
