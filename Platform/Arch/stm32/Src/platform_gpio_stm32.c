#include "platform_gpio.h"
#include "gpio.h"

#include <stddef.h>

void platform_pin_write(platform_pin_t pin, bool level)
{
    GPIO_PinState state = GPIO_PIN_RESET;

    if (pin.port == NULL) {
        return;
    }

    if (level) {
        state = GPIO_PIN_SET;
    }

    HAL_GPIO_WritePin((GPIO_TypeDef *)pin.port, pin.pin, state);
}

void platform_pin_set(platform_pin_t pin)
{
    platform_pin_write(pin, true);
}

void platform_pin_reset(platform_pin_t pin)
{
    platform_pin_write(pin, false);
}
