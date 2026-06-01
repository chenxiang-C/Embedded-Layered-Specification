#ifndef OSAL_TASK_H
#define OSAL_TASK_H

#include <stdint.h>

typedef void (*osal_task_entry_t)(void *argument);

typedef enum {
    OSAL_OK = 0,
    OSAL_ERROR = -1
} osal_status_t;

enum {
    OSAL_TASK_PRIORITY_LOW = 1,
    OSAL_TASK_PRIORITY_NORMAL = 2,
    OSAL_TASK_PRIORITY_HIGH = 3
};

osal_status_t osal_task_create(osal_task_entry_t entry,
                               const char *name,
                               uint16_t stack_words,
                               void *argument,
                               uint32_t priority);
void osal_task_delay_ms(uint32_t delay_ms);
void osal_interrupts_disable(void);

#endif /* OSAL_TASK_H */
