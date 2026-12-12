/*
 * Protocol.c
 *
 *  Created on: 19 окт. 2026 г.
 *      Author: VirtWin10
 */


#define RX_BUFFER_SIZE  64
#define TX_BUFFER_SIZE  64

#include "Protocol.h"
#include <string.h>
#include "Relay.h"
#include "eeprom.h"

extern UART_HandleTypeDef huart2;

Protocol_Info_t Info;

static uint8_t uart_rx_byte;
static uint32_t rx_last_time_tick = 0;
static uint32_t timer[2];


void RS485_StartReceive(void) {
	HAL_GPIO_WritePin(RE_DE_GPIO_Port, RE_DE_Pin, RESET);
    HAL_UART_Receive_IT(MODBUS_UART, &uart_rx_byte, 1);
}



void RS485_StartTrancive(uint8_t *data, uint8_t len) {
	HAL_GPIO_WritePin(RE_DE_GPIO_Port, RE_DE_Pin, SET);
    HAL_UART_Transmit(MODBUS_UART,data,len, 100 );
	HAL_GPIO_WritePin(RE_DE_GPIO_Port, RE_DE_Pin, RESET);
}


uint16_t Protocol_CRC16(const uint8_t *data, uint16_t len) {
	uint16_t crc = 0xFFFF;
	for (uint16_t pos = 0; pos < len; pos++) {
		crc ^= data[pos];
		for (uint8_t i = 0; i < 8; i++) {
			if (crc & 1U)
				crc = (crc >> 1) ^ 0xA001U;
			else
				crc >>= 1;
		}
	}
	return crc;
}

uint8_t Protocol_GetFrameLength(uint8_t cmd) {
	switch (cmd) {
	case CMD_RESULT:
		return 4;
	case CMD_SELF_TEST:
		return 4;
	case CMD_TEST_RESULT:
		return 4;
	case CMD_EEPROM_WRITE:
		return 4;
	case CMD_CLOSE:
		return 4 + MASK_BUFFER_SIZE;
	case CMD_OPEN:
		return 4 + MASK_BUFFER_SIZE;
	case CMD_EEPROM_READ:
		return 6;
	case CMD_RESET:
		return 4;
	case CMD_GET_STATE_RELAY:
		return 4;
	case CMD_GET_DEVICE_INFO:
		return 4;
	default:
		return 0;
	}
}

void Protocol_Init(void) {
    memset(&Info, 0, sizeof(Info));
    uint8_t bit_read[4] = {0,};
	bit_read[0] = HAL_GPIO_ReadPin(ADR_S0_GPIO_Port, ADR_S0_Pin);
	bit_read[1] = HAL_GPIO_ReadPin(ADR_S1_GPIO_Port, ADR_S1_Pin);
	bit_read[2] = HAL_GPIO_ReadPin(ADR_S2_GPIO_Port, ADR_S2_Pin);
	bit_read[3] = HAL_GPIO_ReadPin(ADR_S3_GPIO_Port, ADR_S3_Pin);
	Info.slave_addr|= (bit_read[0] | (bit_read[1] << 1) | (bit_read[2] << 2) | (bit_read[3] << 3));
    RS485_StartReceive();
}

static void Protocol_SendResult(void) {
	uint8_t *tx = Info.tx_buffer;
	tx[0] = Info.slave_addr;
	tx[1] = CMD_RESULT;
	tx[2] = Info.last_cmd;
	tx[3] = Info.last_status;
	tx[4] = Info.result_len;
	uint8_t data_len = Info.result_len;
	if (data_len > TX_BUFFER_SIZE - 7)
		data_len = TX_BUFFER_SIZE - 7;
	memcpy(&tx[5], Info.result_data, data_len);
	uint16_t crc = Protocol_CRC16(tx,(uint16_t)(5 + data_len));
	tx[5 + data_len] = (uint8_t)(crc & 0xFF);
	tx[6 + data_len] = (uint8_t)(crc >> 8);
	Info.tx_len = (uint8_t)(7 + data_len);
	RS485_StartTrancive(Info.tx_buffer, Info.tx_len);
}

#define DEVICE_INFO_DATA_LEN (1U + EEPROM_FW_VERSION_LEN + 4U + 2U)
_Static_assert(DEVICE_INFO_DATA_LEN <= TX_BUFFER_SIZE - 7U, "Device info exceeds TX frame");

static void Protocol_SendDeviceInfo(void) {
    Deviciinfo_t metadata;
    uint8_t *data = Info.result_data;
    data[0] = (uint8_t)EEPROM_GetDeviceInfo(&metadata);
    memcpy(&data[1], metadata.firmware_version, EEPROM_FW_VERSION_LEN);
    uint8_t pos = 1U + EEPROM_FW_VERSION_LEN;
    for (uint8_t i = 0U; i < 4U; i++)
        data[pos++] = (uint8_t)(metadata.factory_number >> (8U * i));
    data[pos++] = (uint8_t)metadata.relay_count;
    data[pos++] = (uint8_t)(metadata.relay_count >> 8);
    Info.last_cmd = CMD_GET_DEVICE_INFO;
    Info.last_status = STATUS_OK;
    Info.result_len = DEVICE_INFO_DATA_LEN;
    Protocol_SendResult();
}

