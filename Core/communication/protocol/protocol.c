#include "protocol.h"

static bufferX_t bufferX = {
    .overflow = FALSE,
    .count = 0,
    .data_buffer = {0}
};


messageX_ConstructionStatus_t messageX_construction(uint8_t dataByte)
{
    if (bufferX.overflow)
    {
        if (dataByte == '\n')
        {
            bufferX.overflow = FALSE;
            bufferX.count = 0;
            memset(bufferX.data_buffer, 0, MESSAGEX_MAX_LEN);

            log_error("Input too long!");
        }
        return MESSAGEX_OVERFLOW;
    }

    if (dataByte == '\n')
    {
        bufferX.data_buffer[bufferX.count] = '\0';
        log_info("Received from ESP32: %s",
                bufferX.data_buffer);
        bufferX.count = 0;
        //memset(bufferX.data_buffer, 0, MESSAGEX_MAX_LEN);  //removing this line saves execution time and memory, since the buffer will be overwritten with new data anyway.
        return MESSAGEX_COMPLETE;
    }

    else if (bufferX.count < MESSAGEX_MAX_LEN - 1)  //check for buffer overflow, MESSAGEX_MAX_LEN - 1 reserves space for the null terminator.
    {
        bufferX.data_buffer[bufferX.count++] = dataByte;
        return MESSAGEX_INCOMPLETE;
    }

    else
    {
        // Buffer is full, start discarding until Enter
        bufferX.overflow = TRUE;
        return MESSAGEX_OVERFLOW;
    }
}
