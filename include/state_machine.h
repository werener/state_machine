/**
 * @file state_machine.h
 * @brief Event-driven state machne abstraction.
 * @note provide STATE_MACHINE_NO_HEAP to compile a no-heap version of the
 * library
 */

#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef void (*sm_handler_fn)(void *ctx, const void *event_data);
// Returns `true` if the condition of the transition passes
typedef bool (*sm_guard_fn)(void *ctx, const void *event_data);

typedef struct {
    uint8_t state;
    sm_handler_fn on_entry;
    sm_handler_fn on_exit;
} sm_state_listener_t;

typedef struct {
    uint8_t state_from;
    uint8_t state_to;
    uint8_t triggering_event;
    sm_handler_fn on_transition;
    sm_guard_fn guard_transition; // Should return `true` when the condition of the transition passes
} sm_transition_t;

typedef struct {
    uint8_t current_state;                // current state the machine is in. Preferably an enum variant
    sm_transition_t *transitions;         // list of transitions
    size_t transitions_size;              // amount of transitions
    sm_state_listener_t *state_listeners; // list of state state_listeners
    size_t state_listeners_size;          // amount of listeners
    void *user_ctx;                       // Persistent context, owned by the user
} sm_t;

/**
 * @brief Initializes a new state machine.
 *
 * @param sm Pointer to a provided memory, into which the created state machine will be initialized.
 * @param initial_state Initial state of the machine.
 * @param transitions Pointer to an array of transitions, provided by the user.
 * @param transitions_size Amount of provided transitions.
 * @param state_listeners Pointer to an array of state_listeners, provided by the user.
 * @param user_ctx Common context that will be passed into all handlers
 * @return `true` on success, `false` on failure.
 *
 * @note Provide NULL into transitions to forgo the handler functionality for this state machine.
 */
bool sm_init(sm_t *sm, uint8_t initial_state, sm_transition_t *transitions, size_t transitions_size,
             sm_state_listener_t *state_listeners, size_t state_listeners_size, void *restrict user_ctx);

/**
 * @brief Send an event to a provided state machine.
 *
 * @param sm Pointer to the state machine.
 * @param event Transpired event.
 * @param guard_ctx Context to be provided into the guard clause.
 * @param on_transition_ctx Context to be provided into the on_transition function.
 * @return `true` on success, `false` on failure.
 */
bool send_event(sm_t *sm, uint8_t event, const void *event_data);

/**
 * @brief Get a state the machine is currently in.
 *
 * @param sm Pointer to the state machine.
 *
 * @return Current state.
 */
uint8_t get_state(sm_t *sm);