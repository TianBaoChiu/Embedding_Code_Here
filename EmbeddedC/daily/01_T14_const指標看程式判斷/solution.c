#include "solution.h"

/* TODO */
const int answers[6] = {
    BOTH_OK, /* 0: int *p              */
    BOTH_OK, /* 1: const int *p        */
    BOTH_OK, /* 2: int const *p        */
    BOTH_OK, /* 3: int *const p        */
    BOTH_OK, /* 4: const int *const p  */
    BOTH_OK, /* 5: const int *p 指到非 const 的 x */
};
