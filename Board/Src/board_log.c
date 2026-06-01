#include "board_log.h"
#include "uart_log.h"
#include "usart.h"

static struct uart_log s_uart_log_device;
static struct log_base *s_uart_log = NULL;

void board_log_init(void)
{
    uart_log_init(&s_uart_log_device, "uart1_log", (void *)&huart1);
    s_uart_log = uart_log_get_base(&s_uart_log_device);
}

struct log_base *board_log_get_uart(void)
{
    return s_uart_log;
}
