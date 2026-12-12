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
#define EEPROM_READY_TRIALS     20U
#define EEPROM_I2C_TIMEOUT 100

_Static_assert(sizeof(FRIMWARE_VERSION) <= EEPROM_FW_VERSION_LEN, "Firmware version too long");
_Static_assert(EEPROM_RECORD_SIZE <= EEPROM_SIZE_BYTES, "EEPROM record too large");

Deviciinfo_t device_info = {
    .firmware_version = FRIMWARE_VERSION,
    .factory_number = DEFAULT_FACTORY_NUMBER,
    .relay_count = RELAY_COUNT
};

uint8_t eeprom_buffer[EEPROM_RECORD_SIZE];
static EEPROM_State_t eeprom_state = EEPROM_STATE_NOT_LOADED;

static uint8_t counters_loaded = 0U;
static uint8_t initial_record_empty = 0U;

EEPROM_State_t EEPROM_GetState(void) {
    return eeprom_state;
}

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

	if (address >= EEPROM_SIZE_BYTES)
		return HAL_ERROR;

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

static void EEPROM_PutDeviceInfo(void) {
    memcpy(&eeprom_buffer[EEPROM_ADDR_FW], device_info.firmware_version,
           EEPROM_FW_VERSION_LEN);
    eeprom_buffer[EEPROM_ADDR_FW + EEPROM_FW_VERSION_LEN - 1U] = '\0';
    PutU32(&eeprom_buffer[EEPROM_ADDR_FACTORY], device_info.factory_number);
    PutU16(&eeprom_buffer[EEPROM_ADDR_CHANNELS], device_info.relay_count);
}

static void EEPROM_PutCounters(void) {
    for (uint16_t i = 0; i < RELAY_COUNT; i++)
        PutU32(&eeprom_buffer[EEPROM_ADDR_COUNTERS + i * 4U], relay_count[i]);
}

static void EEPROM_BuildRecord(void) {
    memset(eeprom_buffer, 0, sizeof(eeprom_buffer));
    PutU32(&eeprom_buffer[EEPROM_ADDR_MAGIC], EEPROM_MAGIC);
    eeprom_buffer[EEPROM_ADDR_FORMAT] = EEPROM_FORMAT_VERSION;
    EEPROM_PutDeviceInfo();
    EEPROM_PutCounters();
}


static HAL_StatusTypeDef EEPROM_ReadRecord(void) {
    HAL_StatusTypeDef status = EEPROM_ReadBytes(0U, eeprom_buffer, EEPROM_RECORD_SIZE);
    if (status != HAL_OK) {
        eeprom_state = EEPROM_STATE_IO_ERROR;
        return status;
    }
    uint16_t i = 0;
    while (i < EEPROM_RECORD_SIZE && eeprom_buffer[i] == 0xFFU)
        i++;
    if (i == EEPROM_RECORD_SIZE) {
        eeprom_state = EEPROM_STATE_EMPTY;
        return HAL_ERROR;
    }
    if (GetU32(&eeprom_buffer[EEPROM_ADDR_MAGIC]) != EEPROM_MAGIC ||
        eeprom_buffer[EEPROM_ADDR_FORMAT] != EEPROM_FORMAT_VERSION ||
        GetU16(&eeprom_buffer[EEPROM_ADDR_CHANNELS]) != RELAY_COUNT ||
        GetU16(&eeprom_buffer[EEPROM_ADDR_CRC]) != EEPROM_CRC16(eeprom_buffer, EEPROM_ADDR_CRC)) {
        eeprom_state = EEPROM_STATE_INVALID;
        return HAL_ERROR;
    }
    eeprom_state = EEPROM_STATE_READY;
    return HAL_OK;
}

static HAL_StatusTypeDef EEPROM_WriteRecord(void) {
    PutU16(&eeprom_buffer[EEPROM_ADDR_CRC], EEPROM_CRC16(eeprom_buffer, EEPROM_ADDR_CRC));
    HAL_StatusTypeDef status = EEPROM_WriteBytes(0U, eeprom_buffer, EEPROM_RECORD_SIZE);
    if (status != HAL_OK) {
        eeprom_state = EEPROM_STATE_IO_ERROR;
        return status;
    }
    uint8_t verify[EEPROM_PAGE_SIZE];
    for (uint16_t address = 0U; address < EEPROM_RECORD_SIZE;) {
        uint16_t length = EEPROM_RECORD_SIZE - address;
        if (length > sizeof(verify)) length = sizeof(verify);
        status = EEPROM_ReadBytes(address, verify, length);
        if (status != HAL_OK) {
            eeprom_state = EEPROM_STATE_IO_ERROR;
            return status;
        }
        if (memcmp(verify, &eeprom_buffer[address], length) != 0) {
            eeprom_state = EEPROM_STATE_INVALID;
            return HAL_ERROR;
        }
        address += length;
    }
    eeprom_state = EEPROM_STATE_READY;
    return HAL_OK;
}

static void EEPROM_SetDefaultDeviceInfo(Deviciinfo_t *info) {
    *info = (Deviciinfo_t){
        .firmware_version = FRIMWARE_VERSION,
        .factory_number = DEFAULT_FACTORY_NUMBER,
        .relay_count = RELAY_COUNT
    };
}

