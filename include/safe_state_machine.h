/**
 * @file safe_state_machine.h
 * @brief Event-driven state machine abstraction.
 *
 * @note This implementation of the state machine takes O(n+m) for handling an event if there are n transitions and m state
 * listeners. See `state_machine.h` for a more efficient version with a more common implementation.
 */

#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef void (*ssm_handler_fn)(void *ctx, const void *event_data);
// Returns `true` if the condition of the transition passes
typedef bool (*ssm_guard_fn)(void *ctx, const void *event_data);

typedef struct {
    uint8_t state;
    ssm_handler_fn on_entry;
    ssm_handler_fn on_exit;
} ssm_state_listener_t;

typedef struct {
    uint8_t state_from;
    uint8_t state_to;
    uint8_t triggering_event;
    ssm_handler_fn on_transition;
    ssm_guard_fn guard_transition; // should return `true` when the condition of the transition passes
} ssm_transition_t;

typedef struct {
    uint8_t current_state;                 // current state the machine is in
    ssm_transition_t *transitions;         // list of transitions
    size_t transitions_size;               // amount of transitions
    ssm_state_listener_t *state_listeners; // list of state state_listeners
    size_t state_listeners_size;           // amount of listeners
    void *user_ctx;                        // persistent context, owned by the user
} ssm_t;

/**
 * @brief Initializes a new state machine.
 *
 * @param sm Pointer to a provided memory, into which the created state machine will be initialized.
 * @param initial_state Initial state of the machine.
 * @param transitions Pointer to an array of transitions, provided by the user.
 * @param transitions_size Amount of provided transitions.
 * @param state_listeners Pointer to an array of state_listeners, provided by the user.
 * @param state_listeners_size Amount of provided listeners.
 * @param user_ctx Common context that will used by all handlers.
 *
 * @return `true` on success, `false` on failure.
 *
 * @note Provide NULL into transitions to forgo the handler functionality for this state machine.
 */
bool ssm_init(ssm_t *sm, uint8_t initial_state, ssm_transition_t *transitions, size_t transitions_size,
              ssm_state_listener_t *state_listeners, size_t state_listeners_size, void *restrict user_ctx);

/**
 * @brief Send an event to a provided state machine.
 *
 * @param sm Pointer to the state machine.
 * @param event Transpired event.
 * @param event_data Context, specific to this particular event. Will be passed to the handlers.
 *
 * @return `true` on success, `false` on failure.
 */
bool ssm_send_event(ssm_t *sm, uint8_t event, const void *event_data);

/**
 * @brief Get a state the machine is currently in.
 *
 * @param sm Pointer to the state machine.
 *
 * @return Current state.
 */
uint8_t ssm_get_state(ssm_t *sm);