/*
 * protocol.c
 *
 *  Created on: 1 нояб. 2026 г.
 *      Author: Dmitry
 */

#include "protocol.h"
#include <string.h>

RelaySystem_t relay_system;
uint8_t tx_buffer[RELAY_TX_BUFFER_SIZE];

static void RelayMaster_Reset(void) {
    memset(&relay_system, 0, sizeof(relay_system));
}

static HAL_StatusTypeDef RelayMaster_AddBoard(uint8_t address, uint8_t relay_count) {

    if (relay_system.board_count >= RELAY_MAX_BOARDS)
        return HAL_ERROR;

    if (relay_count == 0 || relay_count > RELAY_MAX_CHANNELS)
        return HAL_ERROR;

    RelayBoard_t *board = &relay_system.boards[relay_system.board_count];
    memset(board, 0, sizeof(RelayBoard_t));

    board->address = address;
    board->relay_count = relay_count;

    board->detected = 1;
    board->online = 1;

    relay_system.board_count++;

    return HAL_OK;
}

static HAL_StatusTypeDef RelayMaster_DetectBoard(uint8_t address){
    uint8_t relay_count = 72;

//    if (RelayProtocol_ReadEEPROM(address,0x0019,&relay_count,1) != HAL_OK)
//    {
//        return HAL_ERROR;
//    }

    return RelayMaster_AddBoard(address, relay_count);
}

HAL_StatusTypeDef RelayMaster_Init(void) {

    RelayMaster_Reset();

    for (uint8_t address = RELAY_ADDRESS_MIN; address <= RELAY_ADDRESS_MAX; address++)
    {
//        if (RelayMaster_DetectBoard(address) == HAL_OK)
//        {
//            if (relay_system.board_count >= RELAY_MAX_BOARDS)
//                break;
//        }
    }
    uint8_t addr = 1;

    RelayMaster_DetectBoard(addr);
//    relay_system.board_count++;
    if (relay_system.board_count == 0)
    {
        relay_system.initialized = 0;
        return HAL_ERROR;
    }

    relay_system.initialized = 1;

    return HAL_OK;
}

uint8_t RelayMaster_GetBoardCount(void)
{
    return relay_system.board_count;
}

RelayBoard_t* RelayMaster_GetBoard(uint8_t index)
{
    if (index >= relay_system.board_count)
        return NULL;

    return &relay_system.boards[index];
}

HAL_StatusTypeDef RelayMaster_SendCmdBoard(RelayBoard_t *board) {
    if (board == NULL)
        return HAL_ERROR;

    if (board->address == 0 || board->address > MAX_SLAVE_ADDR || board->relay_count == 0U|| board->relay_count > RELAY_MAX_COUNT)
    	return HAL_ERROR;

    if (board->cmd != CMD_CLOSE &&  board->cmd != CMD_OPEN)
        return HAL_ERROR;

    uint8_t tx_buffer[RELAY_TX_BUFFER_SIZE];
    uint8_t data_size = (board->relay_count + 7U) / 8U;
    uint8_t frame_size = 2 + data_size + 2;
    tx_buffer[0] = board->address;
    tx_buffer[1] = board->cmd;
    memcpy(&tx_buffer[2],board->relay_mask,data_size);
    uint16_t crc = Protocol_CRC16(tx_buffer,2 + data_size);
    tx_buffer[2 + data_size] = (uint8_t)crc;
    tx_buffer[3 + data_size] = (uint8_t)(crc >> 8);
    return RS485_Transmit(tx_buffer,frame_size,MAX_TIMEOUT_CMD_OPEN_CLOSE);
}

void RelayMaster_SendCommands(RelaySystem_t *system) {

    if (system == NULL)
        return;

    for (uint8_t i = 0; i < system->board_count; i++) {

        RelayBoard_t *board = &system->boards[i];

        if (!board->online)
            continue;

        if (board->status != STATUS_SENDING)
            continue;

        if (RelayMaster_SendCmdBoard(board) == HAL_OK) {
            board->status = STATUS_WATING;
            board->retry_count = 0;
        }
        else {
        	board->status = STATUS_ERROR_TX;
        }
    }
}

