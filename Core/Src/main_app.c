/*
 * main_app.c
 *
 *  Created on: Jul 12, 2026
 *      Author: Vahid
 */


#include "main_app.h"
#include "system_config.h"
#include "system_mode.h"
#include "fan.h"
#include "authentication.h"
#include "light_relay.h"
#include "alarm_light.h"
#include "logger.h"
#include "adc.h"
#include "queue.h"


#define LOW_POWER_MODE TRUE

extern UART_HandleTypeDef huart2;
extern UART_HandleTypeDef huart4;
extern uint8_t system_mode;
extern cli_t cli;
stm_esp_uart_t stm_esp_uart = {
		.count = 0,
		.overflow = FALSE
};
QueueHandle_t logQueue; 
QueueHandle_t sensorQueue;
QueueHandle_t rx_uartQueue;
QueueHandle_t stm_esp_uartQueue;
void sensor_task(void *pvParameters);
void control_task(void *pvParameters);
void cli_task(void *pvParameters);
void logger_task(void *pvParameters);
void stm_esp_uart_test_task(void *pvParameters);

int main(void)
{

	rx_uartQueue = xQueueCreate(DATA_BUFFER_SIZE, sizeof(uint8_t));
    sensorQueue = xQueueCreate(10, sizeof(SensorData_t));
	logQueue = xQueueCreate(LOG_QUEUE_LENGTH, LOG_MESSAGE_MAX_LEN);
	stm_esp_uartQueue = xQueueCreate(STM_ESP_QUE_LENGTH, sizeof(uint8_t));

    if (rx_uartQueue == NULL || sensorQueue == NULL || logQueue == NULL || stm_esp_uartQueue == NULL)
    {
        Error_handler();
    }
	system_Init();
	
	if (xTaskCreate(
		welcome_task, 
		"welcome_task", 
		512, 
		NULL, 
		tskIDLE_PRIORITY + 1, 
		NULL) != pdPASS)
	{
		Error_handler();
	}

	if (xTaskCreate(
        sensor_task,
        "Sensor",
        512,
        NULL,
        1,
        NULL
    ) != pdPASS)
	{
		Error_handler();
	}

	if (xTaskCreate(
		control_task,
		"Control",
		512,
		NULL,
		2,
		NULL
	) != pdPASS)
	{
		Error_handler();
	}

	if (xTaskCreate(
		cli_task,
		"CLI",
		512,
		NULL,
		1,
		NULL
	) != pdPASS)
	{
		Error_handler();
	}

	if (xTaskCreate(
		logger_task,
		"Logger",
		512,
		NULL,
		2,
		NULL
	) != pdPASS)
	{
		Error_handler();
	}

	if (xTaskCreate(
		stm_esp_uart_test_task,
		"STM-ESP UART Test",
		512,
		NULL,
		1,
		NULL
	) != pdPASS)
	{
		Error_handler();
	}

	vTaskStartScheduler();
	
	while(1);

	return 0;
}

void test_task(void *pvParameters)
{
	while(1)
	{
		printmsg("Test task running...\r\n");
		vTaskDelay(pdMS_TO_TICKS(1000)); // Delay for 1 second
	}
}

void welcome_task(void)
{
	printmsg("Control Home Unit\r\n");
	printmsg("To enable manual mode type: manual\r\n");
	printmsg("> ");

	vTaskDelete(NULL);
}

