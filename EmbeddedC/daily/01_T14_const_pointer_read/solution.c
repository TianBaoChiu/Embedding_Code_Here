#include "solution.h"

/* TODO */
const int answers[6] = {
    BOTH_OK, /* 0: int *p              */
    ONLY_PTR, /* 1: const int *p        */
    ONLY_PTR, /* 2: int const *p        */
    ONLY_DATA, /* 3: int *const p        */
    NONE, /* 4: const int *const p  */
    ONLY_PTR, /* 5: const int *p 指到非 const 的 x */
};
