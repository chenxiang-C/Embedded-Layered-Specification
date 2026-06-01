#include "gpio_led.h"
#include "container_of.h"

static void gpio_led_on(struct led_base *base);
static void gpio_led_off(struct led_base *base);

static const struct led_ops gpio_led_ops = {
    .led_on = gpio_led_on,
    .led_off = gpio_led_off
};

static void gpio_led_on(struct led_base *base)
{
    struct gpio_led *led = NULL;

    if (base == NULL) {
        return;
    }

    led = container_of(base, struct gpio_led, base);
    if (led->is_active_high) {
        platform_pin_set(led->pin);
    } else {
        platform_pin_reset(led->pin);
    }
}

static void gpio_led_off(struct led_base *base)
{
    struct gpio_led *led = NULL;

    if (base == NULL) {
        return;
    }

    led = container_of(base, struct gpio_led, base);
    if (led->is_active_high) {
        platform_pin_reset(led->pin);
    } else {
        platform_pin_set(led->pin);
    }
}

void gpio_led_init(struct gpio_led *led,
                   const char *name,
                   platform_pin_t pin,
                   bool is_active_high)
{
    if ((led == NULL) || (name == NULL) || (pin.port == NULL)) {
        return;
    }

    led_base_init(&led->base, name, &gpio_led_ops);
    led->pin = pin;
    led->is_active_high = is_active_high;
}

struct led_base *gpio_led_get_base(struct gpio_led *led)
{
    if (led == NULL) {
        return NULL;
    }

    return &led->base;
}
