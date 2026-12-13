#ifndef SOLUTION_H
#define SOLUTION_H

#include <stdbool.h>
#include <stdint.h>

#define DEBOUNCE_N 3U

typedef enum
{
    KEY_EVT_NONE,
    KEY_EVT_PRESSED,
    KEY_EVT_RELEASED
} key_evt_t;

typedef struct
{
    bool stable;
    bool last_raw;
    uint8_t count;
} button_t;

void key_init(button_t *k);
key_evt_t key_update(button_t *k, bool raw);

#endif /* SOLUTION_H */
