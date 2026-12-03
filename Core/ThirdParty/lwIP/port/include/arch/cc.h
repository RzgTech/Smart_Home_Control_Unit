
#ifndef LWIP_ARCH_CC_H
#define LWIP_ARCH_CC_H

#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <errno.h>

/* STM32F446RE: ARM Cortex-M4 is little-endian */
#ifndef BYTE_ORDER
#define BYTE_ORDER LITTLE_ENDIAN
#endif

/* GCC structure packing */
#define PACK_STRUCT_BEGIN
#define PACK_STRUCT_END
#define PACK_STRUCT_STRUCT __attribute__((packed))
#define PACK_STRUCT_FIELD(x) x

/* lwIP diagnostics */
#define LWIP_PLATFORM_DIAG(x) \
    do { printf x; } while (0)

/* Fatal lwIP assertion */
#define LWIP_PLATFORM_ASSERT(message)                 \
    do {                                              \
        printf("lwIP assertion: %s, %s:%d\n",         \
               message, __FILE__, __LINE__);          \
        while (1)                                     \
        {                                             \
        }                                             \
    } while (0)

#endif /* LWIP_ARCH_CC_H */
