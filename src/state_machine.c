#include "state_machine.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define ASSERT_NOT_NULL_OR(p, ...)                                                                                             \
    do {                                                                                                                       \
        if ((p) == NULL) {                                                                                                     \
            __VA_ARGS__                                                                                                        \
        }                                                                                                                      \
    } while (0)
