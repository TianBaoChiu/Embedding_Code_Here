#include "solution.h"

size_t my_strlen(const char *s)
{
    /* TODO: 用指標走到 '\0'，回傳走過的字元數（不含 '\0'）。 */
    size_t count = 0;

    while(1)
    {
        if(*s == '\0')
            break;

        count ++;
        s++;
    }



    return count;
}

char *my_strcpy(char *dst, const char *src)
{
    /* TODO: 把 src 連同 '\0' 複製到 dst，回傳 dst 一開始的位址。 */
    char *p = dst;

    while(1)
    {
        if(*src == '\0')
        {
            *dst = *src;
            break;
        }
        *dst = *src;
        dst++;
        src++;
    }
    return p;
}
