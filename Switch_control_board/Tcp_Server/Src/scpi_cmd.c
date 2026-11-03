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
	return SCPI_RES_OK;
}
/*------------------------------------------------------------------------------------------------------------*/
scpi_result_t SCPI_CmdTstQ(scpi_t* context) {

	return SCPI_RES_OK;
}
/*------------------------------------------------------------------------------------------------------------*/

scpi_result_t SCPI_CmdClose(scpi_t* context) {
	uint8_t res;
	char buffer[20];
	memset(relay_mask,0,sizeof(relay_mask));
	memset(buffer,0,sizeof(buffer));
	while (SCPI_Parameter(context, &param, false)) {
		if (param.type == SCPI_TOKEN_PROGRAM_EXPRESSION && param.len > 2) {
			if (*(param.ptr+1) == '@')
				memcpy(buffer,param.ptr+2,param.len-2);
			else
				memcpy(buffer,param.ptr+1,param.len-2);
			if (parse_range_token(buffer,CLOSE)!= SCPI_RES_OK) {
				SCPI_ErrorPush(context, SCPI_ERROR_DATA_OUT_OF_RANGE);
				return SCPI_RES_ERR;
			}
		} else {
			if (param.len > 3) {
				SCPI_ErrorPush(context, SCPI_ERROR_DATA_OUT_OF_RANGE);
				return SCPI_RES_ERR;
			}
			memcpy(buffer, param.ptr, param.len);
			res = atoi(buffer);
			if (res > 0 && res <= RELAY_COUNT) {
				set_relay_bit(relay_mask, &res, CLOSE);
			} else {
				SCPI_ErrorPush(context, SCPI_ERROR_DATA_OUT_OF_RANGE);
				return SCPI_RES_ERR;
			}
		}
	}
 	Reverse_relay_bit(relay_mask, MASK_BUFFER_SIZE);
    Set_Relay(relay_mask, MASK_BUFFER_SIZE);
    SCPI_CoreOpcQ(context);
    return SCPI_RES_OK;
}

scpi_result_t SCPI_CmdOpen(scpi_t* context) {
		uint8_t res;
		char buffer[20];
		memset(relay_mask,0,sizeof(relay_mask));
		memset(buffer,0,sizeof(buffer));
		while (SCPI_Parameter(context, &param, false)) {
			if (param.type == SCPI_TOKEN_PROGRAM_EXPRESSION && param.len > 2) {
				if (*(param.ptr+1) == '@')
					memcpy(buffer,param.ptr+2,param.len-2);
				else
					memcpy(buffer,param.ptr+1,param.len-2);
				if (parse_range_token(buffer,OPEN)!= SCPI_RES_OK) {
					SCPI_ErrorPush(context, SCPI_ERROR_DATA_OUT_OF_RANGE);
					return SCPI_RES_ERR;
				}
			} else {
				if (param.len > 3) {
					SCPI_ErrorPush(context, SCPI_ERROR_DATA_OUT_OF_RANGE);
					return SCPI_RES_ERR;
				}
				memcpy(buffer, param.ptr, param.len);
				res = atoi(buffer);
				if (res > 0 && res <= RELAY_COUNT) {
					set_relay_bit(relay_mask, &res, OPEN);
				} else {
					SCPI_ErrorPush(context, SCPI_ERROR_DATA_OUT_OF_RANGE);
					return SCPI_RES_ERR;
				}
			}
		}
	 	Reverse_relay_bit(relay_mask, MASK_BUFFER_SIZE);
	    Set_Relay(relay_mask, MASK_BUFFER_SIZE);
	    SCPI_CoreOpcQ(context);
	    return SCPI_RES_OK;
}

/*------------------------------------------------------------------------------------------------------------*/
scpi_result_t SCPI_CmdState(scpi_t* context) {
	return SCPI_RES_ERR;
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
    return SCPI_RES_OK;
}

int16_t parse_range_token (char *buffer,uint8_t type){
	uint8_t i = 0;
	char *token = strtok(buffer, ",");
	while (token != NULL) {
		char *colon = strchr(token, ':');
		if (colon) {
			*colon = '\0';
			uint16_t start = atoi(token);
			uint16_t end = atoi(colon + 1);
			if (start < end && end <= RELAY_COUNT && start > 0) {
				for (uint8_t i = start; i <= end; i++) {
					relay[i] = i;
					set_relay_bit(relay_mask, &i, type);
				}
			} else
  				return SCPI_ERROR_DATA_TYPE_ERROR;
		} else {
			uint8_t res;
			res = atoi(token);
			if (res >= 1 && res <= 999) {
				relay[i++] = res;
				set_relay_bit(relay_mask, &res, type);
			} else
				return SCPI_ERROR_DATA_TYPE_ERROR;
		}
		token=strtok(NULL,",");
	}
	return SCPI_RES_OK;
}

