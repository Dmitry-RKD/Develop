/*
 * Relay.c
 *
 *  Created on: Mar 12, 2026
 *      Author: Dmitry
 */
#include "main.h"
#include "Relay.h"
#include "string.h"

uint8_t relay_state[MASK_BUFFER_SIZE] = {0,};
uint8_t relay_outputs[MASK_BUFFER_SIZE] = {0,};
uint8_t relay_nuber_state[MASK_BUFFER_SIZE] = {0,};
uint32_t relay_count[RELAY_COUNT] = {0,};

void Relay_mask_apply (uint8_t cmd);
void Update_statte_relay(uint8_t *relay);

void Reverse_relay_bit (uint8_t *data, uint8_t len) {
	for (uint8_t i = 0; i< len/2 ;i++) {
		uint8_t temp = data[i];
		data[i] = data[len-i-1];
		data[len-i-1] = temp;
	}
}

void set_relay_bit(uint8_t *Relay_buffer, uint8_t *number, uint8_t state) {
	if (state == CMD_CLOSE)
		Relay_buffer[relay_map[*number].byte] |= relay_map[*number].mask;
	else
		Relay_buffer[relay_map[*number].byte] &= ~relay_map[*number].mask;
}

uint8_t Get_state_relay(uint8_t number_relay) {
	uint8_t result = relay_outputs[relay_map[number_relay].byte] & (relay_map[number_relay].mask);
	return result;
}

void Update_Data(void) {
	RESET_RCLK_HC595;
	SET_RCLK_HC595;
	RESET_RCLK_HC595;
}

void Relay_Reset (void) {
	RESET_MR_HC595;
	SET_MR_HC595;
	HAL_Delay(1);
	Update_Data ();
	RESET_OE_HC595;
	HAL_Delay(1);
	SET_OE_HC595;
	SET_MR_HC595;
}

void Relay_WriteOut (uint8_t *data, uint8_t len_data) {
	HAL_SPI_Transmit(HC595_SPI, data, len_data, DELAY_MS_74HC595);
	Update_Data();
	HAL_Delay(1);
	RESET_OE_HC595;
	HAL_Delay(1);
//	SET_OE_HC595;
	RESET_MR_HC595;
	HAL_Delay(1);
	SET_MR_HC595;
}

void Relay_init(void) {
	memset(relay_outputs,0,sizeof(relay_outputs));
	memset(relay_state,0,sizeof(relay_state));
	Relay_Reset();
}

HAL_StatusTypeDef CMD_set_relay(uint8_t cmd, uint8_t *mask, uint8_t len) {
	uint8_t byte = 0;
	uint8_t number = 0;
	uint8_t result = 0;
	if (cmd == CMD_CLOSE)
		memset(relay_state,0,sizeof(relay_state));
	else
		memset(relay_state,0xFF,sizeof(relay_state));
	for (uint8_t i = 0; i < len-2; i++) {
		byte = mask[i];
		for (uint8_t j = 0; j <= 7; j++) {
			result = byte & (1<<j);
			if (result != 0) {
				set_relay_bit(relay_state,&number,cmd);
				result = Get_state_relay(number);
				if (cmd == CMD_CLOSE && result)
					relay_count[number]++;
			}
			number++;
		}
	}
	Relay_mask_apply(cmd);
	Relay_WriteOut(relay_outputs, sizeof(relay_state));
	return HAL_OK;
}

void Relay_mask_apply (uint8_t cmd) {
	if (cmd == CMD_CLOSE) {
		for (uint8_t i = 0; i < sizeof(relay_state); i++)
			relay_outputs[i] |= relay_state[i];
	}else {
		for (uint8_t i = 0; i < sizeof(relay_state); i++)
			relay_outputs[i] &= relay_state[i];
	}
}

void Update_statte_relay(uint8_t *relay) {
	uint8_t index = 0;
	uint8_t mask = 0;
	uint8_t count = 0;
	for (uint8_t i = 0; i < MASK_BUFFER_SIZE; i++) {
		for (uint8_t j = 0; j < 8; j++) {
			index = relay_map[count].byte;
			mask = relay_map[count].mask;
//			relay_nuber_state[i] = (relay_nuber_state[i] & ~(1 << j))|((relay_outputs[index] >> mask) & 1) << j;
			relay_nuber_state[i] =  (relay_outputs[index] & mask) ? relay_nuber_state[i]|(1<<j) : relay_nuber_state[i]&~(1<<j);
			if (count == RELAY_COUNT-1)
				return ;
			count++;
		}
	}
}

HAL_StatusTypeDef Self_Test_ShiftReg(void) {
	RESET_MR_HC595;
	SET_MR_HC595;
	SET_OE_HC595;
	uint8_t receive = 0;
	memset(relay_state, 0x00, sizeof(relay_state));
	relay_state[0] = 0xAA;
	HAL_SPI_Transmit(HC595_SPI, relay_state, sizeof(relay_state),DELAY_MS_74HC595);
	HAL_SPI_TransmitReceive(HC595_SPI, &relay_state[2], &receive,sizeof(receive), DELAY_MS_74HC595);
	if (receive == 0xAA) {
		RESET_MR_HC595;
		SET_MR_HC595;
		return HAL_OK;
	} else {
		RESET_MR_HC595;
		SET_MR_HC595;
		return HAL_ERROR;
	}
}
