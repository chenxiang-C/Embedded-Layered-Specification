#ifndef __LOG_SERVICE_H
#define __LOG_SERVICE_H

#include <stdint.h>
#include <stddef.h>
#include "log_base.h"

void log_service_print(struct log_base *log, const char *format, ...);

#endif // !__LOG_SERVICE_H
