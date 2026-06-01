#ifndef RX_ECHO_SERVICE_H
#define RX_ECHO_SERVICE_H

#include "log_base.h"
#include "loop_base.h"

#include <stdbool.h>

bool rx_echo_service_process_once(struct loop_base *rx_loop,
                                  struct log_base *log);

#endif /* RX_ECHO_SERVICE_H */
