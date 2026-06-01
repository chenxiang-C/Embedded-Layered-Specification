#ifndef __GPIO_LED_H
#define __GPIO_LED_H

#include "led_base.h"
#include "platform_gpio.h"

#include <stdbool.h>

struct gpio_led
{
    struct led_base base;
    platform_pin_t pin;
    bool is_active_high;
};

void gpio_led_init(struct gpio_led *led,
                   const char *name,
                   platform_pin_t pin,
                   bool is_active_high);

struct led_base *gpio_led_get_base(struct gpio_led *led);

#endif
