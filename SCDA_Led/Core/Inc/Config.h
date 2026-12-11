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

//#define DEBUG_INFO 1
//#define DEBUG_INFO_TCP 1
//#define _HTTPSERVER_DEBUG_
#define USE_DHCP  1

#define _WIZCHIP_	W5500 // Current module use
#define LOGIN_USER "admin"
#define LOGIN_PASS "scda5"
#define HTTP_MAX_SOCK 1
#define HTTP_SOCK_LIST {0}
#define HTTP_SIZE_TX_BUF 2048
#define HTTP_SIZE_RX_BUF 2048

#define TCP_SERVER_SOCKET 4
#define TCP_SERVER_PORT	5025
#define TCP_SIZE_TX_BUF 1024
#define TCP_SIZE_RX_BUF 1024

#define STATIC_IP {192,168,1,193}
#define MAC_ADRES {0x00,0x00,0x11,0xEE,0xEE,0xFF,}
#define SUBNET_MASK {255,255,255,0}
#define GATE_WAY {192,168,1,15}
#define FRAMEWORK {0,0,1}


extern SPI_HandleTypeDef hspi2;
extern UART_HandleTypeDef huart2;


#define W5500_SPI hspi2
#define MODBUS_UART		huart2


/* --------------------------------- Ethenet Config End------------------------------------------*/

/* --------------------------------- SCPI Config Begin------------------------------------------*/
#define SIZE_SCPI_BUFFER 1024
#define SIZE_BUFFER_ERROR 64


/* --------------------------------- SCPI Config End------------------------------------------*/

/* --------------------------------- WS2812 Config Begin ------------------------------------------*/
extern TIM_HandleTypeDef htim1;
extern DMA_HandleTypeDef hdma_tim1_ch2;
#define TIM_WS2812 htim1
#define CH_WS2812 hdma_tim1_ch2
#define TIM_CH_WS2812 TIM_CHANNEL_2

#define FLASH_TEMP 3
#define BitIsSet(reg, bit) ((reg & (1<<bit)) != 0)

#define DELAY_LEN 48 /* для иницилизации WS2812 задержка 60 мкс */

#define SOCKET_COUNT 54
#define LEDS_GRUP 3
#define ARRAY_LEN (SOCKET_COUNT*24*LEDS_GRUP + DELAY_LEN+1)

#define HIGH 65 /*  лог 1 */
#define LOW 26 /*  лог 0 */



/* --------------------------------- WS2812 Config End ------------------------------------------*/

/* --------------------------------- MUX_CD40__ Config Begin------------------------------------------*/

#define MUX1_LINE_COUNT 5
#define MUX2_LINE_COUNT 11
#define COUNT_CHECK_SOCKET SOCKET_COUNT

/* --------------------------------- MUX_CD40__ Config End------------------------------------------*/


/*----------------------------------- Structurs -----------------------------------------------*/

typedef struct  {
	uint8_t R;
	uint8_t G;
	uint8_t B;
	uint8_t status;
	uint8_t state_close;
	uint8_t state_check;
}_State_led;

typedef struct {
	uint8_t SEQ[SOCKET_COUNT];
	uint8_t mode[2];  /* 1-индекс определяет режим работы, 2 - Динамический режим */
	uint8_t count_SEQ;
	uint8_t current_led;
	uint8_t status[3]; /* 1 - Стутус для collor_led_on, 2 - Статус для collor_led_off, 3 - Статус для collor_err */
	uint8_t ready;
	uint8_t flag_tst; /* флаг Self-test */
	uint8_t flag_err; /* флаг сигнализирующий об ошибке подключения */
	uint32_t collor_led_on;
	uint32_t collor_led_off;
	uint32_t collor_err;
}_State_mode;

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


/* --------------------------------- SCPI Begin ------------ -----------------------------*/

enum {
	STATUS_LED_OFF = 0,
	STATUS_LED_ON,
	STATUS_LED_FLASH,
	STATUS_LED_FLASH_CLOSE,
	STATUS_LED_FLASH_ERR,
	COUNT_STATUS_LED = 2,
};

enum {
	SOCKET_OPEN = 0,
	SOCKET_CLOSE,
	SOCKET_CHECK,
	SOCKET_COMPLETE,
};

enum {
	SEQUENCE_MOD = 0,
	SINGLE_MOD,
	MULTI_MOD,
	SELF_MOD,
	COUNT_MODE,
	FINISH_MODE = 0,
	WORKING_MODE =1,
	MODE_DEFAULT = 0,

};

enum {
	LIGHT_MOD  = 1,
	FLASH_MODE ,
	COUNT_LIGHT,

	STATUS_DEFAULT = 0,
};

enum {
	STATE_OFF = 0,
	STATE_ON,
	COUNT_STATE,
	STATE_DEFAULT = 0,
};

enum {
	STATE_READY_STOPE = 0,
	STATE_READY_WORK,
	STATE_READY,
	DEFAULT_STATE_READY = 0,
};

enum {
	DEFAULT_COLLOR_ON  = 0x0000FF00,
	DEFAULT_COLLOR_ERR = 0x00FF0000,
	DEFAULT_COLLOR_OFF = 0x000000FF,
};
/* --------------------------------- SCPI End------------------------------------------*/


#endif /* INC_CONFIG_H_ */
