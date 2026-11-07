/*
 * eeprom.c
 *
 *  Created on: 21 окт. 2026 г.
 *      Author: VirtWin10
 */


#include "eeprom.h"
#include "string.h"

#define EEPROM_MAGIC           0x31594C52UL /* "RLY1" */
#define EEPROM_FORMAT_VERSION  1U

#define EEPROM_ADDR_MAGIC      0x0000U
#define EEPROM_ADDR_FORMAT     0x0004U
#define EEPROM_ADDR_FW         0x0005U
#define EEPROM_ADDR_FACTORY    0x0015U
#define EEPROM_ADDR_CHANNELS   0x0019U
#define EEPROM_ADDR_COUNTERS   0x001BU
#define EEPROM_COUNTER_BYTES   (RELAY_COUNT  * 4U)
#define EEPROM_ADDR_CRC        (EEPROM_ADDR_COUNTERS + EEPROM_COUNTER_BYTES)
#define EEPROM_RECORD_SIZE     (EEPROM_ADDR_CRC + 2U)
#define EEPROM_CRC_SIZE        2U
#define EEPROM_WRITE_TIMEOUT 100
#define EEPROM_READY_TRIALS     20U
#define EEPROM_I2C_TIMEOUT 100


Deviciinfo_t device_info = {
	.firmware_version = FRIMWARE_VERSION,
	.factory_number = 1001,
	.relay_count = RELAY_COUNT
};

uint8_t eeprom_buffer[EEPROM_RECORD_SIZE];

void PutU16(uint8_t *p, uint16_t value) {
	p[0] = (uint8_t)value;
    p[1] = (uint8_t)(value >> 8);
}

uint16_t GetU16(const uint8_t *p) {
    return (uint16_t)p[0] | ((uint16_t)p[1] << 8);
}

void PutU32(uint8_t *p, uint32_t value) {
    p[0] = (uint8_t)value;
    p[1] = (uint8_t)(value >> 8);
    p[2] = (uint8_t)(value >> 16);
    p[3] = (uint8_t)(value >> 24);
}

