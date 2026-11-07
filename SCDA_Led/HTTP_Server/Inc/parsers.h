/*
 * parsers.h
 *
 *  Created on: 20 июн. 2026 г.
 *      Author: Dmitrii
 */

#ifndef INC_PARSERS_H_
#define INC_PARSERS_H_

#include "main.h"
#include "ws2812.h"
#include "stdio.h"
#include "stdlib.h"
#include "wizchip_conf.h"
#include "wizchip_port.h"
#include "Flash.h"

HAL_StatusTypeDef parser_net_settings(uint8_t * uri, uint8_t * buf, uint16_t * len, _NetSettings *cfg, wiz_NetInfo* info);
uint8_t parser_setting_cgi(uint8_t* buf,uint16_t* len, wiz_NetInfo* info, _NetSettings *cfg);
void url_decode(char *str);

#endif /* INC_PARSERS_H_ */
