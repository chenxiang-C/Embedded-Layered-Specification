#include "led_base.h"

void led_base_init(struct led_base *led,
                   const char *name,
                   const struct led_ops *ops)
{
    if (led == NULL || name == NULL || ops == NULL) {
        return;
    }
    led->name = name;
    led->ops = ops;
}

void led_base_on(struct led_base *led)
{
    if (led == NULL || led->ops == NULL || led->ops->led_on == NULL) {
        return;
    }
    led->ops->led_on(led);
}

void led_base_off(struct led_base *led)
{
    if (led == NULL || led->ops == NULL || led->ops->led_off == NULL) {
        return;
    }
    led->ops->led_off(led);
}
