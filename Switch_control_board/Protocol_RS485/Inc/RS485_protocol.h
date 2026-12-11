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
#include "Config.h"
#include "protocol.h"

#define RS485_TIMEOUT_MS    100

void RS485_Init(void);

HAL_StatusTypeDef RS485_Transmit(uint8_t *data, uint16_t length,uint32_t timeout);

HAL_StatusTypeDef RS485_Receive(uint8_t *data, uint16_t length, uint32_t timeout);

uint16_t Protocol_CRC16(const uint8_t *data, uint16_t len);

void RS485_SetTransmitMode(void);
void RS485_SetReceiveMode(void);

void RS485_Master_Start(void);
void RS485_Naster_Process(void);
void RS485_Master_OnTxComplete (void);
void RS485_Master_OnResult(uint8_t addres, uint8_t result);
void RS485_Master_MaskClear(void);
uint8_t RS485_Master_IsBusy(void);

HAL_StatusTypeDef Protocol_SendCommand(uint8_t address,uint8_t command,uint8_t *data,uint8_t data_len);
HAL_StatusTypeDef Protocol_SendResultRequest(uint8_t address);
HAL_StatusTypeDef RS485_Cmd_TransmitReceive(uint8_t *tx, uint16_t len, uint8_t *rx);

#endif /* INC_RS485_PROTOCOL_H_ */
