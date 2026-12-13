#ifndef SOLUTION_H
#define SOLUTION_H

#include <stdint.h>

#define GPIO_MODER_OFS 0x00U
#define GPIO_IDR_OFS   0x10U
#define GPIO_ODR_OFS   0x14U
#define GPIO_BSRR_OFS  0x18U

void gpio_set_output(uintptr_t base, unsigned pin);
void gpio_set_pin(uintptr_t base, unsigned pin);
void gpio_reset_pin(uintptr_t base, unsigned pin);
uint32_t gpio_read_pin(uintptr_t base, unsigned pin);

#endif /* SOLUTION_H */
