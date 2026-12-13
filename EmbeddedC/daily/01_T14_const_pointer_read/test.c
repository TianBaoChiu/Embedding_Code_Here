#include "solution.h"
#include "test_assert.h"

int main(void)
{
    ASSERT_EQ(BOTH_OK, answers[0]);
    ASSERT_EQ(ONLY_PTR, answers[1]);
    ASSERT_EQ(ONLY_PTR, answers[2]);
    ASSERT_EQ(ONLY_DATA, answers[3]);
    ASSERT_EQ(NONE, answers[4]);
    ASSERT_EQ(ONLY_PTR, answers[5]);

    return TEST_REPORT();
}
