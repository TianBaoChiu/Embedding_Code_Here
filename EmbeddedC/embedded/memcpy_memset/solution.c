#include "solution.h"

void *my_memset(void *dst, int value, size_t n)
{
    /* TODO: 把 dst 開始的 n 個 byte 設成 (unsigned char)value，回傳 dst。 */

    unsigned char *p = (unsigned char *)dst; //先保存dst初始位置
    //開始搬運
    for(size_t i = 0; i < n ; i++)
    {
        *p = (unsigned char)value;
        p++;
    }

    return dst;
}

void *my_memcpy(void *dst, const void *src, size_t n)
{
    /* TODO: 把 src 的 n 個 byte 複製到 dst（不重疊），回傳 dst。 */

    unsigned char *p = (unsigned char *) dst;
    const unsigned char *q = (const unsigned char*) src;


    for(size_t i = 0 ; i < n ; i++)
    {
        *p = *q;
        p++;
        q++;
    }

    return dst;
}
