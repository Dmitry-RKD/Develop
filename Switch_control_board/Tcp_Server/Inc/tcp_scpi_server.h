/*
 * tcp_scpi_server.h
 *
 *  Created on: Aug 10, 2026
 *      Author: VirtWin10
 */

#ifndef INC_TCP_SCPI_SERVER_H_
#define INC_TCP_SCPI_SERVER_H_

#include "main.h"
#include "stdio.h"
#include "string.h"
#include "stdlib.h"
#include "socket.h"
#include "wizchip_conf.h"
#include "wizchip_port.h"
#include "Config.h"
#include "scpi.h"
#include "scpi_cmd.h"

typedef struct{
	uint8_t rx_buf[SIZE_SCPI_BUFFER];
	char scpi_rx_buf[TCP_SIZE_RX_BUF];
	char tx_buf[TCP_SIZE_TX_BUF];
	char *ptr_tx_buf;
}_tcp;

HAL_StatusTypeDef tcp_scpi_server_init(void);
void run_tcp_scpi_server(void);

#endif /* INC_TCP_SCPI_SERVER_H_ */
