/*
 * RS485_protocol.h
 *
 *  Created on: 1 нояб. 2026 г.
 *      Author: Dmitry
 */

#ifndef INC_RS485_PROTOCOL_H_
#define INC_RS485_PROTOCOL_H_

#include "main.h"
#include <stdint.h>

#define RS485_TIMEOUT_MS    100

void RS485_Init(void);

HAL_StatusTypeDef RS485_Transmit(
    uint8_t *data,
    uint16_t length,
    uint32_t timeout
);

HAL_StatusTypeDef RS485_Receive(
    uint8_t *data,
    uint16_t length,
    uint32_t timeout
);

void RS485_SetTransmitMode(void);
void RS485_SetReceiveMode(void);

#endif /* INC_RS485_PROTOCOL_H_ */
