/*
 * Config.h
 *
 *  Created on: Mar 12, 2026
 *      Author: VirtWin10
 */

#ifndef INC_CONFIG_H_
#define INC_CONFIG_H_

#include "main.h"

extern SPI_HandleTypeDef hspi1;
extern I2C_HandleTypeDef hi2c1;
extern UART_HandleTypeDef huart1;

#define FRIMWARE_VERSION "1.1.2"
#define DEFAULT_FACTORY_NUMBER 0U
#define MODBUS_UART		&huart1


#define EEPROM_SIZE_BYTES       2048U
#define EEPROM_PAGE_SIZE        16U
#define EEPROM_FW_VERSION_LEN   16U
#define AT24Cxx_I2C	&hi2c1
#define AT24Cxx_ADR	0xA0U


#define DELAY_MS_74HC595 300
#define HC595_SPI	(&hspi1)

enum {
	MASK_BUFFER_SIZE = 9,
	RELAY_COUNT = 72,
};

enum {
	CMD_RESULT = 0x00,
	CMD_CLOSE,
	CMD_OPEN,
	CMD_SELF_TEST,
	CMD_TEST_RESULT,
	CMD_EEPROM_WRITE,
	CMD_EEPROM_READ,
	CMD_RESET,
	CMD_GET_STATE_RELAY,
	CMD_GET_DEVICE_INFO = 0x09,
};

enum {
	STATUS_OK = 0,
	STATUS_BAD_CRC,
	STATUS_BAD_CMD,
	STATUS_BAD_LENGTH,
	STATUS_ERROR,
	STATUS_RX_TIMEOUT,
};

#define RX_BUF_SIZE 100
#define TX_BUF_SIZE 100
#define PROTOCOL_RX_TIMEOUT_MS 30
#endif /* INC_CONFIG_H_ */
