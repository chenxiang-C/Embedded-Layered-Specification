#include "loop_buffer.h"
#include "container_of.h"
#include "osal_critical.h"

static uint16_t loop_buffer_read(struct loop_base *base,
                                 uint8_t *data,
                                 uint16_t size);
static uint16_t loop_buffer_write(struct loop_base *base,
                                  const uint8_t *data,
                                  uint16_t size);

static const struct loop_ops loop_buffer_ops = {
    .read = loop_buffer_read,
    .write = loop_buffer_write
};

static uint16_t loop_buffer_next_index(const struct loop_buffer *buffer,
                                       uint16_t index)
{
    index++;
    if (index >= buffer->size) {
        index = 0U;
    }

    return index;
}

static uint16_t loop_buffer_write(struct loop_base *base,
                                  const uint8_t *data,
                                  uint16_t size)
{
    struct loop_buffer *buffer = NULL;
    uint16_t written = 0U;

    if (base == NULL || data == NULL || size == 0U) {
        return 0U;
    }

    buffer = container_of(base, struct loop_buffer, base);
    if (buffer->buffer == NULL || buffer->size < 2U) {
        return 0U;
    }

    while (written < size) {
        uint16_t next = loop_buffer_next_index(buffer, buffer->head);

        if (next == buffer->tail) {
            break;
        }

        buffer->buffer[buffer->head] = data[written];
        buffer->head = next;
        written++;
    }

    return written;
}

static uint16_t loop_buffer_read(struct loop_base *base,
                                 uint8_t *data,
                                 uint16_t size)
{
    struct loop_buffer *buffer = NULL;
    uint16_t read = 0U;

    if (base == NULL || data == NULL || size == 0U) {
        return 0U;
    }

    buffer = container_of(base, struct loop_buffer, base);
    if (buffer->buffer == NULL || buffer->size < 2U) {
        return 0U;
    }

    osal_critical_enter_task();
    while ((read < size) && (buffer->tail != buffer->head)) {
        data[read] = buffer->buffer[buffer->tail];
        buffer->tail = loop_buffer_next_index(buffer, buffer->tail);
        read++;
    }
    osal_critical_exit_task();

    return read;
}

void loop_buffer_init(struct loop_buffer *buffer,
                      const char *name,
                      uint8_t *buf,
                      uint16_t size)
{
    if (buffer == NULL || name == NULL || buf == NULL || size < 2U) {
        return;
    }

    loop_base_init(&buffer->base, name, &loop_buffer_ops);
    buffer->buffer = buf;
    buffer->size = size;
    buffer->head = 0;
    buffer->tail = 0;
}
