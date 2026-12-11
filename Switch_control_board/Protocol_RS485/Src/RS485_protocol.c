/*
 * RS485_protocol.c
 *
 *  Created on: 1 нояб. 2026 г.
 *      Author: Dmitry
 */

#include "RS485_protocol.h"

static inline uint8_t RelayMaster_GetMaskSize(uint8_t relay_count);

void RS485_SetTransmitMode(void) {
    HAL_GPIO_WritePin(SELECT_IO_GPIO_Port,SELECT_IO_Pin,GPIO_PIN_SET);
}

void RS485_SetReceiveMode(void) {
    HAL_GPIO_WritePin(SELECT_IO_GPIO_Port,SELECT_IO_Pin,GPIO_PIN_RESET );
}

void RS485_Init(void) {
    RS485_SetReceiveMode();
}

HAL_StatusTypeDef RS485_Transmit(uint8_t *data, uint16_t length, uint32_t timeout) {

    if (data == NULL || length == 0)
        return HAL_ERROR;

    RS485_SetTransmitMode();
    HAL_StatusTypeDef status = HAL_UART_Transmit(&MODBUS_UART, data, length, timeout);
    RS485_SetReceiveMode();
    return status;
}

HAL_StatusTypeDef RS485_Receive( uint8_t *data, uint16_t length, uint32_t timeout)
{
    if (data == NULL || length == 0)
        return HAL_ERROR;
    return HAL_UART_Receive(&MODBUS_UART,data,length,timeout);
}

uint16_t Protocol_CRC16(const uint8_t *data, uint16_t len) {
	uint16_t crc = 0xFFFF;
	for (uint16_t pos = 0; pos < len; pos++) {
		crc ^= data[pos];
		for (uint8_t i = 0; i < 8; i++) {
			if (crc & 1U)
				crc = (crc >> 1) ^ 0xA001U;
			else
				crc >>= 1;
		}
	}
	return crc;
}

HAL_StatusTypeDef RS485_Cmd_TransmitReceive(uint8_t *tx, uint16_t len, uint8_t *rx) {
	HAL_StatusTypeDef status;
	status = RS485_Transmit(tx, len, DEFAULT_TIMEOUT);
	status = RS485_Receive(rx, 3, DEFAULT_TIMEOUT);
	if (status != HAL_OK)
		return status;
	status = RS485_Receive(rx+3, rx[2]+2, DEFAULT_TIMEOUT);
	return status;
}
