/*
 * Session 09 — RTOS task decomposition (portable teaching pseudocode).
 * Not tied to a specific RTOS or MCU; no physical I/O is accessed.
 */
#include <stdbool.h>
#include <stdint.h>

typedef struct {
    uint16_t smoke_sample;
    uint16_t temperature_sample;
    bool sample_valid;
} sensor_message_t;

typedef struct {
    uint32_t event_id;
    uint8_t severity;
} event_message_t;

typedef void *MutexHandle_t;
typedef void *QueueHandle_t;

extern bool mutex_take(MutexHandle_t mutex, uint32_t timeout_ticks);
extern void mutex_give(MutexHandle_t mutex);
extern bool queue_receive(QueueHandle_t queue, void *item, uint32_t timeout_ticks);
extern bool queue_send(QueueHandle_t queue, const void *item, uint32_t timeout_ticks);

static MutexHandle_t log_mutex;
static QueueHandle_t sample_queue;
static QueueHandle_t event_queue;

void sampling_task(void *argument)
{
    (void)argument;
    for (;;) {
        sensor_message_t sample = { 0U, 0U, true };
        (void)queue_send(sample_queue, &sample, 10U);
    }
}

void analysis_task(void *argument)
{
    (void)argument;
    for (;;) {
        sensor_message_t sample;
        if (queue_receive(sample_queue, &sample, 10U) && sample.sample_valid) {
            event_message_t event = { 1U, 0U };
            if (sample.smoke_sample > 700U || sample.temperature_sample > 800U) {
                event.severity = 1U;
                (void)queue_send(event_queue, &event, 10U);
            }
        }
    }
}

void logging_task(void *argument)
{
    (void)argument;
    for (;;) {
        event_message_t event;
        if (queue_receive(event_queue, &event, 10U)) {
            if (mutex_take(log_mutex, 10U)) {
                /* Append event to a software log buffer. */
                (void)event;
                mutex_give(log_mutex);
            }
        }
    }
}

/*
 * Task/Thread: independently scheduled execution unit.
 * Queue: message passing between tasks.
 * Mutex: protects a shared resource.
 * Race condition: result depends on uncontrolled interleaving.
 * Deadlock: tasks wait indefinitely for resources held by each other.
 * A real RTOS port needs bounded waits, stack sizing, priorities and review.
 */
