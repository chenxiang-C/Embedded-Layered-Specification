#include "osal_critical.h"

#include "FreeRTOS.h"
#include "task.h"

void osal_critical_enter_task(void)
{
    taskENTER_CRITICAL();
}

void osal_critical_exit_task(void)
{
    taskEXIT_CRITICAL();
}
