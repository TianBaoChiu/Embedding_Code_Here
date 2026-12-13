#ifndef SOLUTION_H
#define SOLUTION_H

#include <stdbool.h>
#include <stdint.h>

/* F407 GPIO 暫存器（有兩個地方寫錯，找出來修好） */
typedef struct
{
    volatile uint32_t MODER;   /* 0x00 */
    volatile uint32_t OTYPER;  /* 0x04 */
    volatile uint16_t OSPEEDR; /* 0x08 */
    volatile uint32_t PUPDR;   /* 0x0C */
    volatile uint32_t ODR;     /* 0x10 */
    volatile uint32_t IDR;     /* 0x14 */
    volatile uint32_t BSRR;    /* 0x18 */
    volatile uint32_t LCKR;    /* 0x1C */
    volatile uint32_t AFR[2];  /* 0x20 AFRL、0x24 AFRH */
} gpio_regs_t;

void gpio_write(gpio_regs_t *gpio, unsigned pin, bool high);
uint32_t gpio_get_af(const gpio_regs_t *gpio, unsigned pin);

#endif /* SOLUTION_H */
