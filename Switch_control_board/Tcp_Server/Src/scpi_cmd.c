/*
 * scpi_cmd.c
 *
 *  Created on: Apr 3, 2026
 *      Author: VirtWin10
 */

#include "scpi_cmd.h"
#include "inttypes.h"
#include "Config.h"
#include "OM_402UNI.h"
#include "MCP3422.h"

extern uint32_t timer_meas[2];
scpi_parameter_t param;
Time_t work_time;

/*-------------Вспомогательные функции ---------------------------------------------*/
static HAL_StatusTypeDef SCPI_SetMask(uint16_t value,uint8_t cmd);
static HAL_StatusTypeDef parse_range_token (scpi_parameter_t *param,uint8_t cmd);
static HAL_StatusTypeDef Convert_data_in_BinTxt(scpi_t *context,uint8_t *data);
static void Convert_and_push_time(scpi_t *context, uint32_t *timer);
/*------------------------------------------------------------------------------------------------------------*/
scpi_result_t SCPI_CmdTst(scpi_t* context) {
	return SCPI_RES_OK;
}
/*------------------------------------------------------------------------------------------------------------*/
scpi_result_t SCPI_CmdTstQ(scpi_t* context) {

	return SCPI_RES_OK;
}
/*------------------------------------------------------------------------------------------------------------*/

scpi_result_t SCPI_CmdRead(scpi_t* context) {
count_for_vasiy[0]++;

 	if (om402.measure_dev == DEVICE_MEAS_EXT) { // Измерение внешним мультиметром
		OM402_ReadMeasurement(&om402);
		for (uint8_t count = 0; count <= COUNT_REPEAT; count++) {
			HAL_StatusTypeDef status = OM402_Exchange(&om402);
			if (status == HAL_OK) {
				OM402_ProcessResponse(&om402, 9);
				FloatToStr(om402.measurement, om402.measure_value, DECIMAL_PLACES);
				timer_meas[1] = HAL_GetTick();
				uint32_t time = timer_meas[1] - timer_meas[0];
				SCPI_ResultCharacters(context, om402.measure_value, strnlen(om402.measure_value, sizeof(om402.measure_value)));
				Convert_and_push_time(context, &time);
				return SCPI_RES_OK;
			}
			HAL_Delay(400);
		}
		SCPI_ErrorPush(context, SCPI_ERROR_CHARACTER_DATA_ERROR);
		return SCPI_RES_ERR;
	} else { // Измерение внутреним мультиметром
		MCP3422_Status status = MCP3422_Start(&mcp3422, MCP3422_CH1);
		HAL_Delay(6);
		status = MCP3422_Poll(&mcp3422);
		if (status == MCP3422_OK) {
			MCP3422_CalculateRessistance(&mcp3422);
			FloatToStr(mcp3422.channels[mcp3422.active_channel].resistance_ohm, mcp3422.measure_value, DECIMAL_PLACES);
			uint32_t time = mcp3422.channels[mcp3422.active_channel].sample_tick - timer_meas[0];
			SCPI_ResultCharacters(context, mcp3422.measure_value, strnlen(mcp3422.measure_value, sizeof(mcp3422.measure_value)));
			Convert_and_push_time(context, &time);
			return SCPI_RES_OK;
		} else
			SCPI_ErrorPush(context, SCPI_ERROR_CHARACTER_DATA_ERROR);
		return SCPI_RES_ERR;
	}
	return SCPI_RES_ERR;
}

scpi_result_t SCPI_CmdStat(scpi_t* context) {
	uint8_t res;
	if (SCPI_Parameter(context, &param, false)) {
		res = atoi(param.ptr);
		if(res > 0 && res < 10) {
			RelayBoard_t *board;
			uint8_t status = 0;
			for (uint8_t i = 0; i < relay_system.board_count; i++) {
				board = &relay_system.boards[i];
				if (board->address == res && board->online) {
					board->cmd = CMD_GET_STATE_RELAY;
					status = 1;
					break;
				}
			}
			if (!status) {
				SCPI_ErrorPush(context, SCPI_ERROR_DATA_TYPE_ERROR);
				return SCPI_RES_ERR;
			}
			if (GetState_Relay(board) == HAL_OK) {
				Convert_data_in_BinTxt(context,board->relay_state);
			}
		}
	}
	return SCPI_RES_OK;
}

scpi_result_t SCPI_CmdInstQ(scpi_t* context) {
	if (om402.measure_dev)
		SCPI_ResultCharacters(context, "ON",sizeof("ON"));
	else
		SCPI_ResultCharacters(context, "OFF",sizeof("OFF"));
	return SCPI_RES_OK;
}

