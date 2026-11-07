/*
 * Protocol.h
 *
 *  Created on: 19 окт. 2026 г.
 *      Author: VirtWin10
 */

#ifndef INC_PROTOCOL_H_
#define INC_PROTOCOL_H_

#include "stm32f1xx_hal.h"
#include <stdint.h>
#include "Config.h"
#include "main.h"


typedef struct
{
	uint8_t slave_addr;
    /* Приём */
    uint8_t rx_buffer[RX_BUF_SIZE];
    volatile uint8_t rx_len;
    volatile uint8_t rx_expected;
    volatile uint8_t rx_complete;
    volatile uint8_t rx_error;

    uint8_t cmd;
    /* Передача */
    uint8_t tx_buffer[TX_BUF_SIZE];
    uint8_t tx_len;
    volatile uint8_t tx_busy;
    /* Результат последней команды */
    uint8_t last_cmd;
    uint8_t last_status;
    uint8_t result_data[TX_BUF_SIZE];
    uint8_t result_len;
} Protocol_Info_t;

extern Protocol_Info_t Info;

void Protocol_Init(void);
void Protocol_Process(void);
void Protocol_RxByte(uint8_t byte);
void RS485_StartReceive(void);
void Protocol_CheckTimeout(void);
void RS485_StartTrancive(uint8_t *data, uint8_t len);
uint8_t Protocol_GetFrameLength(uint8_t cmd);
uint16_t Protocol_CRC16(const uint8_t *data,  uint16_t len);


#endif /* INC_PROTOCOL_H_ */
