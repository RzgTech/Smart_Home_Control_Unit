#include "uartX.h"
#include "main_app.h"
#include "logger.h"


extern UART_HandleTypeDef huart4;
extern QueueHandle_t uartXQueue;
uartX_t uartX_data_st = {
		.count = 0,
		.overflow = FALSE
};

communication_status_t uartX_receive(uint8_t *data, TickType_t timeout)
{
	if (data == NULL)
	{
		log_error("UARTX receive error: NULL pointer");
		return COMMUNICATION_ERROR;
	}
	if (xQueueReceive(uartXQueue, data, timeout) == pdPASS)
	{
		return COMMUNICATION_OK;
	}
	return COMMUNICATION_TIMEOUT; // Return COMMUNICATION_TIMEOUT if no data is received within the timeout
}

communication_status_t uartX_send(const uint8_t *data, uint16_t length, TickType_t timeout)
{
	if (HAL_UART_Transmit(&huart4, data, length, timeout) != HAL_OK)
	{
		log_error("UARTX send error: %s", COMMUNICATION_ERROR);
		return COMMUNICATION_ERROR;
	}
	return COMMUNICATION_OK;
}

