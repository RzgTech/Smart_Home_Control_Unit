#include <stdint.h>
#include "FreeRTOS.h"
#include "transport_interface.h"

#define UARTX_QUEUE_LENGTH			10
#define UARTX_MESSAGE_MAX_LEN		100

typedef struct
{
	uint8_t overflow;
	uint8_t count;
	uint8_t data_buffer[UARTX_MESSAGE_MAX_LEN];
} uartX_t;

communication_status_t uartX_receive(uint8_t *data, TickType_t timeout);
communication_status_t uartX_send(const uint8_t *data, uint16_t length, TickType_t timeout);