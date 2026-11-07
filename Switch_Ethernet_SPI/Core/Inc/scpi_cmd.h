/*
 * scpi_cmd.h
 *
 *  Created on: Apr 3, 2026
 *      Author: VirtWin10
 */

#ifndef INC_SCPI_CMD_H_
#define INC_SCPI_CMD_H_

#include "scpi/types.h"
#include "scpi/parser.h"
#include "scpi/error.h"
#include "stdlib.h"
#include "scpi/ieee488.h"


scpi_result_t SCPI_TST(scpi_t* context);
scpi_result_t SCPI_CmdClose(scpi_t* context);
scpi_result_t SCPI_CmdReset(scpi_t* context);
scpi_result_t SCPI_CmdCtyp (scpi_t* context);
scpi_result_t SCPI_CmdDMM (scpi_t* context);
scpi_result_t SCPI_CmdOpen(scpi_t* context);
int16_t parse_range_token(char *buffer,uint8_t type);

#endif /* INC_SCPI_CMD_H_ */
