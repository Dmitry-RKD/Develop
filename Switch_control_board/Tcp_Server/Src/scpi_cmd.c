/*
 * scpi_cmd.c
 *
 *  Created on: Apr 3, 2026
 *      Author: VirtWin10
 */

#include "scpi_cmd.h"
#include "inttypes.h"
#include "Config.h"


scpi_parameter_t param;

/*-------------Вспомогательные функции ---------------------------------------------*/
static HAL_StatusTypeDef SCPI_SetMask(uint16_t value);
static HAL_StatusTypeDef parse_range_token (scpi_parameter_t *param);
static HAL_StatusTypeDef Convert_data_in_BinTxt(scpi_t *context,uint8_t *data);
/*------------------------------------------------------------------------------------------------------------*/
scpi_result_t SCPI_CmdTst(scpi_t* context) {
	return SCPI_RES_OK;
}
/*------------------------------------------------------------------------------------------------------------*/
scpi_result_t SCPI_CmdTstQ(scpi_t* context) {

	return SCPI_RES_OK;
}
/*------------------------------------------------------------------------------------------------------------*/
scpi_result_t SCPI_CmdStat(scpi_t* context) {
	uint8_t res;
	if (SCPI_Parameter(context, &param, false)) {
		res = atoi(param.ptr);
		if(res > 0 && res < 16) {
			RelayBoard_t *board;
			uint8_t status = 0;
			for (uint8_t i = 0; i < RELAY_MAX_BOARDS; i++) {
				board = &relay_system.boards[i];
				if (board->address == res && board->online) {
					status = 1;
					break;
				}
			}
			if (!status) {
				SCPI_ErrorPush(context, SCPI_ERROR_DATA_TYPE_ERROR);
				return SCPI_RES_ERR;
			}
			Convert_data_in_BinTxt(context,board->relay_state);
		}
	}
	return SCPI_RES_OK;
}


scpi_result_t SCPI_CmdCtyp(scpi_t* context) {
	uint8_t res;
	if (SCPI_Parameter(context, &param, false)) {
		if (param.type == SCPI_TOKEN_DECIMAL_NUMERIC_PROGRAM_DATA) {
			res = atoi(param.ptr);
			if(res > 0 && res < 16) {
				RelayBoard_t *board;
				uint8_t status = 0;
				for (uint8_t i = 0; i < RELAY_MAX_BOARDS; i++) {
					board = &relay_system.boards[i];
					if (board->address == res && board->online)
						status = 1;
				}
				char buf[60] = {0,};
				if (status == 1) {
					sprintf(buf,"Agilent Technologies,34921A,MY12345678,1.00");
					SCPI_ResultCharacters(context, buf,sizeof(buf));
				} else {
					sprintf(buf,"Agilent Technologies,0,0,0");
					SCPI_ResultCharacters(context, buf,sizeof(buf));
				}
			}
		} else {
			SCPI_ErrorPush(context, SCPI_ERROR_DATA_TYPE_ERROR);
			return SCPI_RES_ERR;
		}
	}
	return SCPI_RES_OK;
}

scpi_result_t SCPI_CmdSlotCond(scpi_t* context) {
	SCPI_ResultCharacters(context, "+3",sizeof("+3"));
	return SCPI_RES_OK;
}


scpi_result_t SCPI_CmdClose(scpi_t* context) {

	SCPI_RegClearBits(context, SCPI_REG_ESR, ESR_OPC);
	uint16_t current_value = 0;
	SCPI_Relay_ClearMask();

	while (SCPI_Parameter(context, &param, false)) {
		if (param.type == SCPI_TOKEN_PROGRAM_EXPRESSION && param.len > 2) {
			if (parse_range_token(&param)!= HAL_OK) {
				SCPI_ErrorPush(context, SCPI_ERROR_DATA_OUT_OF_RANGE);
				SCPI_Relay_ClearMask();
				return SCPI_RES_ERR;
			}
		}    else {
			current_value = atoi(param.ptr);
			if (SCPI_SetMask(current_value) != HAL_OK) {
				SCPI_Relay_ClearMask();
				SCPI_ErrorPush(context, SCPI_ERROR_BLOCK_DATA_ERROR);
				return SCPI_RES_ERR;
			}
		}
	}
	RelayMaster_SendCommands(&relay_system);

	SCPI_CoreOpc(context);
    return SCPI_RES_OK;
}

