/*
 * scpi_cmd.h
 *
 *  Created on: Apr 3, 2026
 *      Author: VirtWin10
 */

#ifndef INC_SCPI_CMD_H_
#define INC_SCPI_CMD_H_

#include "types.h"
#include "parser.h"
#include "error.h"
#include "stdlib.h"
#include "ieee488.h"
#include "Config.h"
#include "ws2812.h"
#include "stdio.h"

extern _State_mode State_mode;
extern _State_led State_led[SOCKET_COUNT];

scpi_result_t SCPI_CmdTst(scpi_t* context);
scpi_result_t SCPI_CmdTstQ(scpi_t* context);
scpi_result_t SCPI_CmdStatus (scpi_t *context);
scpi_result_t SCPI_CmdState (scpi_t *context);
scpi_result_t SCPI_CmdGroupColor (scpi_t *context);
scpi_result_t SCPI_CmdGroupColorQ (scpi_t *context);
scpi_result_t SCPI_CmdGroupSet (scpi_t *context);
scpi_result_t SCPI_CmdModde (scpi_t* context);
scpi_result_t SCPI_CmdModdeQ (scpi_t *context);
scpi_result_t SCPI_CmdFlash (scpi_t* context);
scpi_result_t SCPI_CmdReset(scpi_t* context);

int16_t parse_range_token_numb(char *buffer,_State_mode *State_mode);

#endif /* INC_SCPI_CMD_H_ */
