#ifndef PLATFORM_UART_H
#define PLATFORM_UART_H

#include <stdint.h>

typedef void (*platform_uart_rx_callback_t)(void *ctx, void *user_ctx);

void platform_uart_tx(void *ctx,
                      const uint8_t *data,
                      uint16_t size,
                      uint32_t timeout);

void platform_uart_rx(void *ctx,
                      uint8_t *data,
                      uint16_t size,
                      uint32_t timeout);

void platform_uart_rx_it(void *ctx, uint8_t *data, uint16_t size);
void platform_uart_register_rx_callback(void *ctx,
                                        platform_uart_rx_callback_t callback,
                                        void *user_ctx);

#endif /* PLATFORM_UART_H */
