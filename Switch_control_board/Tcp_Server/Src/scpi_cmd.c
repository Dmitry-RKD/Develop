/*
 * scpi_cmd.c
 *
 *  Created on: Apr 3, 2026
 *      Author: VirtWin10
 */

#include "scpi_cmd.h"
#include "inttypes.h"

#define RELAY_COUNT 72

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
scpi_result_t SCPI_CmdStat(scpi_t* context) {
	;
}
scpi_result_t SCPI_CmdCtyp(scpi_t* context) {
	uint8_t res;
	char buffer[20];
	if (SCPI_Parameter(context, &param, false)) {
		if (param.type == SCPI_TOKEN_DECIMAL_NUMERIC_PROGRAM_DATA) {
			memcpy(buffer, param.ptr, param.len);
			res = atoi(buffer);
			if(res == 1) {
				char buf[60] = {0,};
				sprintf(buf,"Agilent Technologies,34921A,MY12345678,1.00");
	 			SCPI_ResultCharacters(context, buf,sizeof(buf));
			}
		}
		else {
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
	uint8_t number_relay = 0;
	uint8_t slot = 0;
	uint8_t index_relay_mask = 0;
	uint8_t bit_relay_mask = 0;
	char buffer[100] = {0,};
	SCPI_Relay_ClearMask();

	while (SCPI_Parameter(context, &param, false)) {
		if (param.type == SCPI_TOKEN_PROGRAM_EXPRESSION && param.len > 2) {
			if (*(param.ptr+1) == '@')
				memcpy(buffer,param.ptr+2,param.len-2);
			else
				memcpy(buffer,param.ptr+1,param.len-2);
			if (parse_range_token(buffer)!= SCPI_RES_OK) {
				SCPI_ErrorPush(context, SCPI_ERROR_DATA_OUT_OF_RANGE);
				return SCPI_RES_ERR;
			}
		} else if (param.type != SCPI_TOKEN_DECIMAL_NUMERIC_PROGRAM_DATA && param.len > 3){
			SCPI_ErrorPush(context, SCPI_ERROR_DATA_OUT_OF_RANGE);
			return SCPI_RES_ERR;
		 }
			memcpy(buffer, param.ptr, param.len);
			number_relay = atoi(buffer);
			slot = number_relay/1000;
			number_relay%=1000;
			if (number_relay > 0 && number_relay <= RELAY_COUNT && slot <= relay_system.board_count && slot != 0) {
				uint8_t index_relay_mask = (number_relay - 1) / 8;
				uint8_t bit_relay_mask   = (number_relay - 1) % 8;
				relay_system.boards[slot - 1].relay_mask[index_relay_mask] |= (1 << bit_relay_mask);
			} else {
				SCPI_ErrorPush(context, SCPI_ERROR_DATA_OUT_OF_RANGE);
				return SCPI_RES_ERR;
			}
		}
	SCPI_CoreOpc(context);
    return SCPI_RES_OK;
}

scpi_result_t SCPI_CmdOpen(scpi_t* context) {
		uint8_t res;
		char buffer[20];
//		memset(relay_mask,0,sizeof(relay_mask));
//		memset(buffer,0,sizeof(buffer));
//		while (SCPI_Parameter(context, &param, false)) {
//			if (param.type == SCPI_TOKEN_PROGRAM_EXPRESSION && param.len > 2) {
//				if (*(param.ptr+1) == '@')
//					memcpy(buffer,param.ptr+2,param.len-2);
//				else
//					memcpy(buffer,param.ptr+1,param.len-2);
//				if (parse_range_token(buffer,OPEN)!= SCPI_RES_OK) {
//					SCPI_ErrorPush(context, SCPI_ERROR_DATA_OUT_OF_RANGE);
//					return SCPI_RES_ERR;
//				}
//			} else {
//				if (param.len > 3) {
//					SCPI_ErrorPush(context, SCPI_ERROR_DATA_OUT_OF_RANGE);
//					return SCPI_RES_ERR;
//				}
//				memcpy(buffer, param.ptr, param.len);
//				res = atoi(buffer);
//				if (res > 0 && res <= RELAY_COUNT) {
//					set_relay_bit(relay_mask, &res, OPEN);
//				} else {
//					SCPI_ErrorPush(context, SCPI_ERROR_DATA_OUT_OF_RANGE);
//					return SCPI_RES_ERR;
//				}
//			}
//		}
//	 	Reverse_relay_bit(relay_mask, MASK_BUFFER_SIZE);
//	    Set_Relay(relay_mask, MASK_BUFFER_SIZE);
//	    SCPI_CoreOpcQ(context);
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

int16_t parse_range_token (char *buffer) {
	char *token = strtok(buffer, ",");
	while (token != NULL) {
		char *colon = strchr(token, ':');
		if (colon) {
			*colon = '\0';
			uint16_t start = atoi(token);
			uint16_t end = atoi(colon + 1);
			uint8_t slot[2];
			slot[0] = start/1000;
			slot[1] = end/1000;
			start %= 1000;
			end %= 1000;
			if (slot[0] == slot[1]) {
				if (start < end && end <= RELAY_COUNT && start > 0 && slot <= relay_system.board_count && slot != 0 ){
					for (uint16_t relay = start; relay <= end; relay++) {
						uint8_t index_relay_mask = (relay - 1) / 8;
						uint8_t bit_relay_mask   = (relay - 1) % 8;
						relay_system.boards[slot[0] - 1].relay_mask[index_relay_mask] |= (1 << bit_relay_mask);
					}
				}
				else
					return SCPI_ERROR_BLOCK_DATA_ERROR;

			} else
				return SCPI_ERROR_BLOCK_DATA_ERROR;
		} else {
			uint8_t relay;
			relay = atoi(token);
			uint8_t slot = relay/1000;
			relay %= 1000;
			if (relay >= 1 && relay <= RELAY_COUNT && slot <= relay_system.board_count && slot != 0 ) {
				uint8_t index_relay_mask = (relay - 1) / 8;
				uint8_t bit_relay_mask   = (relay - 1) % 8;
				relay_system.boards[slot - 1].relay_mask[index_relay_mask] |= (1 << bit_relay_mask);
			} else
				return SCPI_ERROR_DATA_TYPE_ERROR;
		}
		token=strtok(NULL,",");
	}
	return SCPI_RES_OK;
}

void SCPI_Relay_ClearMask(void) {
    for (uint8_t i = 0; i < relay_system.board_count; i++) {
        memset(relay_system.boards[i].relay_mask,0,sizeof(relay_system.boards[i].relay_mask));
    }
}
