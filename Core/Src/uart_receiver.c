/*
 * callbacks.c
 *
 *  Created on: Jul 15, 2026
 *      Author: Vahid
 */
#include "main_app.h"
#include "authentication.h"
#include "command_parser.h"
#include "queue.h"

void buffer_cleaner(uint8_t* buffer);
extern UART_HandleTypeDef huart2;
extern UART_HandleTypeDef huart4;
extern uint8_t recv_data;
extern uint8_t stm_esp_data;
extern QueueHandle_t rx_uartQueue;
extern QueueHandle_t stm_esp_uartQueue;
cli_t cli = {
		.count = 0,
		.overflow = FALSE,
		.user_auth_stat = USER_NOT_AUTHENTICATED
};


void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{

    if (huart->Instance == USART2)
    {
        BaseType_t xHigherPriorityTaskWoken = pdFALSE;

        uint8_t received_byte = recv_data;

        HAL_UART_Receive_IT(&huart2, &recv_data, 1);

        xQueueSendFromISR(
            rx_uartQueue,
            &received_byte,
            &xHigherPriorityTaskWoken
        );

        portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
    }

	else if (huart->Instance == UART4)
	{
		BaseType_t xHigherPriorityTaskWoken = pdFALSE;

		uint8_t received_byte = stm_esp_data;

		HAL_StatusTypeDef status = HAL_UART_Receive_IT(&huart4, &stm_esp_data, 1);
		if (status != HAL_OK)
		{
			Error_handler();
		}

		xQueueSendFromISR(
			stm_esp_uartQueue,
			&received_byte,
			&xHigherPriorityTaskWoken
		);

		portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
	}

}

void buffer_cleaner(uint8_t* buffer)
{

	for (int i = 0; i < DATA_BUFFER_SIZE; i++)
	{
		if (buffer[i] == '\r' || buffer[i] == '\n')
		{
			buffer[i] = '\0';
			break;
		}
		if (buffer[i] == '\0')
		{
			break;
		}
	}
}





