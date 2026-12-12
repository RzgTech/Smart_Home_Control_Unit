/*
 * main_app.h
 *
 *  Created on: Jul 12, 2026
 *      Author: Vahid
 */

#ifndef INC_MAIN_APP_H_
#define INC_MAIN_APP_H_

#include "stm32f4xx_hal.h"
#include "logger.h"
#include <stdint.h>
#include "FreeRTOS.h"
#include "task.h"
#include <stdio.h>
#include <string.h>
#include <stdarg.h>

#define DATA_BUFFER_SIZE			100
#define STM_ESP_QUE_LENGTH			10
#define STM_ESP_MESSAGE_MAX_LEN		100

#define FALSE	0
#define TRUE	1

typedef enum
{
    EVENT_NONE = 0,
    EVENT_UART_RX,
    EVENT_UART_TX,
    EVENT_TEMP_ADC_SAMPLE,
    EVENT_LIGHT_ADC_SAMPLE,
    EVENT_FAN_CONTROL,
    EVENT_LIGHT_RELAY_CONTROL,
    EVENT_ALARM_LIGHT_CONTROL,
    EVENT_CLI
} EventType_t;

static const char *system_event_str[] =
{
    [EVENT_NONE] = "EVENT_NONE",
    [EVENT_UART_RX] = "EVENT_UART_RX",
    [EVENT_UART_TX] = "EVENT_UART_TX",
    [EVENT_TEMP_ADC_SAMPLE] = "EVENT_TEMP_ADC_SAMPLE",
    [EVENT_LIGHT_ADC_SAMPLE] = "EVENT_LIGHT_ADC_SAMPLE",
    [EVENT_FAN_CONTROL] = "EVENT_FAN_CONTROL",
    [EVENT_LIGHT_RELAY_CONTROL] = "EVENT_LIGHT_RELAY_CONTROL",
    [EVENT_ALARM_LIGHT_CONTROL] = "EVENT_ALARM_LIGHT_CONTROL",
    [EVENT_CLI] = "EVENT_CLI"

};

typedef enum
{
    SENSOR_TEMPERATURE,
    SENSOR_LIGHT
} SensorType_t;

typedef struct
{
    SensorType_t type;

    union
    {
        float temperature;
        uint16_t light_value;
    } data;

} SensorData_t;

typedef struct
{
	uint8_t overflow;
	uint8_t count;
	uint8_t data_buffer[STM_ESP_MESSAGE_MAX_LEN];
} stm_esp_uart_t;

void welcome_task(void);

#endif /* INC_MAIN_APP_H_ */