static uint8_t Protocol_CheckFrame(void) {
    if (Info.rx_error)
        return STATUS_BAD_LENGTH;

    if (Info.rx_len < 4)
        return STATUS_BAD_LENGTH;

    if (Info.rx_buffer[0] != Info.slave_addr)
        return STATUS_ERROR;

    uint16_t crc_calc = Protocol_CRC16(Info.rx_buffer,Info.rx_len - 2);
    uint16_t crc_received =(uint16_t)Info.rx_buffer[Info.rx_len - 2] | ((uint16_t)Info.rx_buffer[Info.rx_len - 1] << 8);

    if (crc_calc != crc_received)
        return STATUS_BAD_CRC;

    return STATUS_OK;
}

void Protocol_Process(void) {
    if (!Info.rx_complete)
        return;
    uint8_t received_cmd = Info.cmd;
    uint8_t status = Protocol_CheckFrame();

    if (status == STATUS_OK) {
		switch (received_cmd) {
		case CMD_RESULT:
			Protocol_SendResult();
			break;

		case CMD_CLOSE:
			Info.last_status = (CMD_set_relay(Info.cmd, &Info.rx_buffer[2], Info.rx_len - 2) == HAL_OK)
                ? STATUS_OK : STATUS_ERROR;
            Info.last_cmd = received_cmd;
			Info.result_len = 0;
			timer[1] = HAL_GetTick();
			break;

		case CMD_OPEN:
			Info.last_status = (CMD_set_relay(Info.cmd, &Info.rx_buffer[2], Info.rx_len - 2) == HAL_OK)
                ? STATUS_OK : STATUS_ERROR;
            Info.last_cmd = received_cmd;
			Info.result_len = 0;
			break;

		case CMD_SELF_TEST:
			if (Self_Test_ShiftReg() == HAL_OK)
				Info.result_data[0] = 0;
			else
				Info.result_data[0] = 1;
			Info.last_cmd = received_cmd;
			Info.last_status = STATUS_OK;
			Info.result_len = 1;
			break;

		case CMD_TEST_RESULT:
			Info.last_cmd = received_cmd;
			Info.last_status = STATUS_OK;
			Protocol_SendResult();
			break;

		case CMD_EEPROM_WRITE:
			Info.last_cmd = received_cmd;
			Info.last_status = (EEPROM_SaveCounters() == HAL_OK)?STATUS_OK:STATUS_ERROR;
			Info.result_len = 0;
			break;

		case CMD_EEPROM_READ:
			Info.last_cmd = received_cmd;
			Info.last_status = STATUS_ERROR;
			Info.result_len = 0;
			break;

		case CMD_RESET:
			Relay_init();
			Info.last_cmd = received_cmd;
			Info.last_status = STATUS_OK;
			Info.result_len = 0;
			break;

		case CMD_GET_DEVICE_INFO:
			Protocol_SendDeviceInfo();
			break;

		case CMD_GET_STATE_RELAY:
			Info.last_cmd = received_cmd;
			Info.last_status = STATUS_OK;
			Update_statte_relay(relay_nuber_state);
			memcpy(Info.result_data,relay_nuber_state,MASK_BUFFER_SIZE);
			Info.result_len = MASK_BUFFER_SIZE;
			Protocol_SendResult();

		default:
			Info.last_cmd = received_cmd;
			Info.last_status = STATUS_BAD_CMD;
			Info.result_len = 0;
			break;
		}
    }
    else {
		if (Info.rx_buffer[0] == Info.slave_addr) {
			Info.last_cmd = received_cmd;
			Info.last_status = status;
			Info.result_len = 0;
		}
	}
    Info.rx_len = 0;
    Info.rx_expected = 0;
    Info.rx_complete = 0;
    Info.rx_error = 0;
    Info.cmd = 0;
    HAL_UART_Receive_IT(MODBUS_UART, &uart_rx_byte, 1 );
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
    if (huart == MODBUS_UART){
		Protocol_RxByte(uart_rx_byte);
		if (!Info.rx_complete)
			HAL_UART_Receive_IT(MODBUS_UART, &uart_rx_byte, 1);
	}
}

void Protocol_RxByte(uint8_t byte) {

	if (Info.rx_complete)
		return;

	if (Info.rx_len >= RX_BUFFER_SIZE) {
		Info.rx_error = 1;
		Info.rx_complete = 1;
		return;
	}

	Info.rx_buffer[Info.rx_len++] = byte;
	if (Info.rx_len == 2) {
		timer[0] = HAL_GetTick();
		Info.cmd = Info.rx_buffer[1];
		Info.rx_expected = 	Protocol_GetFrameLength(Info.cmd);
		if (Info.rx_expected == 0) {
			Info.rx_error = 1;
			Info.rx_complete = 1;
			return;
		}
	}
	if (Info.rx_expected != 0 && Info.rx_len == Info.rx_expected) {
		Info.rx_complete = 1;
	}
	rx_last_time_tick = HAL_GetTick();
	HAL_UART_Receive_IT(MODBUS_UART, &uart_rx_byte, 1);

}

void Protocol_CheckTimeout(void) {
	if (Info.rx_expected)
		return;
	if (Info.rx_len == 0)
		return;
	uint32_t timer = HAL_GetTick();
	if ((timer - rx_last_time_tick) > PROTOCOL_RX_TIMEOUT_MS) {
		Info.last_cmd = (Info.rx_len >= 2)? Info.rx_buffer[1]:0xFF;
		Info.last_status = STATUS_RX_TIMEOUT;
		Info.result_len = 0;
		Info.rx_len = 0;
		Info.rx_expected = 0;
		Info.rx_error = 0;
		Info.cmd = 0;
		HAL_UART_Receive_IT(MODBUS_UART, &uart_rx_byte, 1);
	}
}
