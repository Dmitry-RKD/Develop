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
#include "protocol.h"
#include "RS485_protocol.h"

scpi_result_t SCPI_CmdInstQ(scpi_t* context);
scpi_result_t SCPI_CmdInst(scpi_t* context);
scpi_result_t SCPI_CmdStat(scpi_t* context);
scpi_result_t SCPI_CmdCtyp(scpi_t* context);
scpi_result_t SCPI_CmdSlotCond(scpi_t* context);
scpi_result_t SCPI_CmdTst(scpi_t* context);
scpi_result_t SCPI_CmdReset(scpi_t* context);
scpi_result_t SCPI_CmdClose(scpi_t* context);
scpi_result_t SCPI_CmdOpen(scpi_t* context);
scpi_result_t SCPI_CmdRead(scpi_t* context);

void SCPI_Relay_ClearMask(void);

typedef struct {
	uint8_t hours;
	uint8_t minutes;
	uint8_t seconds;
	uint16_t mseconds;
}Time_t;

#endif /* INC_SCPI_CMD_H_ */
