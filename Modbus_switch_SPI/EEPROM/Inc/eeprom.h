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
    char firmware_version[EEPROM_FW_VERSION_LEN];
    uint32_t factory_number;
    uint16_t relay_count;
} Deviciinfo_t;

typedef enum {
    EEPROM_STATE_NOT_LOADED = 0, // Данные не загрежены
    EEPROM_STATE_READY, // Запись корректна
    EEPROM_STATE_EMPTY, // Пустая область записи EEPROM
    EEPROM_STATE_INVALID, // Некорректный формат или CRC
    EEPROM_STATE_IO_ERROR // Ошибка
} EEPROM_State_t;

extern Deviciinfo_t device_info;
extern uint32_t relay_count[RELAY_COUNT];

HAL_StatusTypeDef EEPROM_Init(void);
EEPROM_State_t EEPROM_GetState(void);
EEPROM_State_t EEPROM_GetDeviceInfo(Deviciinfo_t *info);

HAL_StatusTypeDef EEPROM_SaveAll(void);
HAL_StatusTypeDef EEPROM_LoadAll (void);

HAL_StatusTypeDef EEPROM_LoadDeviceinfo(void);
HAL_StatusTypeDef EEPROM_SaveDeviceinfo(void);

HAL_StatusTypeDef EEPROM_LoadCounters(void);
HAL_StatusTypeDef EEPROM_SaveCounters(void);

HAL_StatusTypeDef EEPROM_ReadCounters(uint8_t start,uint8_t count,uint32_t *destination);

#define EEPROM_LoadDeviceinfo EEPROM_LoadDeviceInfo
#define EEPROM_SaveDeviceinfo EEPROM_SaveDeviceInfo

#endif /* INC_EEPROM_H_ */