static void EEPROM_DecodeDeviceInfo(Deviciinfo_t *info) {
    memcpy(info->firmware_version, &eeprom_buffer[EEPROM_ADDR_FW], EEPROM_FW_VERSION_LEN);
    info->firmware_version[EEPROM_FW_VERSION_LEN - 1U] = '\0';
    info->factory_number = GetU32(&eeprom_buffer[EEPROM_ADDR_FACTORY]);
    info->relay_count = GetU16(&eeprom_buffer[EEPROM_ADDR_CHANNELS]);
}

static void EEPROM_ApplyCounters(void) {
    for (uint16_t i = 0; i < RELAY_COUNT; i++)
        relay_count[i] = GetU32(&eeprom_buffer[EEPROM_ADDR_COUNTERS + i * 4U]);
}

EEPROM_State_t EEPROM_GetDeviceInfo(Deviciinfo_t *info) {
    if (info == NULL) return EEPROM_STATE_NOT_LOADED;
    EEPROM_SetDefaultDeviceInfo(info);
    if (EEPROM_ReadRecord() == HAL_OK)
        EEPROM_DecodeDeviceInfo(info);
    return eeprom_state;
}


HAL_StatusTypeDef EEPROM_Init(void) {
    HAL_StatusTypeDef status = HAL_I2C_IsDeviceReady(AT24Cxx_I2C, AT24Cxx_ADR, 3U, 250U);
    if (status != HAL_OK) {
        eeprom_state = EEPROM_STATE_IO_ERROR;
        EEPROM_SetDefaultDeviceInfo(&device_info);
        counters_loaded = 0U;
        initial_record_empty = 0U;
    }
    return status;
}

HAL_StatusTypeDef EEPROM_LoadAll(void) {
    HAL_StatusTypeDef status = EEPROM_ReadRecord();
    counters_loaded = 0U;
    initial_record_empty = 0U;
    if (status != HAL_OK) {
        EEPROM_SetDefaultDeviceInfo(&device_info);
        if (eeprom_state == EEPROM_STATE_EMPTY) {
            memset(relay_count, 0, sizeof(relay_count));
            counters_loaded = 1U;
            initial_record_empty = 1U;
        }
        return status;
    }
    EEPROM_DecodeDeviceInfo(&device_info);
    EEPROM_ApplyCounters();
    counters_loaded = 1U;
    return HAL_OK;
}

static HAL_StatusTypeDef EEPROM_CheckBeforeCounterSave(void) {
    if (!counters_loaded) return HAL_ERROR;
    HAL_StatusTypeDef status = EEPROM_ReadRecord();
    if (initial_record_empty)
        return (eeprom_state == EEPROM_STATE_EMPTY) ? HAL_OK :((status == HAL_OK) ? HAL_ERROR : status);
    return status;
}

HAL_StatusTypeDef EEPROM_SaveAll(void) {
    if (device_info.relay_count != RELAY_COUNT) return HAL_ERROR;
    HAL_StatusTypeDef status = EEPROM_CheckBeforeCounterSave();
    if (status != HAL_OK) return status;
    EEPROM_BuildRecord();
    status = EEPROM_WriteRecord();
    if (status == HAL_OK) initial_record_empty = 0U;
    return status;
}

HAL_StatusTypeDef EEPROM_LoadDeviceInfo(void) {
    HAL_StatusTypeDef status = EEPROM_ReadRecord();
    if (status == HAL_OK) EEPROM_DecodeDeviceInfo(&device_info);
    else EEPROM_SetDefaultDeviceInfo(&device_info);
    return status;
}

HAL_StatusTypeDef EEPROM_SaveDeviceInfo(void) {
    if (device_info.relay_count != RELAY_COUNT) return HAL_ERROR;
    HAL_StatusTypeDef status = EEPROM_ReadRecord();
    if (status != HAL_OK) return status;
    EEPROM_PutDeviceInfo();
    return EEPROM_WriteRecord();
}

HAL_StatusTypeDef EEPROM_LoadCounters(void) {
    HAL_StatusTypeDef status = EEPROM_ReadRecord();
    if (status == HAL_OK) {
        EEPROM_ApplyCounters();
        counters_loaded = 1U;
        initial_record_empty = 0U;
    }
    return status;
}

HAL_StatusTypeDef EEPROM_SaveCounters(void) {
    HAL_StatusTypeDef status = EEPROM_CheckBeforeCounterSave();
    if (status != HAL_OK) return status;
    if (initial_record_empty) {
        if (device_info.relay_count != RELAY_COUNT) return HAL_ERROR;
        EEPROM_BuildRecord();
    } else {
        EEPROM_PutCounters();
    }
    status = EEPROM_WriteRecord();
    if (status == HAL_OK) initial_record_empty = 0U;
    return status;
}

HAL_StatusTypeDef EEPROM_ReadCounters(uint8_t start, uint8_t count, uint32_t *destination) {
    if (destination == NULL || count == 0U || start >= RELAY_COUNT || ((uint16_t)start + count) > RELAY_COUNT) return HAL_ERROR;
    HAL_StatusTypeDef status = EEPROM_ReadRecord();
    if (status != HAL_OK) return status;
    for (uint16_t i = 0; i < count; i++)
        destination[i] = GetU32(&eeprom_buffer[EEPROM_ADDR_COUNTERS + ((uint16_t)start + i) * 4U]);
    return HAL_OK;
}


