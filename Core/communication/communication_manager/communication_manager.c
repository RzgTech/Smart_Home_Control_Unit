#include "communication_manager.h"
#include "logger.h"
#include "protocol.h"

communication_status_t communication_manager_init(transport_interface_t *I_transport)
{

    if (I_transport == NULL)
    {
        log_error("communication Interface initialization error: NULL pointer");
        return COMMUNICATION_ERROR;
    }

    if (xTaskCreate(communication_manager_task, "CommunicationManagerTask", 512, I_transport, 1, NULL) != pdPASS)
    {
        log_error("Failed to create CommunicationManagerTask");
        return COMMUNICATION_ERROR;
    }

    return COMMUNICATION_OK;
}

void communication_manager_task(void *pvParameters)
{
    uint8_t recv_data;
    transport_interface_t *transport = (transport_interface_t *)pvParameters;
    while (1)
    {

        if (transport->receive(&recv_data, portMAX_DELAY) == COMMUNICATION_OK)
        {
            //log_info("UARTX received byte: %d", recv_data);
            if (messageX_construction(recv_data) == MESSAGEX_COMPLETE)
            {
                transport->send((const uint8_t *)"This is C Manager!\n", sizeof("This is C Manager!\n") - 1, portMAX_DELAY);
                // UBaseType_t remaining_stack = uxTaskGetStackHighWaterMark(NULL);
                // log_info("Communication manager remaining stack: %lu", (unsigned long)remaining_stack);
            }
        }
        else
        {
            log_error("UARTX communication error: receive function returned COMMUNICATION_ERROR");
        }
    }
}