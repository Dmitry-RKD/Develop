/*
 * scpi_cmd.c
 *
 *  Created on: Apr 3, 2026
 *      Author: VirtWin10
 */

#include "scpi_cmd.h"
#include "inttypes.h"


scpi_parameter_t param;


/*------------------------------------------------------------------------------------------------------------*/
scpi_result_t SCPI_CmdTst(scpi_t* context) {
	memset(State_led,0,sizeof(State_led));
	State_mode.ready = WORKING_MODE;
	State_mode.mode[0] = SELF_MOD;
	ws2812_init();
	ws2812_update();
	State_mode.flag_tst = WORKING_MODE;
	return SCPI_RES_OK;
}
/*------------------------------------------------------------------------------------------------------------*/
scpi_result_t SCPI_CmdTstQ(scpi_t* context) {
	if (State_mode.flag_tst == STATE_READY) {
		SCPI_ResultMnemonic(context, "2");
		State_mode.flag_tst = 0;
		State_mode.ready = 0;
	}
	else if (State_mode.flag_tst == STATE_READY_WORK)
		SCPI_ResultMnemonic(context, "1");
	else
		SCPI_ResultMnemonic(context, "0");
	return SCPI_RES_OK;
}
/*------------------------------------------------------------------------------------------------------------*/



/*------------------------------------------------------------------------------------------------------------*/
scpi_result_t SCPI_CmdState(scpi_t* context) {
	if (SCPI_Parameter(context, &param, false)) {
		if (param.type == SCPI_TOKEN_PROGRAM_MNEMONIC && param.len >= 2) {
			if (strstr(param.ptr, "ON") != NULL)
			{
				State_mode.ready = STATE_ON;
				SCPI_CoreOpc(context);
				return SCPI_RES_OK;
			} else if (strstr(param.ptr, "OFF") != NULL) {
				State_mode.ready = STATE_OFF;
				SCPI_CoreOpc(context);
				ws2812_init();
				ws2812_update();
				return SCPI_RES_OK;
			}
		}
		SCPI_ErrorPush(context, SCPI_ERROR_CHARACTER_DATA_NOT_ALLOWED);
	}
	return SCPI_RES_ERR;
}

/*------------------------------------------------------------------------------------------------------------*/

scpi_result_t SCPI_CmdStatus(scpi_t* context) {
	if (State_mode.ready == STATE_READY) {
		SCPI_ResultMnemonic(context, "2");
	} else if (State_mode.ready == STATE_READY_WORK)
		SCPI_ResultMnemonic(context, "1");
	else
		SCPI_ResultMnemonic(context, "0");
	return SCPI_RES_OK;
}

/*------------------------------------------------------------------------------------------------------------*/

scpi_result_t SCPI_CmdGroupColor (scpi_t *context) {
	uint32_t color[3] = {0,};
	uint8_t count = 0;
	State_mode.collor_led_on = DEFAULT_COLLOR_ON;
	State_mode.collor_led_off = DEFAULT_COLLOR_OFF;
	State_mode.collor_err = DEFAULT_COLLOR_ERR;
	while (SCPI_Parameter(context, &param, false)) {
		if (param.type == SCPI_TOKEN_HEXNUM && param.len == 6) {
			if (sscanf(param.ptr, "%06X", (int*)color[count]) != 1) {
				SCPI_ErrorPush(context, SCPI_ERROR_BLOCK_DATA_ERROR);
				return SCPI_RES_ERR;
			}
			count++;
		} else if (param.type == SCPI_TOKEN_DECIMAL_NUMERIC_PROGRAM_DATA) {
			if (sscanf(param.ptr, "%d", &color[count]) != 1) {
				SCPI_ErrorPush(context, SCPI_ERROR_BLOCK_DATA_ERROR);
				return SCPI_RES_ERR;
			}
			count++;
		} else if (param.type == SCPI_TOKEN_PROGRAM_EXPRESSION && param.len >= 7) {
			count = sscanf(param.ptr + 2, "%06X,%06X,%06X",&color[0],&color[1],&color[2]);
			if (*(param.ptr + 1) != '@' && !count){
				SCPI_ErrorPush(context, SCPI_ERROR_DATA_OUT_OF_RANGE);
				return SCPI_RES_ERR;
			}
		}

	}
	if (count > 3 || count == 0) {
		SCPI_ErrorPush(context, SCPI_ERROR_BLOCK_DATA_ERROR);
		return SCPI_RES_ERR;
	} else if (count == 3) {
		State_mode.collor_led_on = color[0];
		State_mode.collor_led_off = color[1];
		State_mode.collor_err = color[2];
	} else if (count == 2) {
		State_mode.collor_led_on = color[0];
		State_mode.collor_led_off = color[1];
	} else
		State_mode.collor_led_on = color[0];
	SCPI_CoreOpc(context);
	return SCPI_RES_OK;
}

