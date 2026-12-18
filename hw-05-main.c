/*
 * Session 05 — Embedded processor / low-level execution
 * Host-side educational model only. No physical I/O is controlled.
 */
#include <stdbool.h>
#include <stdio.h>

typedef enum {
    STATE_MONITORING, STATE_SUSPECTED, STATE_ALARM, STATE_FAULT
} system_state_t;

typedef struct {
    bool valid;
    bool abnormal;
} sample_t;

typedef struct {
    system_state_t state;
    unsigned int confirmation_count;
    unsigned int event_count;
} system_t;

static void process_sample(system_t *system, sample_t sample)
{
    if (!sample.valid) {
        system->state = STATE_FAULT;
        return;
    }

    switch (system->state) {
    case STATE_MONITORING:
        if (sample.abnormal) {
            system->state = STATE_SUSPECTED;
            system->confirmation_count = 1U;
        }
        break;
    case STATE_SUSPECTED:
        if (sample.abnormal) {
            ++system->confirmation_count;
            if (system->confirmation_count >= 2U) {
                system->state = STATE_ALARM;
                ++system->event_count;
            }
        } else {
            system->confirmation_count = 0U;
            system->state = STATE_MONITORING;
        }
        break;
    case STATE_ALARM:
    case STATE_FAULT:
    default:
        break;
    }
}

static const char *state_name(system_state_t state)
{
    switch (state) {
    case STATE_MONITORING: return "MONITORING";
    case STATE_SUSPECTED: return "SUSPECTED";
    case STATE_ALARM: return "ALARM";
    case STATE_FAULT: return "FAULT";
    default: return "UNKNOWN";
    }
}

int main(void)
{
    system_t system = { STATE_MONITORING, 0U, 0U };
    const sample_t scenario[] = {
        { true, false }, { true, true }, { true, true }, { false, false }
    };
    const size_t count = sizeof scenario / sizeof scenario[0];

    for (size_t i = 0; i < count; ++i) {
        process_sample(&system, scenario[i]);
        printf("step=%zu state=%s events=%u\n",
               i + 1U, state_name(system.state), system.event_count);
    }
    return 0;
}
