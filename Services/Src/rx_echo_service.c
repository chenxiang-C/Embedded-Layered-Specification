#include "rx_echo_service.h"
#include "log_service.h"

bool rx_echo_service_process_once(struct loop_base *rx_loop,
                                  struct log_base *log)
{
    uint8_t data = 0U;

    if ((rx_loop == NULL) || (log == NULL)) {
        return false;
    }

    if (loop_base_read(rx_loop, &data, 1U) == 0U) {
        return false;
    }

    log_service_print(log, "Received data: %c\r\n", data);
    return true;
}
