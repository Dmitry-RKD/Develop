/*
 * Relay.h
 *
 *  Created on: Mar 12, 2026
 *      Author: Dmitry
 */

#ifndef INC_RELAY_H_
#define INC_RELAY_H_

#include "Config.h"

typedef struct
{
    uint8_t byte;
    uint8_t mask;
} RelayMap_t;



void set_relay_bit(uint8_t *Relay_buffer, uint8_t *number, uint8_t state);

#define RESET_OE_HC595 (HAL_GPIO_WritePin(OE_INV_GPIO_Port, OE_INV_Pin, RESET))
#define SET_OE_HC595 (HAL_GPIO_WritePin(OE_INV_GPIO_Port,OE_INV_Pin,SET))
#define RESET_MR_HC595 (HAL_GPIO_WritePin(SRCLR_INV_GPIO_Port,SRCLR_INV_Pin,RESET))
#define SET_MR_HC595 (HAL_GPIO_WritePin(SRCLR_INV_GPIO_Port,SRCLR_INV_Pin,SET))
#define SET_RCLK_HC595 (HAL_GPIO_WritePin(RCLK_GPIO_Port,RCLK_Pin,SET))
#define RESET_RCLK_HC595 (HAL_GPIO_WritePin(RCLK_GPIO_Port,RCLK_Pin,RESET))


void Relay_Reset(void);
void Set_Relay (uint8_t *data, uint8_t len_data);
void Update_Data (void) ;
void Reverse_relay_bit (uint8_t *data, uint8_t len);

#endif /* INC_RELAY_H_ */