void sensor_task(void *pvParameters)
{
    TickType_t last_temp_sample = xTaskGetTickCount();
    TickType_t last_light_sample = xTaskGetTickCount();

    const TickType_t temp_period = pdMS_TO_TICKS(1000);
    const TickType_t light_period = pdMS_TO_TICKS(1000);

    while (1)
    {
		if (system_mode != AUTOMATIC)
		{
			vTaskDelay(pdMS_TO_TICKS(100));

			last_temp_sample = xTaskGetTickCount();
			last_light_sample = xTaskGetTickCount();

			continue;
		}
        // Temperature sampling
        if ((xTaskGetTickCount() - last_temp_sample) >= temp_period)
        {
            float temperature = ADC_Convert_To_Temperature();

            SensorData_t message;

			message.type = SENSOR_TEMPERATURE;
			message.data.temperature = temperature;

			xQueueSend(sensorQueue, &message, portMAX_DELAY);

            last_temp_sample += temp_period;
        }

        // Light sampling
        if ((xTaskGetTickCount() - last_light_sample) >= light_period)
        {
            uint16_t light_value = ADC_Convert_To_Light();

            SensorData_t message;

			message.type = SENSOR_LIGHT;
			message.data.light_value = light_value;

			xQueueSend(sensorQueue, &message, portMAX_DELAY);

            last_light_sample += light_period;
        }

        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

void control_task(void *pvParameters)
{
    SensorData_t received_data;

    while (1)
    {
        if (xQueueReceive(sensorQueue,
                          &received_data,
                          portMAX_DELAY) == pdPASS)
        {
			if (system_mode != AUTOMATIC)
            {
                continue;
            }
            switch (received_data.type)
            {
                case SENSOR_TEMPERATURE:
                    fan_control_auto(
                        (uint16_t)received_data.data.temperature
                    );

                    alarm_light_control_auto(
                        (uint16_t)received_data.data.temperature
                    );

                    break;

                case SENSOR_LIGHT:
                    light_relay_control_auto(
                        received_data.data.light_value
                    );

                    break;

                default:
                    break;
            }
        }
    }
}

void cli_task(void *pvParameters)
{
	uint8_t received_byte;
	while(1)
	{
		if (xQueueReceive(rx_uartQueue,
                          &received_byte,
                          portMAX_DELAY) == pdPASS)
		{
			if (cli.overflow)
			{
				if (received_byte == '\r')
				{
					cli.overflow = FALSE;
					cli.count = 0;
					memset(cli.data_buffer, 0, DATA_BUFFER_SIZE);

					log_error("Input too long!");
					printmsg("#: ");
				}

				continue;  // Discard the byte and continue to the next iteration
			}

			if (cli.count < DATA_BUFFER_SIZE - 1)  //check for buffer overflow
			{
				cli.data_buffer[cli.count++] = received_byte;
				if (received_byte == '\r')
				{
					for (int i = 0; i < DATA_BUFFER_SIZE; i++)
					{
						if (cli.data_buffer[i] == '\r' || cli.data_buffer[i] == '\n')
						{
							cli.data_buffer[i] = '\0';
							break;
						}
						if (cli.data_buffer[i] == '\0')
						{
							break;
						}
					}
					if (cli.user_auth_stat == USER_AUTHENTICATED)
					{
						command_parser(cli.data_buffer);
						printmsg("#: ");
					}
					
					else
					{
						if(authentication(&cli) == USER_AUTHENTICATED)
						{
							log_info("\rAuthentication successful");
							printmsg("#: ");
						}
					}

					//log_info("received uart message: %s\n", cli.data_buffer);

					cli.count = 0;
					memset(cli.data_buffer, 0, DATA_BUFFER_SIZE);
				}
			}

			else
			{
				// Buffer is full, start discarding until Enter
				cli.overflow = TRUE;
			}
		}
	}
}

void logger_task(void *pvParameters)
{
	while(1)
	{
		char log_message[LOG_MESSAGE_MAX_LEN];
		if (xQueueReceive(logQueue, log_message, portMAX_DELAY) == pdPASS)
		{
			HAL_UART_Transmit(&huart2, (uint8_t *)log_message, strlen(log_message), HAL_MAX_DELAY);
		}
	}

}

void stm_esp_uart_test_task(void *pvParameters)
{
	uint8_t esp_received_byte;
	while(1)
	{
		if (xQueueReceive(stm_esp_uartQueue, &esp_received_byte, portMAX_DELAY) == pdPASS)
		{
			if (stm_esp_uart.overflow)
			{
				if (esp_received_byte == '\n')
				{
					stm_esp_uart.overflow = FALSE;
					stm_esp_uart.count = 0;
					memset(stm_esp_uart.data_buffer, 0, STM_ESP_MESSAGE_MAX_LEN);

					log_error("Input too long!");
				}

				continue;  // Discard the byte and continue to the next iteration
			}

			if (esp_received_byte == '\n')
			{
				static uint32_t message_count = 0;

				message_count++;

				log_info("ESP32 message received: %lu", message_count);

				stm_esp_uart.data_buffer[stm_esp_uart.count] = '\0';
				log_info("Received from ESP32: %s",
					 stm_esp_uart.data_buffer);
				stm_esp_uart.count = 0;
				memset(stm_esp_uart.data_buffer, 0, STM_ESP_MESSAGE_MAX_LEN);
				char* response = "Message received by STM32\r\n";
				HAL_UART_Transmit(&huart4, (uint8_t *)response, strlen(response), HAL_MAX_DELAY);
			}

			else if (stm_esp_uart.count < STM_ESP_MESSAGE_MAX_LEN - 1)  //check for buffer overflow
			{
				stm_esp_uart.data_buffer[stm_esp_uart.count++] = esp_received_byte;
			}

			else
			{
				// Buffer is full, start discarding until Enter
				stm_esp_uart.overflow = TRUE;
			}
		}

	}
}