scpi_result_t SCPI_CmdOpen(scpi_t* context) {

	SCPI_RegClearBits(context, SCPI_REG_ESR, ESR_OPC);
	uint16_t current_value = 0;
	SCPI_Relay_ClearMask();

	while (SCPI_Parameter(context, &param, false)) {
		if (param.type == SCPI_TOKEN_PROGRAM_EXPRESSION && param.len > 2) {
			if (parse_range_token(&param)!= HAL_OK) {
				SCPI_ErrorPush(context, SCPI_ERROR_DATA_OUT_OF_RANGE);
				SCPI_Relay_ClearMask();
				return SCPI_RES_ERR;
			}
		} else if (param.type != SCPI_TOKEN_DECIMAL_NUMERIC_PROGRAM_DATA && param.len > 3){
			SCPI_ErrorPush(context, SCPI_ERROR_DATA_OUT_OF_RANGE);
			SCPI_Relay_ClearMask();
			return SCPI_RES_ERR;
		} else {
			current_value = atoi(param.ptr);
			if (SCPI_SetMask(current_value) != HAL_OK) {
				SCPI_Relay_ClearMask();
				SCPI_ErrorPush(context, SCPI_ERROR_BLOCK_DATA_ERROR);
				return SCPI_RES_ERR;
			}
		}
	}
	for (uint8_t i = 0; i < sizeof(relay_system.boards[0].relay_state); i++)
		relay_system.boards[0].relay_state[i] &= relay_system.boards[0].relay_mask[i];
	SCPI_CoreOpc(context);
    return SCPI_RES_OK;
}

/*------------------------------------------------------------------------------------------------------------*/

scpi_result_t SCPI_CmdStatus(scpi_t* context) {

	return SCPI_RES_OK;
}

/*------------------------------------------------------------------------------------------------------------*/

scpi_result_t SCPI_CmdGroupColor (scpi_t *context) {
}

/*------------------------------------------------------------------------------------------------------------*/

scpi_result_t SCPI_CmdGroupColorQ (scpi_t *context) {

}

/*------------------------------------------------------------------------------------------------------------*/

scpi_result_t SCPI_CmdReset(scpi_t* context) {
	uint8_t buffer_uart[4] = { 0, };
	buffer_uart[0] = relay_system.boards[0].address;
	buffer_uart[1] = 7;
	uint16_t crc = 0;
	crc = Protocol_CRC16(buffer_uart, 2);
	buffer_uart[2] = (crc >> 8) & 0xFF;
	buffer_uart[3] = crc & 0xFF;
	RS485_Transmit(buffer_uart, sizeof(buffer_uart), 200);
	HAL_Delay(1);
	buffer_uart[1] = 0;
	crc = Protocol_CRC16(buffer_uart, 11);
	buffer_uart[2] = (crc >> 8) & 0xFF;
	buffer_uart[3] = crc & 0xFF;
	RS485_Transmit(buffer_uart, 4, 100);
	RS485_Receive(buffer_uart, 6, 2000);
	SCPI_CoreOpc(context);
	return SCPI_RES_OK;
}

static HAL_StatusTypeDef parse_range_token (scpi_parameter_t *param) {
	if (*(param->ptr+1) == '@')
		param->ptr += 2;
	else
		return HAL_ERROR;
	char *token = strtok(param->ptr, ",");
	uint16_t start = 0;
	uint16_t end = 0;
	uint8_t slot[2] = {0,};
	uint16_t relay = 0;
	while (token != NULL) {
		char *colon = strchr(token, ':');
		if (colon) {
			*colon = '\0';
			start = atoi(token);
			end = atoi(colon + 1);
			slot[0] = start/1000;
			slot[1] = end/1000;
			if (slot[0] != slot[1])
				return HAL_ERROR;
			for (uint16_t i = start; i <= end; i++) {
				if (SCPI_SetMask(i) != HAL_OK)
					return HAL_ERROR;
			}
		} else {
			relay = atoi(token);
			if (SCPI_SetMask(relay) != HAL_OK)
				return HAL_ERROR;
		}
		token=strtok(NULL,",");
	}
	return HAL_OK;
}

static HAL_StatusTypeDef SCPI_SetMask(uint16_t value) {
	uint8_t slot;
	uint8_t number_relay;
	uint8_t index_relay_mask;
	uint8_t bit_relay_mask;

	RelayBoard_t *board;
	slot = value/1000;
	number_relay = value % 1000;

	if (slot == 0 || slot > RELAY_MAX_BOARDS)
		return HAL_ERROR;

	if (number_relay == 0)
		return HAL_ERROR;

	board = &relay_system.boards[slot-1];

	if (!board->detected || !board->online)
		return HAL_ERROR;

	if (number_relay > board->relay_count)
		return HAL_ERROR;

	index_relay_mask = (number_relay -1)/8;
	bit_relay_mask = (number_relay - 1) % 8;

	board->relay_mask[index_relay_mask] |= (1<<bit_relay_mask);
	board -> status = STATUS_SENDING;
	return HAL_OK;
}

void SCPI_Relay_ClearMask(void) {
    for (uint8_t i = 0; i < relay_system.board_count; i++) {
        memset(relay_system.boards[i].relay_mask,0,sizeof(relay_system.boards[i].relay_mask));
        relay_system.boards[i].status = STATUS_IDLE;
    }
}

HAL_StatusTypeDef Convert_data_in_BinTxt(scpi_t *context,uint8_t *data) {
	char binary[73] = {0,};
	uint8_t pos = 0;
	for (uint8_t i = 0; i < 9; i++) {
		for (int8_t bit = 7; bit >= 0; bit--) {
			binary[pos++] = (data[i] & (1U<<bit)) ? '1':'0';
		}
	}
	SCPI_ResultCharacters(context, binary,sizeof(binary));
	return HAL_OK;
}
