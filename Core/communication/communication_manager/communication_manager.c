#include "communication_manager.h"
#include "logger.h"

communication_status_t communication_manager_init(transport_interface_t *I_transport)
{

    if (I_transport == NULL)
    {
        log_error("communication Interface initialization error: NULL pointer");
        return COMMUNICATION_ERROR;
    }

    if (xTaskCreate(communication_manager_task, "CommunicationManagerTask", 256, I_transport, 1, NULL) != pdPASS)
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
        // UBaseType_t remaining_stack = uxTaskGetStackHighWaterMark(NULL);
        // log_info("Communication manager remaining stack: %lu", (unsigned long)remaining_stack);

        if (transport->receive(&recv_data, portMAX_DELAY) == COMMUNICATION_OK)
        {
            log_info("UARTX received byte: %d", recv_data);
            transport->send((const uint8_t *)"This is C Manager!\n", sizeof("This is C Manager!\n") - 1, portMAX_DELAY);

        }
        else
        {
            log_error("UARTX communication error: receive function returned COMMUNICATION_ERROR");
        }
    }
}
// uint8_t recv_data;
// while(1)
// {
//     communication_status_t status = I_transport->receive(&recv_data, portMAX_DELAY);
//     if (status == COMMUNICATION_ERROR)
//     {
//         log_error("UARTX communication initialization error: receive function returned COMMUNICATION_ERROR");
//         return;
//     }

//     if (status == COMMUNICATION_OK)
//     {
//         // Process the received data
//         log_info("UARTX received data: %d", recv_data);
//     }
//     else if (status == COMMUNICATION_TIMEOUT)
//     {
//         log_warning("UARTX receive timeout occurred");
//     }
// }
