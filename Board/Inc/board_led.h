#ifndef __BOARD_LED_H
#define __BOARD_LED_H

#include "led_base.h"

void board_led_init(void);
struct led_base *board_led_get_led1(void);

#endif
