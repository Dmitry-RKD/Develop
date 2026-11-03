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
#include "stdio.h"


scpi_result_t SCPI_CmdTst(scpi_t* context);
scpi_result_t SCPI_CmdReset(scpi_t* context);
//
//int16_t parse_range_token_numb(char *buffer,_State_mode *State_mode);

#endif /* INC_SCPI_CMD_H_ */
