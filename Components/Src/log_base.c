#include "log_base.h"

void log_base_init(struct log_base *log,
                   const char *name,
                   const struct log_ops *ops)
{
    if (!log || !name || !ops) {
        return;
    }
    log->name = name;
    log->ops = ops;
}

const char *log_base_get_name(const struct log_base *log)
{
    if (!log) {
        return NULL;
    }
    return log->name;
}

void log_base_write(struct log_base *log,
                    const uint8_t *data,
                    uint16_t size,
                    uint32_t timeout)
{
    if (!log || !log->ops || !log->ops->write || !data || size == 0) {
        return;
    }
    log->ops->write(log, data, size, timeout);
}

void log_base_read(struct log_base *log,
                   uint8_t *data,
                   uint16_t size,
                   uint32_t timeout)
{
    if (!log || !log->ops || !log->ops->read || !data || size == 0) {
        return;
    }
    log->ops->read(log, data, size, timeout);
}
