#include "log_service.h"
#include <stdarg.h>
#include <stdio.h>

#define LOG_SERVICE_BUFFER_SIZE 256U
#define LOG_SERVICE_WRITE_TIMEOUT_MS (100U)

void log_service_print(struct log_base *log, const char *format, ...)
{
    if (!log || !format) {
        return;
    }
    char buf[LOG_SERVICE_BUFFER_SIZE];
    va_list args;
    va_start(args, format);
    int len = vsnprintf(buf, sizeof(buf), format, args);
    va_end(args);

    if (len > 0) {
        if ((size_t)len >= sizeof(buf)) {
            len = (int)(sizeof(buf) - 1U);
        }
        log_base_write(log,
                       (const uint8_t *)buf,
                       (uint16_t)len,
                       LOG_SERVICE_WRITE_TIMEOUT_MS);
    }
}
