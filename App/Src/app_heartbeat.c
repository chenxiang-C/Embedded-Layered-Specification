#include "app_heartbeat.h"
#include "led_base.h"
#include "log_service.h"
#include "rx_echo_service.h"
#include "board_log.h"
#include "board_led.h"
#include "board_loop.h"
#include "osal_task.h"

#define APP_HEARTBEAT_PERIOD_MS (500U)
#define APP_LOG_PERIOD_MS       (2000U)
#define APP_DATA_POLL_PERIOD_MS (10U)


void app_heartbeat_task(void *argument)
{
    (void)argument;

    for (;;)
    {
        led_base_on(board_led_get_led1());
        osal_task_delay_ms(APP_HEARTBEAT_PERIOD_MS);
        led_base_off(board_led_get_led1());
        osal_task_delay_ms(APP_HEARTBEAT_PERIOD_MS);
    }
}

void app_log_task(void *argument)
{
    (void)argument;

    for (;;)
    {
        log_service_print(board_log_get_uart(), "Hello, FreeRTOS!\r\n");
        osal_task_delay_ms(APP_LOG_PERIOD_MS);
    }
}

void app_data_analysis_task(void *argument)
{
	(void)argument;

    for (;;)
    {
        if (!rx_echo_service_process_once(board_loop_get_uart_loop(),
                                          board_log_get_uart())) {
            osal_task_delay_ms(APP_DATA_POLL_PERIOD_MS);
        }
    }
}	
