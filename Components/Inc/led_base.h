#ifndef __LED_BASE_H
#define __LED_BASE_H

#include <stdint.h>
#include <stddef.h>

struct led_base;
typedef void (*led_on_func)(struct led_base *led);
typedef void (*led_off_func)(struct led_base *led);

struct led_ops {
    led_on_func led_on;
    led_off_func led_off;
};

struct led_base {
    const struct led_ops *ops;
    const char *name;
    uint16_t level;
};

void led_base_init(struct led_base *led,
                   const char *name,
                   const struct led_ops *ops);
void led_base_on(struct led_base *led);
void led_base_off(struct led_base *led);

#endif
