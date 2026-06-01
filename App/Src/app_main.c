#include "app_main.h"
#include "app_heartbeat.h"
#include "board_log.h"
#include "board_led.h"
#include "board_loop.h"
#include "osal_task.h"

static void app_handle_task_create_error(void);

static void app_handle_task_create_error(void)
{
    osal_interrupts_disable();
    for (;;) {
    }
}

void app_init(void)
{
	board_log_init();
	board_led_init();
	board_loop_init();

	if (osal_task_create(app_heartbeat_task,
                         "heartbeat",
                         128,
                         NULL,
                         OSAL_TASK_PRIORITY_LOW) != OSAL_OK)
	{
			app_handle_task_create_error();
	}

	if (osal_task_create(app_log_task,
                         "log",
                         256,
                         NULL,
                         OSAL_TASK_PRIORITY_LOW) != OSAL_OK)
	{
			app_handle_task_create_error();
	}
	
	if (osal_task_create(app_data_analysis_task,
                         "data_analysis",
                         256,
                         NULL,
                         OSAL_TASK_PRIORITY_LOW) != OSAL_OK)
	{
			app_handle_task_create_error();
	}
}
