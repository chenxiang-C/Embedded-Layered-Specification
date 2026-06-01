#include "osal_task.h"

#include "FreeRTOS.h"
#include "task.h"

osal_status_t osal_task_create(osal_task_entry_t entry,
                               const char *name,
                               uint16_t stack_words,
                               void *argument,
                               uint32_t priority)
{
    BaseType_t result;

    if ((entry == NULL) || (name == NULL) || (stack_words == 0U)) {
        return OSAL_ERROR;
    }

    result = xTaskCreate(entry,
                         name,
                         stack_words,
                         argument,
                         tskIDLE_PRIORITY + priority,
                         NULL);
    if (result != pdPASS) {
        return OSAL_ERROR;
    }

    return OSAL_OK;
}

void osal_task_delay_ms(uint32_t delay_ms)
{
    vTaskDelay(pdMS_TO_TICKS(delay_ms));
}

void osal_interrupts_disable(void)
{
    taskDISABLE_INTERRUPTS();
}
