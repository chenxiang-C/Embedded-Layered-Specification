#include "board_led.h"
#include "gpio_led.h"
#include "gpio.h"

static struct gpio_led s_led1;
static struct led_base *s_led1_base = NULL;

void board_led_init(void)
{
    const platform_pin_t led1_pin = {
        .port = GPIOC,
        .pin = GPIO_PIN_8,
    };

    gpio_led_init(&s_led1, "led1", led1_pin, true);
    s_led1_base = gpio_led_get_base(&s_led1);
}

struct led_base *board_led_get_led1(void)
{
    return s_led1_base;
}
