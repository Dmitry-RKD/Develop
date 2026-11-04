/*
 * protocol.c
 *
 *  Created on: 1 нояб. 2026 г.
 *      Author: Dmitry
 */

#include "protocol.h"
#include <string.h>

RelaySystem_t relay_system;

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

RelaySystem_t relay_system;
