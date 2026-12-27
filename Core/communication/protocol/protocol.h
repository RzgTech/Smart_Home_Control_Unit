#include <stdint.h>

#define MESSAGEX_MAX_LEN                      100
#define FULL_COMMUNICATION_MESSAGEX_MAX_LEN   200

#define FALSE                   0
#define TRUE                    1

typedef struct
{
	uint8_t overflow;
	uint8_t count;
	uint8_t data_buffer[MESSAGEX_MAX_LEN];
} bufferX_t;

typedef enum
{
    MESSAGEX_COMPLETE,
    MESSAGEX_INCOMPLETE,
    MESSAGEX_OVERFLOW
} messageX_ConstructionStatus_t;

messageX_ConstructionStatus_t messageX_construction(uint8_t dataByte);