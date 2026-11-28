#include "safe_state_machine.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define ASSERT_NOT_NULL_OR(p, ...)                                                                                             \
    do {                                                                                                                       \
        if ((p) == NULL) {                                                                                                     \
            __VA_ARGS__                                                                                                        \
        }                                                                                                                      \
    } while (0)

static inline void run_if_not_null(ssm_handler_fn handler, void *user_ctx, const void *event_data) {
    ASSERT_NOT_NULL_OR(handler, return;);
    handler(user_ctx, event_data);
}

bool ssm_init(ssm_t *sm, uint8_t initial_state, ssm_transition_t *transitions, size_t transitions_size,
             ssm_state_listener_t *state_listeners, size_t state_listeners_size, void *restrict user_ctx) {
    ASSERT_NOT_NULL_OR(sm, return false;);
    ASSERT_NOT_NULL_OR(transitions, return false;);

    *sm = (ssm_t){.current_state = initial_state,
                 .transitions = transitions,
                 .transitions_size = transitions_size,
                 .state_listeners = state_listeners,
                 .state_listeners_size = state_listeners_size,
                 .user_ctx = user_ctx};

    return true;
}

// returns a listener, assigned to the provided state. NULL on error.
static inline ssm_state_listener_t get_listener(ssm_t *sm, uint8_t state) {
    ASSERT_NOT_NULL_OR(sm->state_listeners, return (ssm_state_listener_t){0};);

    for (size_t i = 0; i < sm->state_listeners_size; ++i)
        if (sm->state_listeners[i].state == state)
            return sm->state_listeners[i];

    return (ssm_state_listener_t){0};
}

bool ssm_send_event(ssm_t *sm, uint8_t event, const void *event_data) {
    ASSERT_NOT_NULL_OR(sm, return false;);
    for (size_t i = 0; i < sm->transitions_size; ++i) {
        ssm_transition_t transition = sm->transitions[i];
        /* This is the wrong transition if:
            1. It is from a wrong state;
            2. It is triggered by a different event;
            3. Guard clause doesn't let it through.
        */
        if (transition.state_from != sm->current_state)
            continue;
        if (transition.triggering_event != event)
            continue;
        if (transition.guard_transition != NULL && !transition.guard_transition(sm->user_ctx, event_data))
            continue;

        // Run the handlers
        ssm_handler_fn exit_h = get_listener(sm, transition.state_from).on_exit;
        run_if_not_null(exit_h, sm->user_ctx, event_data);

        ssm_handler_fn transition_h = transition.on_transition;
        run_if_not_null(transition_h, sm->user_ctx, event_data);

        sm->current_state = transition.state_to;

        ssm_handler_fn entry_h = get_listener(sm, transition.state_to).on_entry;
        run_if_not_null(entry_h, sm->user_ctx, event_data);

        return true;
    }
    return false;
}

uint8_t ssm_get_state(ssm_t *sm) {
    return sm->current_state;
}