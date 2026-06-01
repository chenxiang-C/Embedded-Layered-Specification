#include "platform_uart.h"
#include "usart.h"

#include <stddef.h>

#define PLATFORM_UART_RX_CALLBACK_MAX (2U)

struct platform_uart_rx_callback_entry {
    void *ctx;
    platform_uart_rx_callback_t callback;
    void *user_ctx;
};

static struct platform_uart_rx_callback_entry
    s_rx_callbacks[PLATFORM_UART_RX_CALLBACK_MAX];

static void platform_uart_dispatch_rx_callback(UART_HandleTypeDef *huart);

void platform_uart_tx(void *ctx,
                      const uint8_t *data,
                      uint16_t size,
                      uint32_t timeout)
{
    UART_HandleTypeDef *huart = (UART_HandleTypeDef *)ctx;

    if ((huart == NULL) || (data == NULL) || (size == 0U)) {
        return;
    }

    (void)HAL_UART_Transmit(huart, data, size, timeout);
}

void platform_uart_rx(void *ctx,
                      uint8_t *data,
                      uint16_t size,
                      uint32_t timeout)
{
    UART_HandleTypeDef *huart = (UART_HandleTypeDef *)ctx;

    if ((huart == NULL) || (data == NULL) || (size == 0U)) {
        return;
    }

    (void)HAL_UART_Receive(huart, data, size, timeout);
}

void platform_uart_rx_it(void *ctx, uint8_t *data, uint16_t size)
{
    UART_HandleTypeDef *huart = (UART_HandleTypeDef *)ctx;

    if ((huart == NULL) || (data == NULL) || (size == 0U)) {
        return;
    }

    (void)HAL_UART_Receive_IT(huart, data, size);
}

void platform_uart_register_rx_callback(void *ctx,
                                        platform_uart_rx_callback_t callback,
                                        void *user_ctx)
{
    uint16_t index;
    uint16_t empty_index = PLATFORM_UART_RX_CALLBACK_MAX;

    if (ctx == NULL) {
        return;
    }

    for (index = 0U; index < PLATFORM_UART_RX_CALLBACK_MAX; index++) {
        if (s_rx_callbacks[index].ctx == ctx) {
            s_rx_callbacks[index].callback = callback;
            s_rx_callbacks[index].user_ctx = user_ctx;
            return;
        }

        if ((empty_index == PLATFORM_UART_RX_CALLBACK_MAX) &&
            (s_rx_callbacks[index].ctx == NULL)) {
            empty_index = index;
        }
    }

    if ((callback != NULL) && (empty_index < PLATFORM_UART_RX_CALLBACK_MAX)) {
        s_rx_callbacks[empty_index].ctx = ctx;
        s_rx_callbacks[empty_index].callback = callback;
        s_rx_callbacks[empty_index].user_ctx = user_ctx;
    }
}

static void platform_uart_dispatch_rx_callback(UART_HandleTypeDef *huart)
{
    uint16_t index;

    if (huart == NULL) {
        return;
    }

    for (index = 0U; index < PLATFORM_UART_RX_CALLBACK_MAX; index++) {
        if ((s_rx_callbacks[index].ctx == (void *)huart) &&
            (s_rx_callbacks[index].callback != NULL)) {
            s_rx_callbacks[index].callback(s_rx_callbacks[index].ctx,
                                           s_rx_callbacks[index].user_ctx);
        }
    }
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    platform_uart_dispatch_rx_callback(huart);
}
