#include "solution.h"

/* TODO */
#define REG32(addr) (*(uint32_t *)0) /* 改成正確的定義：把 addr 當成 volatile uint32_t 的位址取值 */

void gpio_set_output(uintptr_t base, unsigned pin)
{
    (void)base;
    (void)pin;
}

void gpio_set_pin(uintptr_t base, unsigned pin)
{
    (void)base;
    (void)pin;
}

void gpio_reset_pin(uintptr_t base, unsigned pin)
{
    (void)base;
    (void)pin;
}

uint32_t gpio_read_pin(uintptr_t base, unsigned pin)
{
    (void)base;
    (void)pin;

    return 0U;
}
