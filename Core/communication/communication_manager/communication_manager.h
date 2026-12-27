#include "transport_interface.h"


communication_status_t communication_manager_init(transport_interface_t *I_uart);
void communication_manager_task(void *pvParameters);
uint8_t messageX_construction(uint8_t dataByte);


