#ifndef LOOP_BASE_H
#define LOOP_BASE_H

#include <stdint.h>

struct loop_base;

typedef uint16_t (*loop_read_func)(struct loop_base *loop,
                                   uint8_t *data,
                                   uint16_t size);
typedef uint16_t (*loop_write_func)(struct loop_base *loop,
                                    const uint8_t *data,
                                    uint16_t size);

struct loop_ops {
    loop_read_func read;
    loop_write_func write;
};

struct loop_base {
    const struct loop_ops *ops;
    const char *name;
};

void loop_base_init(struct loop_base *loop,
                    const char *name,
                    const struct loop_ops *ops);
const char *loop_base_get_name(const struct loop_base *loop);
uint16_t loop_base_read(struct loop_base *loop, uint8_t *data, uint16_t size);
uint16_t loop_base_write(struct loop_base *loop,
                         const uint8_t *data,
                         uint16_t size);

#endif /* LOOP_BASE_H */
