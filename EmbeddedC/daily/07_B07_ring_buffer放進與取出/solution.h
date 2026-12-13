#ifndef SOLUTION_H
#define SOLUTION_H

#include <stdbool.h>
#include <stdint.h>

#define RB_SIZE 8U

typedef struct
{
    uint8_t buf[RB_SIZE];
    uint32_t head; /* 下一個要寫的位置 */
    uint32_t tail; /* 下一個要讀的位置 */
} ring_t;

void rb_init(ring_t *rb);
bool rb_put(ring_t *rb, uint8_t data);
bool rb_get(ring_t *rb, uint8_t *out);
bool rb_is_empty(const ring_t *rb);
bool rb_is_full(const ring_t *rb);

#endif /* SOLUTION_H */
