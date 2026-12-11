/*
 * Config.h
 *
 *  Created on: Jul 14, 2026
 *      Author: VirtWin10
 */

#ifndef INC_CONFIG_H_
#define INC_CONFIG_H_

#include "main.h"

extern uint8_t count_for_vasiy[10];

/* ------------------------------ OM402UNI Begin-------------------------------------------------------------*/
#define OM402_TX_BUFFER_SIZE    32
#define OM402_RX_BUFFER_SIZE    64
#define OM_402UNI_ADDR 11
#define OM402_TIMEOUT          200
#define DEFAULT_TIMEOUT 100
#define OM402_MAX_RETRIES      3
#define DECIMAL_PLACES  10
#define COUNT_REPEAT 20
/* ------------------------------ OM402UNI end-------------------------------------------------------------*/

/* ------------------------------ MCP3422 Begin-------------------------------------------------------------*/
#define MCP3422_ADDRESS       (0x69U << 1)
#define MCP3422_I2C_TIMEOUT_MS   100U
#define MCP3422_CONVERSION_TIMEOUT_MS 400U
#define MEAS_CURRENT_MA 2.0f
#define MEAS_REF_VOLTAGE 2.048f
#define CFG_RDY  0x80U
#define CFG_MODE 0x10U
/* ------------------------------ MCP3422 end-------------------------------------------------------------*/

/* ------------------------------ Macros Config Begin-------------------------------------------------------------*/
#define SWITCH_ON_EXT_MEAS HAL_GPIO_WritePin(SELECT_METER_GPIO_Port, SELECT_METER_Pin,SET);
#define SWITCH_ON_INT_MEAS HAL_GPIO_WritePin(SELECT_METER_GPIO_Port, SELECT_METER_Pin,RESET);

/* ------------------------------ Macros Config end-------------------------------------------------------------*/

/* --------------------------------- Ethernet Config Begin ------------ -----------------------------*/

#define USE_DHCP  1

#define _WIZCHIP_	W5500 // Current module use

#define TCP_SERVER_SOCKET 4
#define TCP_SERVER_PORT	5025
#define TCP_SIZE_TX_BUF 512
#define TCP_SIZE_RX_BUF 512

#define STATIC_IP {192,168,7,111}
#define MAC_ADRES {0xAA,0xBB,0xCC,0xDD,0xEE,0xFF,}
#define SUBNET_MASK {255,255,255,0}
#define GATE_WAY {192,168,1,15}
#define FRAMEWORK {0,0,1}


extern SPI_HandleTypeDef hspi1;
extern UART_HandleTypeDef huart1;


#define W5500_SPI hspi1
#define MODBUS_UART		huart1
#define MAX_SLAVE_ADDR 9
#define RELAY_MAX_MASK_SIZE  9U
#define RELAY_TX_BUFFER_SIZE (2U + RELAY_MAX_MASK_SIZE + 2U)

#define RELAY_MAX_BOARDS       6U
#define RELAY_MAX_COUNT 72
#define MAX_TIMEOUT_CMD_OPEN_CLOSE 200

#define RELAY_RESULT_DATA_MAX  9U
#define RELAY_RX_BUFFER_SIZE   (7U + RELAY_RESULT_DATA_MAX)
#define RELAY_RX_TIMEOUT       100U
#define RELAY_MAX_RETRIES  3U
/* --------------------------------- Ethenet Config End------------------------------------------*/

/* --------------------------------- SCPI Config Begin------------------------------------------*/
#define SIZE_SCPI_BUFFER 1024
#define SIZE_BUFFER_ERROR 64

/* --------------------------------- SCPI Config End------------------------------------------*/

/*----------------------------------- Structurs -----------------------------------------------*/

typedef struct {
	uint32_t magic;
	uint8_t ip[4];
	uint8_t mask[4];
	uint8_t dncp;
	uint8_t reserve[3];
	uint32_t crc;
}_NetSettings;

/*------------------------------------------------------------------------------------------------*/

/* --------------------------------- FLASH Config Begin ------------ -----------------------------*/
#define SETTING_MAGIC 0x5AA55AA5
#define FLASH_SECTOR FLASH_SECTOR_7
#define FLASH_ADDR 0x08060000
#define FLASH_SIZE (128*1024)
#define RECORD_SIZE sizeof(_NetSettings)
#define MAX_RECORDS (FLASH_SIZE/RECORD_SIZE)
#define APP_ADDR 0x08000000
/* --------------------------------- FLASH Config End------------------------------------------*/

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
};

enum {
	STATUS_OK = 0,
	STATUS_BAD_CRC,
	STATUS_BAD_CMD,
	STATUS_BAD_LENGTH,
	STATUS_ERROR,
	STATUS_RX_TIMEOUT,
	STATUS_UART_ERR,
};

enum {
	STATUS_IDLE = 0,
	STATUS_SENDING,
	STATUS_RECEIVING,
	STATUS_WATING,
	STATUS_ERROR_TX = 8,
};

enum {
	DEVICE_MEAS_INT = 0,
	DEVICE_MEAS_EXT,
};

#endif /* INC_CONFIG_H_ */
