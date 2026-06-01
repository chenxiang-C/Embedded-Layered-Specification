#ifndef __LOG_BASE_H
#define __LOG_BASE_H

#include <stdint.h>
#include <stddef.h>

struct log_base;

typedef void (*log_writ_func_t)(struct log_base *base,
                                const uint8_t *data,
                                uint16_t size,
                                uint32_t timeout);
typedef void (*log_read_func_t)(struct log_base *base,
                                uint8_t *data,
                                uint16_t size,
                                uint32_t timeout);

struct log_ops {
    log_writ_func_t write;
    log_read_func_t read;
};

struct log_base {
    const struct log_ops *ops;
    const char *name;
};

void log_base_init(struct log_base *log,
                   const char *name,
                   const struct log_ops *ops);
const char *log_base_get_name(const struct log_base *log);
void log_base_write(struct log_base *log,
                    const uint8_t *data,
                    uint16_t size,
                    uint32_t timeout);
void log_base_read(struct log_base *log,
                   uint8_t *data,
                   uint16_t size,
                   uint32_t timeout);

#endif // !__LOG_BASE_H
