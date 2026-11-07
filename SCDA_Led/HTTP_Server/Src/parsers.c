/*
 * parsers.c
 *
 *  Created on: 20 июн. 2026 г.
 *      Author: Dmitrii
 */


#include "parsers.h"
#include "Config.h"

uint8_t parser_setting_cgi(uint8_t* buf,uint16_t* len, wiz_NetInfo* info, _NetSettings *cfg) {
	uint8_t fw[3] = FRAMEWORK;
	uint8_t *ptr_buf = buf;
	ptr_buf += sprintf((char*) ptr_buf, "{""\"fw\":\"%d.%d.%d\",",fw[0],fw[1],fw[2]);
	ptr_buf += sprintf((char*) ptr_buf, "\"mac\":\"%02X:%02X:%02X:%02X:%02X:%02X\",",info->mac[0],info->mac[1],info->mac[2],info->mac[3],info->mac[4],info->mac[5]);
	if (info->dhcp != NETINFO_STATIC)
		ptr_buf += sprintf((char*) ptr_buf, "\"static_ip\":\"%d.%d.%d.%d\",",cfg->ip[0],cfg->ip[1],cfg->ip[2],cfg->ip[3]);
	else
		ptr_buf += sprintf((char*) ptr_buf, "\"static_ip\":\"%d.%d.%d.%d\",",info->ip[0],info->ip[1],info->ip[2],info->ip[3]);
	if (info->dhcp != NETINFO_STATIC)
		ptr_buf += sprintf((char*) ptr_buf, "\"dynamic_ip\":\"%d.%d.%d.%d\",",info->ip[0],info->ip[1],info->ip[2],info->ip[3]);
	ptr_buf += sprintf((char*) ptr_buf, "\"mask\":\"%d.%d.%d.%d\",",info->sn[0],info->sn[1],info->sn[2],info->sn[3]);
	ptr_buf += sprintf((char*) ptr_buf, "\"dhcp\":%d""}",info->dhcp-1);
	*len = strlen((char*) buf);
}

HAL_StatusTypeDef parser_net_settings(uint8_t * uri, uint8_t * buf, uint16_t * len, _NetSettings *cfg, wiz_NetInfo* info)  {
	char *apply = strstr((char*) uri, "apply=");
	char *save = strstr((char*) uri, "save=");
	char *ip = strstr((char*) uri, "ip=");
	char *mask = strstr((char*) uri, "mask=");
	char *dhcp = strstr((char*) uri, "dhcp=");
	uint8_t *ptr_buf = buf;

	if (ip) {
		ip+= 3;
		if (sscanf(ip, "%d.%d.%d.%d", &cfg->ip[0],&cfg->ip[1],&cfg->ip[2],&cfg->ip[3]) != 4)
			return HAL_ERROR;
	}
	else
		return HAL_ERROR;

	if (mask) {
		mask+= 5;
		if (sscanf(mask, "%d.%d.%d.%d", &cfg->mask[0],&cfg->mask[1],&cfg->mask[2],&cfg->mask[3]) != 4)
			return HAL_ERROR;
	}
	else
		return HAL_ERROR;

	if (dhcp) {
		dhcp+= 5;
		if (sscanf(dhcp, "%d", &cfg->dncp) != 1)
			return HAL_ERROR;
	}
	else
		return HAL_ERROR;

	if (apply) {
		if (Settings_Save(cfg) != HAL_OK)
			return HAL_ERROR;
			for (uint8_t i = 0; i < 4; i++) {
				info->ip[i] = cfg->ip[i];
				info->sn[i] = cfg->mask[i];
			}
			info->dhcp = cfg->dncp;
			if (W5500_Init() != HAL_OK)
				Error_Handler();
		ptr_buf += sprintf((char*) ptr_buf, "\"Apply OK\"");
		*len = strlen((char*) buf);
	}
	else if (save) {
		if (Settings_Save(cfg) != HAL_OK) {
			ptr_buf += sprintf((char*) ptr_buf, "\"Save OK\"");
			*len = strlen((char*) buf);
			return HAL_ERROR;
		}
	}
	return HAL_OK;
}



void url_decode(char *str)
{
    char *src = str;
    char *dst = str;

    while(*src)
    {
        if(src[0]=='%' &&
           src[1]=='2' &&
           (src[2]=='C' || src[2]=='c'))
        {
            *dst++=',';
            src+=3;
        }
        else
        {
            *dst++=*src++;
        }
    }

    *dst=0;
}
