/*
 * Config.h
 *
 *  Created on: Jul 14, 2026
 *      Author: VirtWin10
 */

#ifndef INC_CONFIG_H_
#define INC_CONFIG_H_

#include "main.h"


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



#endif /* INC_CONFIG_H_ */
