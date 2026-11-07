/*
 * Modbus.h
 *
 *  Created on: Feb 17, 2026
 *      Author: VirtWin10
 */

#ifndef INC_MODBUS_H_
#define INC_MODBUS_H_

#include "main.h"
#include "stm32f1xx_hal.h"
#include "stdint.h"
#include "Config.h"

typedef struct {

	uint8_t rx_buffer[RX_BUF_SIZE];
	uint8_t rx_len;
	uint8_t rx_expected;
	uint8_t rx_complete;
	uint8_t cmd;
	uint8_t tx_buffer[TX_BUF_SIZE];
	uint8_t tx_len;
	uint8_t opc_cmd;
	uint8_t err_cmd;
}Protocol_info_t;

void Protocol_init (void);
void Protocol_RxByte (uint8_t byte);
void Protocol_ProcessCheck(void);

void CRC16_modbus(uint8_t *buf, uint8_t len, uint8_t *CRCHigh, uint8_t *CRCLow);

#endif /* INC_MODBUS_H_ */
