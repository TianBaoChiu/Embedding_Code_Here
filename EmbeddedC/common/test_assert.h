/*
 * test_assert.h：各題 test.c 共用的最小測試工具
 *
 * 用法：
 *   ASSERT_EQ(expected, actual)  兩值轉成 long long 比較；失敗時印出
 *                                檔名、行號、運算式、期望值與實際值。
 *   ASSERT_TRUE(cond)            cond 為假時印出檔名、行號與運算式。
 *   return TEST_REPORT();        放在 main() 最後，印出通過／失敗數量；
 *                                全部通過回傳 0，否則回傳 1。
 *
 * 注意：
 * - 斷言失敗不會中止程式，後續測試會繼續執行。
 * - 只能被每題的 test.c include（計數器是 static 變數）。
 */

#ifndef TEST_ASSERT_H
#define TEST_ASSERT_H

#include <stdio.h>

static int test_pass_count = 0;
static int test_fail_count = 0;

#define ASSERT_EQ(expected, actual)                                          \
    do                                                                       \
    {                                                                        \
        const long long test_expected_ = (long long)(expected);              \
        const long long test_actual_ = (long long)(actual);                  \
                                                                             \
        if (test_expected_ == test_actual_)                                  \
        {                                                                    \
            test_pass_count++;                                               \
        }                                                                    \
        else                                                                 \
        {                                                                    \
            test_fail_count++;                                               \
            printf("%s:%d: FAIL: ASSERT_EQ(%s, %s)\n"                        \
                   "    expected: %lld (0x%llX)\n"                           \
                   "    actual:   %lld (0x%llX)\n",                          \
                   __FILE__, __LINE__, #expected, #actual,                   \
                   test_expected_, (unsigned long long)test_expected_,       \
                   test_actual_, (unsigned long long)test_actual_);          \
            fflush(stdout);                                                  \
        }                                                                    \
    } while (0)

#define ASSERT_TRUE(cond)                                                    \
    do                                                                       \
    {                                                                        \
        if (cond)                                                            \
        {                                                                    \
            test_pass_count++;                                               \
        }                                                                    \
        else                                                                 \
        {                                                                    \
            test_fail_count++;                                               \
            printf("%s:%d: FAIL: ASSERT_TRUE(%s)\n",                         \
                   __FILE__, __LINE__, #cond);                               \
            fflush(stdout);                                                  \
        }                                                                    \
    } while (0)

static inline int test_report(void)
{
    printf("\nPassed: %d, Failed: %d\n", test_pass_count, test_fail_count);

    if (test_fail_count == 0)
    {
        puts("All tests passed.");
        return 0;
    }

    return 1;
}

#define TEST_REPORT() test_report()

#endif /* TEST_ASSERT_H */
