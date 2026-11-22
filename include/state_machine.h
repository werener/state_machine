/**
 * @file state_machine.h
 * @brief Event-driven state machne abstraction.
 * @note provide STATE_MACHINE_NO_HEAP to compile a no-heap version of the
 * library
 */

#pragma once

#include <stdbool.h>

typedef void (*sm_handler_t)(void *ctx);

typedef struct {
    sm_handler_t on_entry;
    sm_handler_t on_exit;
} sm_state_handlers_t;

typedef struct {
    uint8_t state_from;
    uint8_t state_to;
    uint8_t triggering_event;
} sm_transition_t;

typedef struct {
    uint8_t current_state;         // current state the machine is in. Preferably an enum variant
    sm_transition_t *transitions;  // list of transitions, provided by user
    sm_state_handlers_t *handlers; // list of state handlers, provided by user
} state_machine_t;
