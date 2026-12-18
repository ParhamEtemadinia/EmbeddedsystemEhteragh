/*
 * Session 08 — Interrupt / ISR teaching example.
 * Host-side pseudocode only: no real interrupt vector or hardware I/O.
 */
#include <stdbool.h>
#include <stdint.h>

typedef struct {
    volatile bool sample_ready;
    volatile bool sensor_error;
    volatile uint32_t interrupt_events;
} interrupt_flags_t;

static interrupt_flags_t flags;

/* Keep a conceptual ISR short; defer analysis to normal execution context. */
void simulated_sensor_isr(bool input_valid)
{
    flags.interrupt_events++;
    if (!input_valid) {
        flags.sensor_error = true;
    } else {
        flags.sample_ready = true;
    }
}

void process_deferred_events(void)
{
    if (flags.sensor_error) {
        flags.sensor_error = false;
        /* Record a software fault event. */
    }
    if (flags.sample_ready) {
        flags.sample_ready = false;
        /* Evaluate a prepared sample outside ISR context. */
    }
}

/*
 * Polling repeatedly checks a condition.
 * Interrupt-driven design reacts to an event.
 * Interrupt latency is the time from event assertion to ISR execution.
 * Priority and masking can affect latency.
 * Shared data requires a deliberate synchronization strategy.
 */
