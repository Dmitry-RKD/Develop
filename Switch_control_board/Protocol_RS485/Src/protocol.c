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

static HAL_StatusTypeDef RelayMaster_AddBoard(uint8_t address, uint8_t relay_count){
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
    uint8_t addr = 3;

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
    uint8_t rx_buffer[RELAY_RX_BUFFER_SIZE];

    tx_buffer[0] = board->address;
    tx_buffer[1] = CMD_RESULT;

    uint16_t crc = Protocol_CRC16(tx_buffer, 2);

    tx_buffer[2] = (uint8_t)crc;
    tx_buffer[3] = (uint8_t)(crc >> 8);

    // Отправляем запрос
    if (RS485_Transmit(tx_buffer,sizeof(tx_buffer),RELAY_RX_TIMEOUT) != HAL_OK)
        return STATUS_UART_ERR;


    HAL_StatusTypeDef status = RS485_Receive(rx_buffer,5,RELAY_RX_TIMEOUT);

    if (status == HAL_TIMEOUT)
        return STATUS_RX_TIMEOUT;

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

    status = RS485_Receive(&rx_buffer[5],data_len + 2U, RELAY_RX_TIMEOUT);
    if (status == HAL_TIMEOUT)
        return 	STATUS_RX_TIMEOUT;

    if (status != HAL_OK)
        return STATUS_UART_ERR;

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
