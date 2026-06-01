#include "loop_base.h"
#include <stddef.h>

void loop_base_init(struct loop_base *loop,
                    const char *name,
                    const struct loop_ops *ops)
{
    if (!loop || !name || !ops) {
        return;
    }
    loop->name = name;
    loop->ops = ops;
}

const char *loop_base_get_name(const struct loop_base *loop)
{
    if (!loop) {
        return NULL;
    }
    return loop->name;
}

uint16_t loop_base_read(struct loop_base *loop, uint8_t *data, uint16_t size)
{
    if (!loop || !loop->ops || !loop->ops->read || !data || size == 0U) {
        return 0U;
    }
    return loop->ops->read(loop, data, size);
}

uint16_t loop_base_write(struct loop_base *loop,
                         const uint8_t *data,
                         uint16_t size)
{
    if (!loop || !loop->ops || !loop->ops->write || !data || size == 0U) {
        return 0U;
    }
    return loop->ops->write(loop, data, size);
}
