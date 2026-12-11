/*
 * protocol.h
 *
 *  Created on: 1 нояб. 2026 г.
 *      Author: Dmitry
 */

#ifndef INC_PROTOCOL_H_
#define INC_PROTOCOL_H_

#include "main.h"
#include "Config.h"
#include "RS485_protocol.h"

#define RELAY_MAX_CHANNELS    72U
#define RELAY_ADDRESS_MIN      1
#define RELAY_ADDRESS_MAX      15

typedef struct
{
    uint8_t address;
    uint8_t relay_count;

    uint8_t firmware_major;
    uint8_t firmware_minor;

    uint8_t detected;
    uint8_t online;

    uint8_t status;
    uint8_t cmd;

    uint8_t retry_count;
    uint32_t last_action_tick;

    uint8_t relay_mask[9];
    uint8_t relay_state[9];
} RelayBoard_t;



typedef struct {
    RelayBoard_t boards[RELAY_MAX_BOARDS];
    uint8_t board_count;
    uint8_t initialized;
} RelaySystem_t;


extern RelaySystem_t relay_system;

HAL_StatusTypeDef RelayMaster_Init(void);

uint8_t RelayMaster_GetBoardCount(void);

RelayBoard_t* RelayMaster_GetBoard(uint8_t index);
HAL_StatusTypeDef RelayMaster_SendCmdboard(RelayBoard_t *board);
void RelayMaster_SendCommands(RelaySystem_t *system);
void RelayMaster_CheckResults(RelaySystem_t *system);
uint8_t RelayMaster_RequestResult(RelayBoard_t *board);
void RelayMaster_CheckResults(RelaySystem_t *system);
HAL_StatusTypeDef GetState_Relay(RelayBoard_t *board);
void FloatToStr(float value, char *buffer, uint8_t precision) ;


#endif /* INC_PROTOCOL_H_ */
