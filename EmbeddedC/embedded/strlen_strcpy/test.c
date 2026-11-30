#include <stddef.h>
#include <string.h>

#include "solution.h"
#include "test_assert.h"

/* test.c 可以用 memcmp、memset 驗證結果；限制只針對 solution.c。 */

static void test_strlen(void)
{
    ASSERT_EQ(0, my_strlen(""));
    ASSERT_EQ(1, my_strlen("A"));
    ASSERT_EQ(5, my_strlen("Hello"));
    ASSERT_EQ(11, my_strlen("Hello World"));
}

static void test_strlen_stops_at_first_nul(void)
{
    const char buf[] = { 'A', 'B', '\0', 'C', 'D', '\0' };

    ASSERT_EQ(2, my_strlen(buf));
}

static void test_strcpy_empty(void)
{
    char dst[4];

    memset(dst, 'x', sizeof(dst));
    ASSERT_TRUE(my_strcpy(dst, "") == dst);
    ASSERT_EQ('\0', dst[0]);
    ASSERT_EQ('x', dst[1]);
}

static void test_strcpy_normal(void)
{
    char dst[16];

    memset(dst, 'x', sizeof(dst));
    ASSERT_TRUE(my_strcpy(dst, "Hello World") == dst);
    ASSERT_EQ(0, memcmp(dst, "Hello World", 12U)); /* 含 '\0' */
    ASSERT_EQ('x', dst[12]);                       /* '\0' 之後沒被寫到 */
}

static void test_strcpy_single_char(void)
{
    char dst[3];

    memset(dst, 'x', sizeof(dst));
    ASSERT_TRUE(my_strcpy(dst, "Z") == dst);
    ASSERT_EQ('Z', dst[0]);
    ASSERT_EQ('\0', dst[1]);
    ASSERT_EQ('x', dst[2]);
}

int main(void)
{
    test_strlen();
    test_strlen_stops_at_first_nul();
    test_strcpy_empty();
    test_strcpy_normal();
    test_strcpy_single_char();

    return TEST_REPORT();
}
