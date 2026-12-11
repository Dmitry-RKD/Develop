/*
 * eeprom.h
 *
 *  Created on: 21 окт. 2026 г.
 *      Author: VirtWin10
 */

#ifndef INC_EEPROM_H_
#define INC_EEPROM_H_

#include "main.h"
#include "Config.h"
#include <stdint.h>

typedef struct {
	char *firmware_version;
	uint32_t factory_number;
	uint16_t relay_count ;
}Deviciinfo_t;

extern Deviciinfo_t device_info;
extern uint8_t relay_count[RELAY_COUNT];

HAL_StatusTypeDef EEPROM_Init(void);

HAL_StatusTypeDef EEPROM_SaveAll(void);
HAL_StatusTypeDef EEPROM_LoadAll (void);

HAL_StatusTypeDef EEPROM_LoadDeviceinfo(void);
HAL_StatusTypeDef EEPROM_SaveDeviceinfo(void);

HAL_StatusTypeDef EEPROM_LoadCounters(void);
HAL_StatusTypeDef EEPROM_SaveCounters(void);

HAL_StatusTypeDef EEPROM_ReadCounters(uint8_t start,uint8_t count,uint32_t *destination);

#endif /* INC_EEPROM_H_ */
