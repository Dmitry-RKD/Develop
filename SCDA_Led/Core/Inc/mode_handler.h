/*
 * mode_handler.h
 *
 *  Created on: Jun 29, 2026
 *      Author: VirtWin10
 */

#ifndef INC_MODE_HANDLER_H_
#define INC_MODE_HANDLER_H_


#include "MUX_74HC4051.h"
#include "Config.h"

uint8_t Mode_Handler(_State_mode *State_mode, _State_led *State_led);

void Run_mode_sequence(_State_mode *State_mode, _State_led *State_led);
void Run_mode_single(_State_mode *State_mode, _State_led *State_led);
void Run_mode_multi(_State_mode *State_mode, _State_led *State_led);
void Run_mode_SelfTest (_State_mode *State_mode, _State_led *State_led);

#endif /* INC_MODE_HANDLER_H_ */
