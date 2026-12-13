#include <stddef.h>

#include "solution.h"
#include "test_assert.h"

static void test_find_char(void)
{
    const char *s = "LED=ON";

    ASSERT_TRUE(find_char(s, 'L') == s);
    ASSERT_TRUE(find_char(s, '=') == s + 3);
    ASSERT_TRUE(find_char(s, 'N') == s + 5);
    ASSERT_TRUE(find_char(s, 'X') == NULL);
    ASSERT_TRUE(find_char(s, '\0') == s + 6);
    ASSERT_TRUE(find_char("", 'A') == NULL);
}

static void test_seg7(void)
{
    ASSERT_EQ(0x3F, seg7_code(0));
    ASSERT_EQ(0x06, seg7_code(1));
    ASSERT_EQ(0x7F, seg7_code(8));
    ASSERT_EQ(0x6F, seg7_code(9));
    ASSERT_EQ(0x00, seg7_code(10));
    ASSERT_EQ(0x00, seg7_code(255));
}

int main(void)
{
    test_find_char();
    test_seg7();

    return TEST_REPORT();
}
