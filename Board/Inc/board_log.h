#ifndef __BOARD_LOG_H
#define __BOARD_LOG_H

#include "log_base.h"

void board_log_init(void);
struct log_base *board_log_get_uart(void);

#endif