uint32_t GetU32(const uint8_t *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

uint16_t EEPROM_CRC16(const uint8_t *data, uint16_t length) {
    uint16_t crc = 0xFFFFU;
    for (uint16_t i = 0; i < length; i++) {
        crc ^= data[i];
        for (uint8_t bit = 0; bit < 8U; bit++) {
            if (crc & 1U)
                crc = (crc >> 1) ^ 0xA001U;
            else
                crc  >>= 1;
        }
    }
    return crc;
}



HAL_StatusTypeDef EEPROM_GetI2CAddress(uint16_t address,uint16_t *device_address, uint8_t *memory_offset) {
	if ((device_address == NULL) || (memory_offset == NULL))
		return HAL_ERROR;

	if (address >= EEPROM_SIZE_BYTES) {
		return HAL_ERROR;
	}

	uint8_t block = (uint8_t) ((address >> 8) & 0x07U);
	*device_address = (uint16_t) (AT24Cxx_ADR | ((uint16_t) block << 1));
	*memory_offset = (uint8_t) (address & 0x00FFU);
	return HAL_OK;
}




HAL_StatusTypeDef EEPROM_ReadBytes(uint16_t address, uint8_t *data,uint16_t length) {

	if ((data == NULL) || ((uint32_t) address + length > EEPROM_SIZE_BYTES))
		return HAL_ERROR;

	while (length > 0U) {
		uint16_t device_address;
		uint8_t memory_offset;
		HAL_StatusTypeDef status = EEPROM_GetI2CAddress(address,&device_address, &memory_offset);

		if (status != HAL_OK)
			return status;

		/* Never allow one read to cross a 256-byte AT24C16C address block. */
		uint16_t chunk = (uint16_t) (256U - memory_offset);

		if (chunk > length)
			chunk = length;

		status = HAL_I2C_Mem_Read(AT24Cxx_I2C, device_address, memory_offset,I2C_MEMADD_SIZE_8BIT, data, chunk,EEPROM_I2C_TIMEOUT);

		if (status != HAL_OK)
			return status;

		address = (uint16_t) (address + chunk);
		data += chunk;
		length = (uint16_t) (length - chunk);
	}
	return HAL_OK;
}

static HAL_StatusTypeDef EEPROM_WriteBytes(uint16_t address,const uint8_t *data, uint16_t length) {

	if ((data == NULL) || ((uint32_t) address + length > EEPROM_SIZE_BYTES))
		return HAL_ERROR;

	while (length > 0U) {
		uint16_t device_address;
		uint8_t memory_offset;
		HAL_StatusTypeDef status = EEPROM_GetI2CAddress(address,&device_address, &memory_offset);

		if (status != HAL_OK)
			return status;

		/* AT24C16C writes must not cross a 16-byte page or 256-byte block. */
		uint16_t page_remaining = (uint16_t) (EEPROM_PAGE_SIZE - (memory_offset % EEPROM_PAGE_SIZE));
		uint16_t block_remaining = (uint16_t) (256U - memory_offset);
		uint16_t chunk = length;

		if (chunk > page_remaining)
			chunk = page_remaining;

		if (chunk > block_remaining)
			chunk = block_remaining;

		status = HAL_I2C_Mem_Write(AT24Cxx_I2C, device_address, memory_offset,I2C_MEMADD_SIZE_8BIT, (uint8_t*) data, chunk,	EEPROM_I2C_TIMEOUT);

		if (status != HAL_OK)
			return status;

		status = HAL_I2C_IsDeviceReady(AT24Cxx_I2C, device_address,	EEPROM_READY_TRIALS,EEPROM_I2C_TIMEOUT);

		if (status != HAL_OK)
			return status;

		address = (uint16_t) (address + chunk);
		data += chunk;
		length = (uint16_t) (length - chunk);
	}
	return HAL_OK;
}

void EEPROM_BuildRecord(void) {
    memset(eeprom_buffer, 0, sizeof(eeprom_buffer));

    PutU32(&eeprom_buffer[EEPROM_ADDR_MAGIC], EEPROM_MAGIC);
    eeprom_buffer[EEPROM_ADDR_FORMAT] = EEPROM_FORMAT_VERSION;

    memcpy(&eeprom_buffer[EEPROM_ADDR_FW],device_info.firmware_version,EEPROM_FW_VERSION_LEN);
    eeprom_buffer[EEPROM_ADDR_FW + EEPROM_FW_VERSION_LEN - 1U] = '\0';

    PutU32(&eeprom_buffer[EEPROM_ADDR_FACTORY],device_info.factory_number);

    PutU16(&eeprom_buffer[EEPROM_ADDR_CHANNELS],device_info.relay_count);

    for (uint16_t i = 0; i < RELAY_COUNT; i++) {
        PutU32(&eeprom_buffer[EEPROM_ADDR_COUNTERS + i * 4U],relay_count[i]);
    }

    uint16_t crc = EEPROM_CRC16(eeprom_buffer,EEPROM_ADDR_CRC);

    PutU16(&eeprom_buffer[EEPROM_ADDR_CRC], crc);
}


HAL_StatusTypeDef EEPROM_ReadRecord(void) {

    HAL_StatusTypeDef status = EEPROM_ReadBytes(0,eeprom_buffer,EEPROM_RECORD_SIZE);

    if (status != HAL_OK)
        return status;

    if (GetU32(&eeprom_buffer[EEPROM_ADDR_MAGIC]) != EEPROM_MAGIC)
        return HAL_ERROR;

    if (eeprom_buffer[EEPROM_ADDR_FORMAT] != EEPROM_FORMAT_VERSION)
        return HAL_ERROR;

    uint16_t stored_crc = GetU16(&eeprom_buffer[EEPROM_ADDR_CRC]);

    uint16_t calculated_crc = EEPROM_CRC16(eeprom_buffer, EEPROM_ADDR_CRC);

    if (stored_crc != calculated_crc)
        return HAL_ERROR;

    return HAL_OK;
}

static void EEPROM_ApplyRecord(void) {
    memcpy(device_info.firmware_version,&eeprom_buffer[EEPROM_ADDR_FW],EEPROM_FW_VERSION_LEN);

    device_info.firmware_version[EEPROM_FW_VERSION_LEN - 1U] = '\0';

    device_info.factory_number = GetU32(&eeprom_buffer[EEPROM_ADDR_FACTORY]);

    device_info.relay_count = GetU16(&eeprom_buffer[EEPROM_ADDR_CHANNELS]);

    for (uint16_t i = 0; i < RELAY_COUNT; i++)
        relay_count[i] = GetU32(&eeprom_buffer[EEPROM_ADDR_COUNTERS + i * 4U]);
}

HAL_StatusTypeDef EEPROM_Init(void) {

	HAL_StatusTypeDef status = HAL_I2C_IsDeviceReady(AT24Cxx_I2C,AT24Cxx_ADR,3U,EEPROM_WRITE_TIMEOUT);
    return status;
}

HAL_StatusTypeDef EEPROM_LoadAll(void)
{
    HAL_StatusTypeDef status = EEPROM_ReadRecord();

    if (status != HAL_OK){
        memset(relay_count, 0, sizeof(relay_count));
        device_info.factory_number = 0U;
        device_info.relay_count = RELAY_COUNT;

        return status;
    }

    EEPROM_ApplyRecord();

    return HAL_OK;
}

HAL_StatusTypeDef EEPROM_SaveAll(void) {
    EEPROM_BuildRecord();
    return EEPROM_WriteBytes(0U,eeprom_buffer,EEPROM_RECORD_SIZE);
}

HAL_StatusTypeDef EEPROM_LoadDeviceInfo(void) {

    HAL_StatusTypeDef status = EEPROM_ReadRecord();
    if (status != HAL_OK)
        return status;
    EEPROM_ApplyRecord();
    return HAL_OK;
}

HAL_StatusTypeDef EEPROM_SaveDeviceInfo(void) {

    if (EEPROM_ReadRecord() == HAL_OK){
        for (uint16_t i = 0; i < RELAY_COUNT; i++)
            relay_count[i] = GetU32(&eeprom_buffer[EEPROM_ADDR_COUNTERS + i * 4U]);
    }

    EEPROM_BuildRecord();
    return EEPROM_WriteBytes(0U,eeprom_buffer,EEPROM_RECORD_SIZE);
}

HAL_StatusTypeDef EEPROM_LoadCounters(void) {
    HAL_StatusTypeDef status = EEPROM_ReadRecord();

    if (status != HAL_OK)
        return status;

    for (uint16_t i = 0; i < RELAY_COUNT; i++)
        relay_count[i] = GetU32(&eeprom_buffer[EEPROM_ADDR_COUNTERS + i * 4U]);

    return HAL_OK;
}

HAL_StatusTypeDef EEPROM_SaveCounters(void)
{
    if (EEPROM_ReadRecord() == HAL_OK) {
        memcpy(device_info.firmware_version,&eeprom_buffer[EEPROM_ADDR_FW],EEPROM_FW_VERSION_LEN);
        device_info.firmware_version[EEPROM_FW_VERSION_LEN - 1U] = '\0';
        device_info.factory_number = GetU32(&eeprom_buffer[EEPROM_ADDR_FACTORY]);
        device_info.relay_count = GetU16(&eeprom_buffer[EEPROM_ADDR_CHANNELS]);
    }

    EEPROM_BuildRecord();

    return EEPROM_WriteBytes(0U, eeprom_buffer, EEPROM_RECORD_SIZE);
}

HAL_StatusTypeDef EEPROM_ReadCounters(uint8_t start,uint8_t count,uint32_t *destination) {

    if (destination == NULL || count == 0U || start >= RELAY_COUNT || ((uint16_t)start + count) > RELAY_COUNT)
        return HAL_ERROR;

    HAL_StatusTypeDef status = EEPROM_ReadRecord();

    if (status != HAL_OK)
        return status;

    for (uint16_t i = 0; i < count; i++)
        destination[i] = GetU32(&eeprom_buffer[EEPROM_ADDR_COUNTERS + ((uint16_t)start + i) * 4U]);

    return HAL_OK;
}

