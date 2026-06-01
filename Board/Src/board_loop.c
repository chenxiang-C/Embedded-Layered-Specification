#include "board_loop.h"
#include "uart_frame_rx.h"
#include "usart.h"

#define BOARD_LOOP_UART_BUFFER_SIZE (256U)

static uint8_t s_uart_buffer[BOARD_LOOP_UART_BUFFER_SIZE];
static struct uart_frame_rx s_uart_rx;
static struct loop_base *s_uart_loop = NULL;

void board_loop_init(void)
{
    uart_frame_rx_init(&s_uart_rx,
                       "uart1_rx",
                       (void *)&huart1,
                       s_uart_buffer,
                       sizeof(s_uart_buffer));
    s_uart_loop = uart_frame_rx_get_loop(&s_uart_rx);
    uart_frame_rx_start(&s_uart_rx);
}

struct loop_base *board_loop_get_uart_loop(void)
{
    return s_uart_loop;
}
