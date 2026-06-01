#ifndef PLATFORM_GPIO_H
#define PLATFORM_GPIO_H

#include <stdbool.h>

#include <stdint.h>

typedef struct {
    void *port;
    uint16_t pin;
} platform_pin_t;

void platform_pin_write(platform_pin_t pin, bool level);
void platform_pin_set(platform_pin_t pin);
void platform_pin_reset(platform_pin_t pin);

#endif /* PLATFORM_GPIO_H */
