#ifndef __CONTAINER_OF_H
#define __CONTAINER_OF_H

#include <stddef.h>

#define container_of(ptr, type, member) \
    ((type *)((char *)(ptr) - offsetof(type, member)))

#endif /* __CONTAINER_OF_H */