uint8_t RelayMaster_RequestResult(RelayBoard_t *board) {
    if (board == NULL)
        return STATUS_UART_ERR;

    uint8_t tx_buffer[4];
    uint8_t rx_buffer[RELAY_RX_BUFFER_SIZE] = {0,};

    tx_buffer[0] = board->address;
    tx_buffer[1] = CMD_RESULT;

    uint16_t crc = Protocol_CRC16(tx_buffer, 2);

    tx_buffer[2] = (uint8_t)crc;
    tx_buffer[3] = (uint8_t)(crc >> 8);
    HAL_Delay(15);
    // Отправляем запрос
    if (RS485_Transmit(tx_buffer,4,RELAY_RX_TIMEOUT) != HAL_OK)
        return STATUS_UART_ERR;

//    HAL_StatusTypeDef status = HAL_UART_Receive(&MODBUS_UART, rx_buffer, 7, 2000);
    HAL_StatusTypeDef status = RS485_Receive(rx_buffer,7,1000);

    if (status == HAL_TIMEOUT) {
        return STATUS_RX_TIMEOUT;
    }

    if (status != HAL_OK)
        return STATUS_UART_ERR;

    // Проверяем адрес
    if (rx_buffer[0] != board->address)
        return STATUS_UART_ERR;

    if (rx_buffer[1] != CMD_RESULT)
        return STATUS_BAD_CMD;

    // Проверяем LAST_CMD
    if (rx_buffer[2] != board->cmd)
        return STATUS_BAD_CMD;

    uint8_t data_len = rx_buffer[4];
    if (data_len > RELAY_RESULT_DATA_MAX)
        return STATUS_BAD_LENGTH;

//    status = RS485_Receive(&rx_buffer[5],data_len + 2U, RELAY_RX_TIMEOUT);
//    if (status == HAL_TIMEOUT)
//        return 	STATUS_RX_TIMEOUT;
//
//    if (status != HAL_OK)
//        return STATUS_UART_ERR;

    uint8_t frame_size = 7U + data_len;

    uint16_t crc_received = (uint16_t)rx_buffer[frame_size - 2U] | ((uint16_t)rx_buffer[frame_size - 1U] << 8);

    uint16_t crc_calculated = Protocol_CRC16(rx_buffer, frame_size - 2U);

    if (crc_received != crc_calculated)
        return STATUS_BAD_CRC;

    // Проверяем статус выполнения
    if (rx_buffer[3] != STATUS_OK)
        return rx_buffer[3];

    return STATUS_OK;
}

void RelayMaster_CheckResults(RelaySystem_t *system) {
    if (system == NULL)
        return;

    for (uint8_t i = 0; i < system->board_count; i++)
    {
        RelayBoard_t *board = &system->boards[i];
        if (!board->online)
            continue;

        if (board->status != STATUS_WATING && board->status != STATUS_ERROR_TX)
            continue;

        while (1)
        {
            if (board->status == STATUS_WATING) {
                board->status = STATUS_RECEIVING;
                uint8_t result = RelayMaster_RequestResult(board);
                if (result == STATUS_OK) {
                    board->status = STATUS_IDLE;
                    board->retry_count = 0U;
                    break;
                }
                board->status = STATUS_WATING;
            }
            if (board->retry_count >= RELAY_MAX_RETRIES) {
                board->online = 0;
                board->status = STATUS_IDLE;
                break;
            }
            board->retry_count++;
            HAL_StatusTypeDef tx_result = RelayMaster_SendCmdBoard(board);
            if (tx_result == HAL_OK)
                board->status = STATUS_WATING;
            else
                board->status = STATUS_ERROR_TX;
        }
    }
}

HAL_StatusTypeDef GetState_Relay(RelayBoard_t *board) {

	uint8_t tx_buffer[4];
	uint8_t rx_buffer[RELAY_RX_BUFFER_SIZE] = { 0, };

	tx_buffer[0] = board->address;
	tx_buffer[1] = CMD_GET_STATE_RELAY;

	uint16_t crc = Protocol_CRC16(tx_buffer, 2);

	tx_buffer[2] = (uint8_t) crc;
	tx_buffer[3] = (uint8_t) (crc >> 8);

    if (RS485_Transmit(tx_buffer,4,RELAY_RX_TIMEOUT) != HAL_OK)
        return STATUS_UART_ERR;

    HAL_StatusTypeDef status = RS485_Receive(rx_buffer,16,1000);

    if (status == HAL_TIMEOUT) {
        board->status = STATUS_RX_TIMEOUT;
        return HAL_ERROR;
    }

    if (rx_buffer[0] != board->address) {
    	board->status = STATUS_ERROR;
        return HAL_ERROR;
    }

    if (rx_buffer[2] != board->cmd) {
    	board->status = STATUS_BAD_CMD;
        return HAL_ERROR;
	}

    	uint8_t data_len = rx_buffer[4];
        uint8_t frame_size = 7U + data_len;
        uint16_t crc_received = (uint16_t)rx_buffer[frame_size - 2U] | ((uint16_t)rx_buffer[frame_size - 1U] << 8);
        uint16_t crc_calculated = Protocol_CRC16(rx_buffer, frame_size - 2U);

        if (crc_received != crc_calculated) {
        	board->status = STATUS_BAD_CRC;
            return HAL_ERROR;
        }
	memcpy(board->relay_state,&rx_buffer[5],9);
    return HAL_OK;
}

void FloatToStr(float value, char *buffer, uint8_t precision) {
    char temp[16];
    uint8_t i = 0;
    uint8_t pos = 0;

    if (precision > 6)
        precision = 6;

    if (value < 0.0f) {
        buffer[pos++] = '-';
        value = -value;
    }

    float rounding = 0.5f;

    for (uint8_t j = 0; j < precision; j++)
        rounding /= 10.0f;

    value += rounding;
    uint32_t integer = (uint32_t)value;
    float fraction = value - (float)integer;
    do {
        temp[i++] = '0' + (integer % 10);
        integer /= 10;
    }
    while (integer > 0);

    while (i > 0)
        buffer[pos++] = temp[--i];

    if (precision > 0) {

        buffer[pos++] = '.';
        for (uint8_t j = 0; j < precision; j++) {
            fraction *= 10.0f;
            uint8_t digit = (uint8_t)fraction;
            buffer[pos++] = '0' + digit;
            fraction -= digit;
        }
    }
    buffer[pos] = '\0';
}
