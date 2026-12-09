#ifndef SOLUTION_H
#define SOLUTION_H

#include <stdbool.h>
#include <stdint.h>

uint32_t bit_set(uint32_t reg, unsigned bit);
uint32_t bit_clear(uint32_t reg, unsigned bit);
uint32_t bit_toggle(uint32_t reg, unsigned bit);
bool bit_test(uint32_t reg, unsigned bit);

uint32_t field_get(uint32_t reg, unsigned pos, unsigned width);
uint32_t field_set(uint32_t reg, unsigned pos, unsigned width, uint32_t value);

#endif /* SOLUTION_H */
