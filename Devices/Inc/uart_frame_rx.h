#ifndef UART_FRAME_RX_H
#define UART_FRAME_RX_H

#include "loop_buffer.h"

#include <stdint.h>

struct uart_frame_rx {
    struct loop_buffer loop;
    void *uart_ctx;
    uint8_t rx_byte;
};

void uart_frame_rx_init(struct uart_frame_rx *rx,
                        const char *name,
                        void *uart_ctx,
                        uint8_t *buffer,
                        uint16_t buffer_size);
void uart_frame_rx_start(struct uart_frame_rx *rx);
struct loop_base *uart_frame_rx_get_loop(struct uart_frame_rx *rx);

#endif /* UART_FRAME_RX_H */
