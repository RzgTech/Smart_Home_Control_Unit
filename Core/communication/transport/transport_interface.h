#ifndef TRANSPORT_INTERFACE_H
#define TRANSPORT_INTERFACE_H

#include <stdint.h>
#include "FreeRTOS.h"

#define TRANSPORT_UART     "UART"
#define TRANSPORT_SPI      "SPI"
#define TRANSPORT_USB      "USB"

typedef enum
{
    COMMUNICATION_OK,
    COMMUNICATION_ERROR,
    COMMUNICATION_TIMEOUT
} communication_status_t;

// This structure defines the interface for a transport layer, which includes function pointers for receiving and sending data.
typedef struct 
{
    const char *name;
    communication_status_t (*receive)(uint8_t *data, TickType_t timeout);
    communication_status_t (*send)(const uint8_t *data, uint16_t length, TickType_t timeout);
}transport_interface_t;

#endif
