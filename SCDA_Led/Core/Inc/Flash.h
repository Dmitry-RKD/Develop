/*
 * Flash.h
 *
 *  Created on: 16 июл. 2026 г.
 *      Author: VirtWin10
 */

#ifndef INC_FLASH_H_
#define INC_FLASH_H_

#include "Config.h"

uint32_t SettingsCRC (_NetSettings *cfg);

_NetSettings *SettingsFindLast (void);

HAL_StatusTypeDef Settings_Save (_NetSettings *cfg);

HAL_StatusTypeDef Settings_Load (_NetSettings *cfg);

HAL_StatusTypeDef Settings_Check (_NetSettings *cfg);

#endif /* INC_FLASH_H_ */