/*------------------------------------------------------------------------------------------------------------*/

scpi_result_t SCPI_CmdGroupColorQ (scpi_t *context) {
	char buf[19];
	sprintf(buf,"%6X,%6X,%6X",State_mode.collor_led_on,State_mode.collor_led_off,State_mode.collor_err);
	SCPI_ResultCharacters(context, buf, sizeof(buf));
	return SCPI_RES_OK;
}

/*------------------------------------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------------------------------------------*/

scpi_result_t SCPI_CmdModde (scpi_t* context) {
	uint8_t count = 0;
	uint32_t mode[2] = {0,};
	State_mode.mode[0] = STATE_DEFAULT;
	State_mode.mode[1] = STATE_DEFAULT;
	while (SCPI_Parameter(context, &param, false)) {
		if (param.type == SCPI_TOKEN_PROGRAM_EXPRESSION && param.len > 4) {
			if (*(param.ptr + 1) != '@') {
				SCPI_ErrorPush(context, SCPI_ERROR_ILLEGAL_PARAMETER_VALUE);
				return SCPI_RES_ERR;
			}
			count = sscanf(param.ptr+2,"%u,%u",&mode[0],&mode[1]);
			if (!count) {
				SCPI_ErrorPush(context, SCPI_ERROR_DATA_OUT_OF_RANGE);
				return SCPI_RES_ERR;
			}
		} else if (param.type == SCPI_TOKEN_DECIMAL_NUMERIC_PROGRAM_DATA) {
			if (!sscanf(param.ptr, "%u", &mode[count])) {
				SCPI_ErrorPush(context, SCPI_ERROR_ILLEGAL_PARAMETER_VALUE);
				return SCPI_RES_ERR;
			}
			count++;
		}
	}
	if (count > 3 || count == 0) {
		SCPI_ErrorPush(context, SCPI_ERROR_BLOCK_DATA_ERROR);
		return SCPI_RES_ERR;
	} else if (count == 2) {
		State_mode.mode[0] = mode[0];
		State_mode.mode[1] = mode[1];
	} else
		State_mode.mode[0] = mode[0];
	SCPI_CoreOpc(context);
	return SCPI_RES_OK;
}

/*------------------------------------------------------------------------------------------------------------*/

scpi_result_t SCPI_CmdModdeQ (scpi_t *context) {
	char buf[4];
		snprintf(buf,sizeof(buf),"%d,%d",State_mode.mode[0],State_mode.mode[1]);
		SCPI_ResultCharacters(context, buf, sizeof(buf));
		return SCPI_RES_OK;
}


scpi_result_t SCPI_CmdFlash (scpi_t* context) {
	SCPI_CoreOpc(context);
	uint8_t res = 0;
	uint8_t status[3] = {0,};
	uint8_t count = 0;
	State_mode.status[0] = STATUS_DEFAULT;
	State_mode.status[1] = STATUS_DEFAULT;
	State_mode.status[2] = STATUS_DEFAULT;
	while (SCPI_Parameter(context, &param, false)) {
		if (param.type == SCPI_TOKEN_DECIMAL_NUMERIC_PROGRAM_DATA) {
			if (sscanf(param.ptr, "%d", &status[count]) != 1) {
				SCPI_ErrorPush(context, SCPI_ERROR_BLOCK_DATA_ERROR);
				return SCPI_RES_ERR;
			}
			count++;
		} else if (param.type == SCPI_TOKEN_PROGRAM_EXPRESSION && param.len >= 7) {
			count = sscanf(param.ptr + 2, "%06X,%06X,%06X",&status[0],&status[1],&status[2]);
			if (*(param.ptr + 1) != '@' && !count){
				SCPI_ErrorPush(context, SCPI_ERROR_DATA_OUT_OF_RANGE);
				return SCPI_RES_ERR;
			}
		}
	}

	if (count > 3 || count == 0) {
			SCPI_ErrorPush(context, SCPI_ERROR_BLOCK_DATA_ERROR);
			return SCPI_RES_ERR;
		} else if (count == 3) {
			State_mode.status[0] = status[0];
			State_mode.status[1] = status[1];
			State_mode.status[2] = status[2];
		} else if (count == 2) {
			State_mode.status[0] = status[0];
			State_mode.status[1] = status[1];
		} else
			State_mode.status[0] = status[0];
	SCPI_CoreOpc(context);
	return SCPI_RES_OK ;
}