scpi_result_t SCPI_CmdInst(scpi_t* context) {

	if (SCPI_Parameter(context,&param,false)) {
		if (param.type == SCPI_TOKEN_PROGRAM_MNEMONIC) {
			if (param.len < 2 || param.len >3) {
				SCPI_ErrorPush(context, SCPI_ERROR_BLOCK_DATA_ERROR);
				return SCPI_RES_ERR;
			}
			char *result_on = strstr(param.ptr, "ON");
			if (result_on != NULL) {
				om402.measure_dev = DEVICE_MEAS_EXT;
				SWITCH_ON_EXT_MEAS;
				return SCPI_RES_OK;
			}
			char *result_off = strstr(param.ptr, "OFF");
			if (result_off != NULL) {
				SWITCH_ON_INT_MEAS;
				om402.measure_dev = DEVICE_MEAS_INT;
				return SCPI_RES_OK;
			}
			else {
				SCPI_ErrorPush(context, SCPI_ERROR_CHARACTER_DATA_ERROR);
				return SCPI_RES_ERR;
			}
		}
		SCPI_ErrorPush(context, SCPI_ERROR_CHARACTER_DATA_ERROR);
		return SCPI_RES_ERR;
	}
	SCPI_ErrorPush(context, SCPI_ERROR_CHARACTER_DATA_ERROR);
	return SCPI_RES_ERR;
}
scpi_result_t SCPI_CmdCtyp(scpi_t* context) {
	count_for_vasiy[1]++;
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
	count_for_vasiy[2]++;
	SCPI_RegClearBits(context, SCPI_REG_ESR, ESR_OPC);
	uint16_t current_value = 0;
	SCPI_Relay_ClearMask();
	while (SCPI_Parameter(context, &param, false)) {
		if (param.type == SCPI_TOKEN_PROGRAM_EXPRESSION && param.len > 2) {
			if (parse_range_token(&param,CMD_CLOSE)!= HAL_OK) {
				count_for_vasiy[5]++;
				SCPI_ErrorPush(context, SCPI_ERROR_DATA_OUT_OF_RANGE);
				SCPI_Relay_ClearMask();
				return SCPI_RES_ERR;
			}
		}    else {
			current_value = atoi(param.ptr);
			if (SCPI_SetMask(current_value,CMD_CLOSE) != HAL_OK) {
				SCPI_Relay_ClearMask();
				SCPI_ErrorPush(context, SCPI_ERROR_BLOCK_DATA_ERROR);
				return SCPI_RES_ERR;
			}
		}
	}
	RelayMaster_SendCommands(&relay_system);
	RelayMaster_CheckResults(&relay_system);
  	SCPI_CoreOpc(context);
    return SCPI_RES_OK;
}

scpi_result_t SCPI_CmdOpen(scpi_t* context) {
	count_for_vasiy[3]++;
	SCPI_RegClearBits(context, SCPI_REG_ESR, ESR_OPC);
	uint16_t current_value = 0;
	SCPI_Relay_ClearMask();

	while (SCPI_Parameter(context, &param, false)) {
		if (param.type == SCPI_TOKEN_PROGRAM_EXPRESSION && param.len > 2) {
			if (parse_range_token(&param,CMD_OPEN)!= HAL_OK) {
				count_for_vasiy[6]++;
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
			if (SCPI_SetMask(current_value,CMD_OPEN) != HAL_OK) {
				SCPI_Relay_ClearMask();
				SCPI_ErrorPush(context, SCPI_ERROR_BLOCK_DATA_ERROR);
				return SCPI_RES_ERR;
			}
		}
	}
	RelayMaster_SendCommands(&relay_system);
	RelayMaster_CheckResults(&relay_system);
	SCPI_CoreOpc(context);
    return SCPI_RES_OK;
}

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


static HAL_StatusTypeDef parse_range_token (scpi_parameter_t *param,uint8_t cmd) {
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
				if (SCPI_SetMask(i,cmd) != HAL_OK)
					return HAL_ERROR;
			}
		} else {
			relay = atoi(token);
			if (SCPI_SetMask(relay,cmd) != HAL_OK)
				return HAL_ERROR;
		}
		token=strtok(NULL,",");
	}
	return HAL_OK;
}

static HAL_StatusTypeDef SCPI_SetMask(uint16_t value,uint8_t cmd) {
	uint8_t slot;
//	uint8_t number_relay;
	uint16_t number_relay;
	uint8_t index_relay_mask;
	uint8_t bit_relay_mask;

	RelayBoard_t *board;
	slot = value/1000;
	number_relay = value % 1000;

	if (slot == 0 || slot > RELAY_MAX_BOARDS)
		return HAL_ERROR;

	if (number_relay == 0)
		return HAL_ERROR;

	for (uint8_t i = 0; i < relay_system.board_count; i++) {
		board = &relay_system.boards[i];
		if (board->address == slot)
			break;
	}

//	if (!board->detected || !board->online)
//		return HAL_ERROR;

	if (number_relay == 911 || number_relay == 921 )
		return HAL_OK;

	if (number_relay > board->relay_count )
		return HAL_ERROR;

	index_relay_mask = (number_relay -1)/8;
	bit_relay_mask = (number_relay - 1) % 8;

	board->relay_mask[index_relay_mask] |= (1<<bit_relay_mask);
	board -> status = STATUS_SENDING;
	board -> cmd = cmd;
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
	for (uint8_t i = 0; i <= 9; i++) {
		for (int8_t bit = 0; bit <= 7; bit++) {
			binary[pos++] = (data[i] & (1U<<bit)) ? '1':'0';
		}
	}
	SCPI_ResultCharacters(context, binary,sizeof(binary));
	return HAL_OK;
}

static void Convert_and_push_time(scpi_t *context, uint32_t *timer) {
	work_time.hours = *timer/3600000U;
	*timer %= 3600000U;
	work_time.minutes = *timer/60000;
	*timer %= 60000;
	work_time.seconds = *timer/1000;
	work_time.mseconds = *timer%1000;
	char buffer[20] = {0,};
	snprintf(buffer,sizeof(buffer),"%02u:%02u:%02u.%03u",work_time.hours,work_time.minutes,work_time.seconds,work_time.mseconds);
	SCPI_ResultCharacters(context, buffer,sizeof(buffer));
}
