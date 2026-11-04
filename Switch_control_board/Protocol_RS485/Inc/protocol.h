/*
 * protocol.h
 *
 *  Created on: 1 нояб. 2026 г.
 *      Author: Dmitry
 */

#ifndef INC_PROTOCOL_H_
#define INC_PROTOCOL_H_

#include "main.h"

#define RELAY_MAX_BOARDS       6U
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

    uint8_t relay_mask[9];
    uint8_t relay_state[9];
} RelayBoard_t;

typedef struct
{
    RelayBoard_t boards[RELAY_MAX_BOARDS];
    uint8_t board_count;
    uint8_t initialized;
} RelaySystem_t;



HAL_StatusTypeDef RelayMaster_Init(void);

uint8_t RelayMaster_GetBoardCount(void);

RelayBoard_t* RelayMaster_GetBoard(uint8_t index);

extern RelaySystem_t relay_system;

#endif /* INC_PROTOCOL_H_ */
