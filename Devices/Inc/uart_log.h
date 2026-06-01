#ifndef __UART_LOG_H
#define __UART_LOG_H

#include "log_base.h"

struct uart_log {
    struct log_base base;
    void *uart_ctx;
};

void uart_log_init(struct uart_log *log, const char *name, void *ctx);
struct log_base *uart_log_get_base(struct uart_log *log);

#endif
