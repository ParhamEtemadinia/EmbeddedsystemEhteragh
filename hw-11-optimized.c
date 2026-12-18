/*
 * Session 11 — two explicit software optimizations:
 * 1) fixed-size event storage (no dynamic allocation);
 * 2) validate input once and reuse the result.
 * Educational host-side code only; no physical I/O.
 */
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define EVENT_CAPACITY 16U

typedef struct {
    bool valid;
    bool abnormal;
} sample_t;

typedef struct {
    uint32_t sequence;
    uint8_t severity;
} event_t;

typedef struct {
    event_t items[EVENT_CAPACITY];
    size_t count;
    size_t dropped;
} event_buffer_t;

static bool validate_sample(const sample_t *sample)
{
    return sample != NULL && sample->valid;
}

static void append_event(event_buffer_t *buffer, uint32_t sequence,
                         uint8_t severity)
{
    if (buffer->count < EVENT_CAPACITY) {
        buffer->items[buffer->count].sequence = sequence;
        buffer->items[buffer->count].severity = severity;
        buffer->count++;
    } else {
        /* Explicit overflow accounting; never write past the buffer. */
        buffer->dropped++;
    }
}

void process_one_sample(const sample_t *sample, event_buffer_t *events,
                        uint32_t sequence)
{
    const bool sample_is_valid = validate_sample(sample); /* once */

    if (!sample_is_valid || events == NULL) {
        return;
    }

    if (sample->abnormal) {
        append_event(events, sequence, 1U);
    }
}
