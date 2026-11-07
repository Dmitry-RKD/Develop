/*
 * Config.h
 *
 *  Created on: Mar 12, 2026
 *      Author: VirtWin10
 */

#ifndef INC_CONFIG_H_
#define INC_CONFIG_H_

#define TCP_SERVER_SOCKET   0
#define TCP_SERVER_PORT	5025
#define SIZE_BUFFER_ERROR 16
#define SIZE_SCPI_BUFFER 256
#define SIZE_ETHERNET_BUFFER 1024

#include "main.h"

extern SPI_HandleTypeDef hspi1;
extern SPI_HandleTypeDef hspi2;



//#define DEBUG_INFO
#ifdef USE_DEBUG_INFO
//extern UART_HandleTypeDef huart1;
//#define LOG_UART  huart1
#endif

#define W5500_SPI hspi1

//#define USE_DHCP  1


enum {
	MASK_BUFFER_SIZE = 9,
	RELAY_COUNT = 72,
	NUMBER_SLOT = 1,
};


#define DELAY_MS_74HC595 300


#define HC595_SPI	(&hspi2)


#define CLOSE 1
#define OPEN 0


#endif /* INC_CONFIG_H_ */
