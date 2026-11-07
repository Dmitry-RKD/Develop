/*
 * Relay_map.h
 *
 *  Created on: 19 окт. 2026 г.
 *      Author: VirtWin10
 */

#ifndef INC_RELAY_MAP_H_
#define INC_RELAY_MAP_H_

#include "stdint.h"
#include "Config.h"

typedef struct
{
    uint8_t byte;
    uint8_t mask;
} RelayMap_t;

extern const RelayMap_t relay_map[RELAY_COUNT];

#endif /* INC_RELAY_MAP_H_ */