scpi_result_t SCPI_CmdReset(scpi_t* context) {
	SCPI_CoreOpc(context);
	memset(State_led,0,sizeof(State_led));
	memset(&State_mode,0,sizeof(State_mode));
	State_mode.collor_led_on = DEFAULT_COLLOR_ON;
	State_mode.collor_led_off = DEFAULT_COLLOR_OFF;
	State_mode.collor_err = DEFAULT_COLLOR_ERR;
	State_mode.status[0] = STATUS_DEFAULT;
	State_mode.status[1] = STATUS_DEFAULT;
	State_mode.status[2] = STATUS_DEFAULT;
	State_mode.ready = DEFAULT_STATE_READY;
	ws2812_init();
	ws2812_update();
	SCPI_CoreOpc(context);
    return SCPI_RES_OK;
}

scpi_result_t SCPI_CmdGroupSet (scpi_t *context) {
	char buffer[COUNT_CHECK_SOCKET + 5];
	uint8_t numb = 0;
	State_mode.ready = 0;
	State_mode.count_SEQ = 0;
	State_mode.current_led = 0;
	State_mode.flag_err =  0;
	while (SCPI_Parameter(context, &param, false)) {
		if (param.type == SCPI_TOKEN_PROGRAM_EXPRESSION && param.len > 2) {
			if (*(param.ptr + 1) == '@')
				memcpy(buffer, param.ptr + 2, param.len - 2);
			else
				memcpy(buffer, param.ptr + 1, param.len - 2);
			if (parse_range_token_numb(buffer,&State_mode) != SCPI_RES_OK) {
				SCPI_ErrorPush(context, SCPI_ERROR_DATA_OUT_OF_RANGE);
				State_mode.ready = 0;
				State_mode.count_SEQ = 0;
				return SCPI_RES_ERR;
			}
		} else {
			if (param.len > 3) {
				SCPI_ErrorPush(context, SCPI_ERROR_DATA_OUT_OF_RANGE);
				State_mode.ready = 0;
				State_mode.count_SEQ = 0;
				return SCPI_RES_ERR;
			}
			memcpy(buffer, param.ptr, param.len);
			numb = atoi(buffer);
			if (numb > 0 && numb <= COUNT_CHECK_SOCKET) {
				State_mode.SEQ[State_mode.count_SEQ++] = --numb;
			} else {
				SCPI_ErrorPush(context, SCPI_ERROR_DATA_OUT_OF_RANGE);
				State_mode.ready = 0;
				State_mode.count_SEQ = 0;
				return SCPI_RES_ERR;
			}
		}
	}
	memset(State_led,0,sizeof(State_led));
	SCPI_CoreOpc(context);
	return SCPI_RES_OK;
}


int16_t parse_range_token_numb(char *buffer, _State_mode *State_mode) {
	char *token = strtok(buffer, ",");
	while (token != NULL) {
		char *colon = strchr(token, ':');
		if (colon) {
			*colon = '\0';
			uint16_t start = atoi(token);
			uint16_t end = atoi(colon + 1);
			if (start < end && end <= COUNT_CHECK_SOCKET && start > 0) {
				end--;
				start--;
				for (uint8_t i = start; i <= end; i++) {
					State_mode->SEQ[State_mode->count_SEQ++] = i;
				}
			} else
				return SCPI_ERROR_DATA_OUT_OF_RANGE;
		} else {
			uint8_t res;
			res = atoi(token);
			if (res >= 1 && res <= COUNT_CHECK_SOCKET) {
				State_mode->SEQ[State_mode->count_SEQ++] = --res;
			} else
				return SCPI_ERROR_DATA_TYPE_ERROR;
		}
		token = strtok(NULL, ",");
	}
	return SCPI_RES_OK;
}

