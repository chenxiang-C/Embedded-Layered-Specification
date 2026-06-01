#include "uart_log.h"
#include "container_of.h"
#include "platform_uart.h"

static void uart_log_write(struct log_base *uart_log,
                           const uint8_t *data,
                           uint16_t size,
                           uint32_t timeout);

static const struct log_ops uart_log_ops = {
    .write = uart_log_write,
};

static void uart_log_write(struct log_base *uart_log,
                           const uint8_t *data,
                           uint16_t size,
                           uint32_t timeout)
{
    struct uart_log *log = NULL;

    if ((uart_log == NULL) || (data == NULL) || (size == 0U)) {
        return;
    }

    log = container_of(uart_log, struct uart_log, base);
    if (log->uart_ctx == NULL) {
        return;
    }

    platform_uart_tx(log->uart_ctx, data, size, timeout);
}

void uart_log_init(struct uart_log *log, const char *name, void *ctx)
{
    if ((log == NULL) || (name == NULL) || (ctx == NULL)) {
        return;
    }

    log_base_init(&log->base, name, &uart_log_ops);
    log->uart_ctx = ctx;
}

struct log_base *uart_log_get_base(struct uart_log *log)
{
    if (log == NULL) {
        return NULL;
    }

    return &log->base;
}
