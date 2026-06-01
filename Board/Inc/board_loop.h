#ifndef BOARD_LOOP_H
#define BOARD_LOOP_H

#include "loop_base.h"

#include <stdint.h>

void board_loop_init(void);
struct loop_base *board_loop_get_uart_loop(void);

#endif /* BOARD_LOOP_H */
