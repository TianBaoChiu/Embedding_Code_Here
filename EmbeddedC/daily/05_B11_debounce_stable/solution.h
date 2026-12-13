#ifndef SOLUTION_H
#define SOLUTION_H

#include <stdbool.h>
#include <stdint.h>

#define DEBOUNCE_N 3U

typedef struct
{
    bool stable;
    bool last_raw;
    uint8_t count;
} debounce_t;

void debounce_init(debounce_t *d);
bool debounce_update(debounce_t *d, bool raw);

#endif /* SOLUTION_H */
