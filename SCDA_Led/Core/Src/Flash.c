/*
 * Flash.c
 *
 *  Created on: 16 июл. 2026 г.
 *      Author: VirtWin10
 */

#include "Flash.h"

uint32_t SettingsCRC (_NetSettings *cfg) {
	uint8_t *p = (uint8_t*) cfg;
	uint32_t crc = 0;

	for (uint32_t i = 0; i < sizeof(_NetSettings)-sizeof(uint32_t); i++)
		crc += p[i];
	return crc;
}


_NetSettings *SettingsFindLast (void) {
	_NetSettings *rec = (_NetSettings *) FLASH_ADDR;
	_NetSettings *last = NULL;
	for (uint32_t i = 0; i < MAX_RECORDS; i++) {
		if (rec[i].magic != SETTING_MAGIC)
			break;
		if (rec[i].crc != SettingsCRC(&rec[i]))
			break;
		last = &rec[i];
	}
	return last;
}


HAL_StatusTypeDef Settings_Save (_NetSettings *cfg) {

	HAL_StatusTypeDef status;
	_NetSettings *last = SettingsFindLast();
	uint32_t address;

	cfg -> magic = SETTING_MAGIC;
	cfg -> crc = SettingsCRC(cfg);

	if (last == NULL)
		address = FLASH_ADDR;
	else
		address = (uint32_t)last+RECORD_SIZE;

	if (address + RECORD_SIZE > FLASH_ADDR + FLASH_SIZE) {
		HAL_FLASH_Unlock();
		FLASH_Erase_Sector(FLASH_SECTOR, FLASH_VOLTAGE_RANGE_3);
		address = FLASH_ADDR;
	}
	else {
		if (*(uint32_t*)address != 0xFFFFFFFF)
			return HAL_ERROR;
		HAL_FLASH_Unlock();
	}

	uint32_t *src = (uint32_t*)cfg;

	for (uint32_t i = 0; i < RECORD_SIZE/4;i++) {

		status = HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, address+i*4, src[i]);
		if (status != HAL_OK) {
			HAL_FLASH_Lock();
			return status;
		}
	}
	HAL_FLASH_Lock();
	return HAL_OK;
}

HAL_StatusTypeDef Settings_Load (_NetSettings *cfg) {
	_NetSettings *rec = SettingsFindLast();

	if (rec == NULL)
		return HAL_ERROR;

	if (Settings_Check(rec) != HAL_OK)
		return HAL_ERROR;

	*cfg = *rec;
	return HAL_OK;
}

HAL_StatusTypeDef Settings_Check (_NetSettings *cfg) {

	if (cfg->magic != SETTING_MAGIC)
		return HAL_ERROR;

	uint32_t crc = SettingsCRC(cfg);

	if (crc != cfg->crc)
		return HAL_ERROR;

	return HAL_OK;
}
