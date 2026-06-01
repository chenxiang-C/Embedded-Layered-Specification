#ifndef LOOP_BUFFER_H
#define LOOP_BUFFER_H

#include "loop_base.h"

struct loop_buffer {
    struct loop_base base;
    uint8_t *buffer;
    uint16_t size;
    volatile uint16_t head;
    volatile uint16_t tail;
};

void loop_buffer_init(struct loop_buffer *buffer,
                      const char *name,
                      uint8_t *buf,
                      uint16_t size);

#endif /* LOOP_BUFFER_H */
