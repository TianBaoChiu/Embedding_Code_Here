#include "solution.h"

uint32_t bit_set(uint32_t reg, unsigned bit)
{
    /* TODO: 把第 bit 位設成 1，其他位不變。 */
    
    reg |= (1U << bit);

    return reg;
}

uint32_t bit_clear(uint32_t reg, unsigned bit)
{
    /* TODO: 把第 bit 位清成 0，其他位不變。 */
    
    reg &= ~(1U << bit);

    return reg;
}

uint32_t bit_toggle(uint32_t reg, unsigned bit)
{
    /* TODO: 把第 bit 位反轉，其他位不變。 */
    reg ^= (1U << bit);

    return reg;
}

bool bit_test(uint32_t reg, unsigned bit)
{
    /* TODO: 第 bit 位是 1 就回傳 true。 */

    
    return (reg >> bit) & 1U;
}

uint32_t field_get(uint32_t reg, unsigned pos, unsigned width)
{
    /* TODO: 取出從第 pos 位開始、寬 width 位的值（結果放在最低位）。 */

    reg = reg >> pos;

    uint32_t mask = (1U << width) - 1U;

    reg &= mask;

    return reg;
}

uint32_t field_set(uint32_t reg, unsigned pos, unsigned width, uint32_t value)
{
    /* TODO: 先把那一段清成 0，再放入 value（超出寬度的 bit 丟掉）。 */

    uint32_t set_mask = (( 1U << width) - 1U) << pos;

    reg &= ~set_mask;

    reg |= (value << pos) & set_mask;

    return reg;
}
