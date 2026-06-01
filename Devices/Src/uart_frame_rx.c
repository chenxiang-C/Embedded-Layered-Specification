#include "uart_frame_rx.h"
#include "platform_uart.h"

#include <stddef.h>

static void uart_frame_rx_on_uart_rx(void *ctx, void *user_ctx);

static void uart_frame_rx_on_uart_rx(void *ctx, void *user_ctx)
{
    struct uart_frame_rx *rx = (struct uart_frame_rx *)user_ctx;

    if ((rx == NULL) || (ctx != rx->uart_ctx)) {
        return;
    }

    (void)loop_base_write(&rx->loop.base, &rx->rx_byte, 1U);
    uart_frame_rx_start(rx);
}

void uart_frame_rx_init(struct uart_frame_rx *rx,
                        const char *name,
                        void *uart_ctx,
                        uint8_t *buffer,
                        uint16_t buffer_size)
{
    if ((rx == NULL) || (name == NULL) || (uart_ctx == NULL) ||
        (buffer == NULL) || (buffer_size < 2U)) {
        return;
    }

    loop_buffer_init(&rx->loop, name, buffer, buffer_size);
    rx->uart_ctx = uart_ctx;
    rx->rx_byte = 0U;

    platform_uart_register_rx_callback(rx->uart_ctx,
                                       uart_frame_rx_on_uart_rx,
                                       rx);
}

void uart_frame_rx_start(struct uart_frame_rx *rx)
{
    if ((rx == NULL) || (rx->uart_ctx == NULL)) {
        return;
    }

    platform_uart_rx_it(rx->uart_ctx, &rx->rx_byte, 1U);
}

struct loop_base *uart_frame_rx_get_loop(struct uart_frame_rx *rx)
{
    if (rx == NULL) {
        return NULL;
    }

    return &rx->loop.base;
}
