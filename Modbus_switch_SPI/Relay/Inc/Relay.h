/*
 * Relay.h
 *
 *  Created on: Mar 12, 2026
 *      Author: Dmitry
 */

#ifndef INC_RELAY_H_
#define INC_RELAY_H_

#include "Config.h"
#include "string.h"
#include "Modbus.h"
#include "Relay_map.h"

#define RESET_OE_HC595 (HAL_GPIO_WritePin(OE_INV_GPIO_Port, OE_INV_Pin, RESET))
#define SET_OE_HC595 (HAL_GPIO_WritePin(OE_INV_GPIO_Port,OE_INV_Pin,SET))
#define RESET_MR_HC595 (HAL_GPIO_WritePin(SRCLR_INV_GPIO_Port,SRCLR_INV_Pin,RESET))
#define SET_MR_HC595 (HAL_GPIO_WritePin(SRCLR_INV_GPIO_Port,SRCLR_INV_Pin,SET))
#define SET_RCLK_HC595 (HAL_GPIO_WritePin(RCLK_GPIO_Port,RCLK_Pin,SET))
#define RESET_RCLK_HC595 (HAL_GPIO_WritePin(RCLK_GPIO_Port,RCLK_Pin,RESET))

void Relay_CloseAll(void);
void Relay_init(void);
void Relay_Reset(void);
void Relay_WriteOut (uint8_t *data, uint8_t len_data);
void Update_Data (void) ;
void Reverse_relay_bit (uint8_t *data, uint8_t len);
HAL_StatusTypeDef CMD_set_relay(uint8_t cmd, uint8_t *mask, uint8_t len);
void set_relay_bit(uint8_t *Relay_buffer, uint8_t *number, uint8_t state);
uint8_t Get_state_relay(uint8_t number_relay);
HAL_StatusTypeDef Self_Test_ShiftReg(void);
void Update_statte_relay(uint8_t *relay);



extern uint8_t relay_state[MASK_BUFFER_SIZE];
extern uint8_t relay_outputs[MASK_BUFFER_SIZE];
extern uint32_t relay_count[RELAY_COUNT];
extern uint8_t relay_nuber_state[MASK_BUFFER_SIZE];
#endif /* INC_RELAY_H_ */
