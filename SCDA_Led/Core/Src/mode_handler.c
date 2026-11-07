/*
 * mode_handler.c
 *
 *  Created on: Jun 29, 2026
 *      Author: VirtWin10
 */


#include "mode_handler.h"
#include "ws2812.h"



uint8_t Mode_Handler (_State_mode *State_mode, _State_led *State_led) {
	if (State_mode->ready == STATE_READY_WORK  || (State_mode->mode[1] == WORKING_MODE && State_mode->ready == STATE_READY)) {
		if (State_mode->mode[0] == SEQUENCE_MOD)
			Run_mode_sequence(State_mode,State_led);
		else if (State_mode->mode[0] == SINGLE_MOD)
			Run_mode_single(State_mode,State_led);
		else if (State_mode->mode[0] == MULTI_MOD)
			Run_mode_multi(State_mode,State_led);
		else if (State_mode->flag_tst == STATE_READY_WORK && State_mode->mode[0] == SELF_MOD)
				Run_mode_SelfTest(State_mode, State_led);
	}
	return HAL_OK;
}



void Run_mode_sequence(_State_mode *State_mode, _State_led *State_led) {
	if (State_mode->count_SEQ != 0) {
			if (!State_led[State_mode->SEQ[0]].state_check) {
				State_led[State_mode->SEQ[0]].state_check = SOCKET_CHECK;
				State_led[State_mode->SEQ[0]].status = State_mode->status[0];
				State_led[State_mode->SEQ[0]].R = State_mode->collor_led_on >> 16 & 0xFF;
				State_led[State_mode->SEQ[0]].G = State_mode->collor_led_on >> 8 & 0xFF;
				State_led[State_mode->SEQ[0]].B = State_mode->collor_led_on & 0xFF;
				}
			CheckState_MUX(State_led);
			for (uint8_t i = 0; i <= State_mode->current_led; i++) {
				if (State_led[i].state_check == SOCKET_COMPLETE && State_led[i].state_close == SOCKET_OPEN) {
					if (State_mode->status[2] == STATUS_LED_FLASH && State_led[State_mode->SEQ[State_mode->current_led]].status != STATUS_LED_FLASH_ERR) {
						State_led[State_mode->SEQ[i]].status = STATUS_LED_FLASH_ERR;
						State_led[State_mode->SEQ[i]].R = State_mode->collor_err >> 16 & 0xFF;
						State_led[State_mode->SEQ[i]].G = State_mode->collor_err >> 8 & 0xFF;
						State_led[State_mode->SEQ[i]].B = State_mode->collor_err & 0xFF;
					} else if (State_mode->status[2] == STATUS_LED_ON) {
						State_led[State_mode->SEQ[State_mode->current_led]].status = STATUS_LED_ON;
						State_led[State_mode->SEQ[i]].R = State_mode->collor_err >> 16 & 0xFF;
						State_led[State_mode->SEQ[i]].G = State_mode->collor_err >> 8 & 0xFF;
						State_led[State_mode->SEQ[i]].B = State_mode->collor_err & 0xFF;
					}
				} else if (State_mode->current_led > i && State_led[i].state_check >= SOCKET_COMPLETE && State_led[i].state_close == SOCKET_CLOSE) {
					if (State_mode->status[1] == STATUS_LED_FLASH && State_led[State_mode->SEQ[i]].status != STATUS_LED_FLASH_CLOSE ) {
						State_led[State_mode->SEQ[i]].status = STATUS_LED_FLASH_CLOSE;
						State_led[State_mode->SEQ[i]].R = State_mode->collor_led_off >> 16 & 0xFF;
						State_led[State_mode->SEQ[i]].G = State_mode->collor_led_off >> 8 & 0xFF;
						State_led[State_mode->SEQ[i]].B = State_mode->collor_led_off & 0xFF;
					} else if (State_mode->status[1] == STATUS_LED_ON) {
						State_led[State_mode->SEQ[i]].status = STATUS_LED_ON;
						State_led[State_mode->SEQ[i]].R = State_mode->collor_led_off >> 16 & 0xFF;
						State_led[State_mode->SEQ[i]].G = State_mode->collor_led_off >> 8 & 0xFF;
						State_led[State_mode->SEQ[i]].B = State_mode->collor_led_off & 0xFF;
					}
				} else if (State_mode->current_led == i) {
					if (State_led[i].state_check >= SOCKET_CHECK && State_led[i].state_close == SOCKET_CLOSE) {
						State_led[i].state_check = SOCKET_COMPLETE;
						if (State_mode->status[1] == STATUS_LED_FLASH && State_led[State_mode->SEQ[i]].status != STATUS_LED_FLASH_CLOSE ) {
							State_led[State_mode->SEQ[State_mode->current_led]].status = STATUS_LED_FLASH_CLOSE;
							State_led[State_mode->SEQ[i]].R = State_mode->collor_led_off >> 16 & 0xFF;
							State_led[State_mode->SEQ[i]].G = State_mode->collor_led_off >> 8 & 0xFF;
							State_led[State_mode->SEQ[i]].B = State_mode->collor_led_off & 0xFF;
						} else if (State_mode->status[1] == STATUS_LED_ON) {
							State_led[State_mode->SEQ[i]].status = STATUS_LED_ON;
							State_led[State_mode->SEQ[i]].R = State_mode->collor_led_off >> 16 & 0xFF;
							State_led[State_mode->SEQ[i]].G = State_mode->collor_led_off >> 8 & 0xFF;
							State_led[State_mode->SEQ[i]].B = State_mode->collor_led_off & 0xFF;
						}
						if (State_mode->current_led < State_mode->count_SEQ-1)
							State_mode->current_led++;
						else
							State_mode->ready = STATE_READY;
					} else {
						State_led[State_mode->SEQ[State_mode->current_led]].state_check = SOCKET_CHECK;
						if (State_mode->status[0] == STATUS_LED_FLASH && State_led[State_mode->SEQ[i]].status != STATUS_LED_FLASH) {
							State_led[State_mode->SEQ[State_mode->current_led]].status = STATUS_LED_FLASH;
							State_led[State_mode->SEQ[i]].R = State_mode->collor_led_on >> 16 & 0xFF;
							State_led[State_mode->SEQ[i]].G = State_mode->collor_led_on >> 8 & 0xFF;
							State_led[State_mode->SEQ[i]].B = State_mode->collor_led_on & 0xFF;
						} else if (State_mode->status[0] == STATUS_LED_ON) {
							State_led[State_mode->SEQ[State_mode->current_led]].status = STATUS_LED_ON;
							State_led[State_mode->SEQ[i]].R = State_mode->collor_led_on >> 16 & 0xFF;
							State_led[State_mode->SEQ[i]].G = State_mode->collor_led_on >> 8 & 0xFF;
							State_led[State_mode->SEQ[i]].B = State_mode->collor_led_on & 0xFF;
						}
					}
				}
				ws2812_pixel_rgb_to_buf_dma(State_led[State_mode->SEQ[i]].R,State_led[State_mode->SEQ[i]].G,State_led[State_mode->SEQ[i]].B,State_mode->SEQ[i]);
			}
			if (State_mode->mode[1] == FINISH_MODE && State_mode->ready == STATE_READY) {
				ws2812_init();
				ws2812_update();
				memset(State_led, 0, sizeof(State_led));
			} else {
			ws2812_update();
			ws2812_setting_flash(State_led);
			}
	}
}

void Run_mode_single(_State_mode *State_mode, _State_led *State_led) {
	if (State_mode->count_SEQ != 0) {
		if (!State_led[State_mode->SEQ[0]].state_check) {
			State_led[State_mode->SEQ[0]].state_check = SOCKET_CHECK;
			State_led[State_mode->SEQ[0]].status = State_mode->status[0];
			State_led[State_mode->SEQ[0]].R = State_mode->collor_led_on >> 16 & 0xFF;
			State_led[State_mode->SEQ[0]].G = State_mode->collor_led_on >> 8 & 0xFF;
			State_led[State_mode->SEQ[0]].B = State_mode->collor_led_on & 0xFF;
			}
		CheckState_MUX(State_led);
		for (uint8_t i = 0; i <= State_mode->current_led; i++) {
			if (State_led[i].state_check == SOCKET_COMPLETE && State_led[i].state_close == SOCKET_OPEN) {
				if (State_mode->current_led != i)
					State_mode->flag_err = 0;
				State_led[State_mode->SEQ[State_mode->current_led]].status = STATUS_LED_OFF;
				State_mode->current_led = i;
				if (State_mode->status[2] == STATUS_LED_FLASH && State_led[State_mode->SEQ[State_mode->current_led]].status != STATUS_LED_FLASH_ERR) {
					State_led[State_mode->SEQ[State_mode->current_led]].status = STATUS_LED_FLASH_ERR;
					State_led[State_mode->SEQ[i]].R = State_mode->collor_err >> 16 & 0xFF;
					State_led[State_mode->SEQ[i]].G = State_mode->collor_err >> 8 & 0xFF;
					State_led[State_mode->SEQ[i]].B = State_mode->collor_err & 0xFF;
				} else if (State_mode->status[2] == STATUS_LED_ON) {
					State_led[State_mode->SEQ[State_mode->current_led]].status = STATUS_LED_ON;
					State_led[State_mode->SEQ[i]].R = State_mode->collor_err >> 16 & 0xFF;
					State_led[State_mode->SEQ[i]].G = State_mode->collor_err >> 8 & 0xFF;
					State_led[State_mode->SEQ[i]].B = State_mode->collor_err & 0xFF;
				}
				if (!State_mode->flag_err) {
					ws2812_init();
					i = 0;
					State_mode->flag_err = 1;
				}
			} else if (State_mode->current_led > i) {
				if (State_mode->status[1] == STATUS_LED_FLASH && State_led[State_mode->SEQ[i]].status != STATUS_LED_FLASH_CLOSE ) {
					State_led[State_mode->SEQ[i]].status = STATUS_LED_FLASH_CLOSE;
					State_led[State_mode->SEQ[i]].R = State_mode->collor_led_off >> 16 & 0xFF;
					State_led[State_mode->SEQ[i]].G = State_mode->collor_led_off >> 8 & 0xFF;
					State_led[State_mode->SEQ[i]].B = State_mode->collor_led_off & 0xFF;
				} else if (State_mode->status[1] == STATUS_LED_ON) {
					State_led[State_mode->SEQ[State_mode->current_led]].status = STATUS_LED_ON;
					State_led[State_mode->SEQ[i]].R = State_mode->collor_led_off >> 16 & 0xFF;
					State_led[State_mode->SEQ[i]].G = State_mode->collor_led_off >> 8 & 0xFF;
					State_led[State_mode->SEQ[i]].B = State_mode->collor_led_off & 0xFF;
				}
			} else if (State_mode->current_led == i) {
				if (State_led[i].state_check >= SOCKET_CHECK && State_led[i].state_close == SOCKET_CLOSE) {
					State_mode->flag_err = 0;
					State_led[i].state_check = SOCKET_COMPLETE;
					if (State_mode->status[1] == STATUS_LED_FLASH && State_led[State_mode->SEQ[i]].status != STATUS_LED_FLASH_CLOSE ) {
						State_led[State_mode->SEQ[State_mode->current_led]].status = STATUS_LED_FLASH_CLOSE;
						State_led[State_mode->SEQ[i]].R = State_mode->collor_led_off >> 16 & 0xFF;
						State_led[State_mode->SEQ[i]].G = State_mode->collor_led_off >> 8 & 0xFF;
						State_led[State_mode->SEQ[i]].B = State_mode->collor_led_off & 0xFF;
					} else if (State_mode->status[1] == STATUS_LED_ON) {
						State_led[State_mode->SEQ[State_mode->current_led]].status = STATUS_LED_ON;
						State_led[State_mode->SEQ[i]].R = State_mode->collor_led_off >> 16 & 0xFF;
						State_led[State_mode->SEQ[i]].G = State_mode->collor_led_off >> 8 & 0xFF;
						State_led[State_mode->SEQ[i]].B = State_mode->collor_led_off & 0xFF;
					}
					if (State_mode->current_led < State_mode->count_SEQ-1)
						State_mode->current_led++;
					else
						State_mode->ready = STATE_READY;
				} else {
					State_led[State_mode->SEQ[State_mode->current_led]].state_check = SOCKET_CHECK;
					if (State_mode->status[0] == STATUS_LED_FLASH && State_led[State_mode->SEQ[i]].status != STATUS_LED_FLASH) {
						State_led[State_mode->SEQ[State_mode->current_led]].status = STATUS_LED_FLASH;
						State_led[State_mode->SEQ[i]].R = State_mode->collor_led_on >> 16 & 0xFF;
						State_led[State_mode->SEQ[i]].G = State_mode->collor_led_on >> 8 & 0xFF;
						State_led[State_mode->SEQ[i]].B = State_mode->collor_led_on & 0xFF;
					} else if (State_mode->status[0] == STATUS_LED_ON) {
						State_led[State_mode->SEQ[State_mode->current_led]].status = STATUS_LED_ON;
						State_led[State_mode->SEQ[i]].R = State_mode->collor_led_on >> 16 & 0xFF;
						State_led[State_mode->SEQ[i]].G = State_mode->collor_led_on >> 8 & 0xFF;
						State_led[State_mode->SEQ[i]].B = State_mode->collor_led_on & 0xFF;
					}

				}
			}
			ws2812_pixel_rgb_to_buf_dma(State_led[State_mode->SEQ[i]].R,State_led[State_mode->SEQ[i]].G,State_led[State_mode->SEQ[i]].B,State_mode->SEQ[i]);
		}
		if (State_mode->mode[1] == FINISH_MODE && State_mode->ready == STATE_READY) {
			ws2812_init();
			ws2812_update();
			memset(State_led, 0, sizeof(State_led));
		} else {
		ws2812_update();
		ws2812_setting_flash(State_led);
		}
	}
}

void Run_mode_multi(_State_mode *State_mode, _State_led *State_led) {

	if (State_mode->count_SEQ != 0 && (State_mode->mode[1] || State_mode->ready) == 1) {
		uint8_t flag = 0;
		if (!State_led[State_mode->SEQ[0]].state_check) {
			for (uint8_t i = 0; i < State_mode->count_SEQ; i++) {
				State_led[State_mode->SEQ[i]].state_check = SOCKET_CHECK;
				State_led[State_mode->SEQ[i]].status = State_mode->status[0];
				State_led[State_mode->SEQ[i]].R = State_mode->collor_led_on >> 16 & 0xFF;
				State_led[State_mode->SEQ[i]].G = State_mode->collor_led_on >> 8 & 0xFF;
				State_led[State_mode->SEQ[i]].B = State_mode->collor_led_on & 0xFF;
			}
		}
		CheckState_MUX(State_led);
		for (uint8_t i = 0; i < State_mode->count_SEQ; i++) {
			if (State_led[State_mode->SEQ[i]].state_close == SOCKET_CLOSE && State_led[State_mode->SEQ[i]].state_check >= 2) {
				if (State_mode->status[1] == STATUS_LED_ON){
					State_led[State_mode->SEQ[i]].R = State_mode->collor_led_off >> 16 & 0xFF;
					State_led[State_mode->SEQ[i]].G = State_mode->collor_led_off >> 8 & 0xFF;
					State_led[State_mode->SEQ[i]].B = State_mode->collor_led_off & 0xFF;
					State_led[State_mode->SEQ[i]].status = STATUS_LED_ON;
				} else if (State_led[State_mode->SEQ[i]].status != STATUS_LED_FLASH_CLOSE) {
					State_led[State_mode->SEQ[i]].status = STATUS_LED_FLASH_CLOSE;
					State_led[State_mode->SEQ[i]].R = State_mode->collor_led_off >> 16 & 0xFF;
					State_led[State_mode->SEQ[i]].G = State_mode->collor_led_off >> 8 & 0xFF;
					State_led[State_mode->SEQ[i]].B = State_mode->collor_led_off & 0xFF;
				}
				State_led[State_mode->SEQ[i]].state_check = SOCKET_COMPLETE;
				flag++;
			} else if (State_led[State_mode->SEQ[i]].state_close == SOCKET_OPEN && State_led[State_mode->SEQ[i]].state_check == SOCKET_COMPLETE) {
				if (State_mode->status[2] == STATUS_LED_ON){
					State_led[State_mode->SEQ[i]].R = State_mode->collor_err >> 16 & 0xFF;
					State_led[State_mode->SEQ[i]].G = State_mode->collor_err >> 8 & 0xFF;
					State_led[State_mode->SEQ[i]].B = State_mode->collor_err & 0xFF;
					State_led[State_mode->SEQ[i]].status = STATUS_LED_ON;
				} else if (State_led[State_mode->SEQ[i]].status != STATUS_LED_FLASH_ERR) {
					State_led[State_mode->SEQ[i]].status = STATUS_LED_FLASH_ERR;
					State_led[State_mode->SEQ[i]].R = State_mode->collor_err >> 16 & 0xFF;
					State_led[State_mode->SEQ[i]].G = State_mode->collor_err >> 8 & 0xFF;
					State_led[State_mode->SEQ[i]].B = State_mode->collor_err & 0xFF;
				}
			} else {
				if (State_mode->status[0] == STATUS_LED_ON) {
					State_led[State_mode->SEQ[i]].status = STATUS_LED_ON;
					State_led[State_mode->SEQ[i]].R = State_mode->collor_led_on >> 16 & 0xFF;
					State_led[State_mode->SEQ[i]].G = State_mode->collor_led_on >> 8 & 0xFF;
					State_led[State_mode->SEQ[i]].B = State_mode->collor_led_on & 0xFF;
				} else if (State_led[State_mode->SEQ[i]].status != STATUS_LED_FLASH) {
					State_led[State_mode->SEQ[i]].status = STATUS_LED_FLASH;
					State_led[State_mode->SEQ[i]].R = State_mode->collor_led_on >> 16 & 0xFF;
					State_led[State_mode->SEQ[i]].G = State_mode->collor_led_on >> 8 & 0xFF;
					State_led[State_mode->SEQ[i]].B = State_mode->collor_led_on & 0xFF;
				}
			}
			ws2812_pixel_rgb_to_buf_dma(State_led[State_mode->SEQ[i]].R,State_led[State_mode->SEQ[i]].G,State_led[State_mode->SEQ[i]].B,State_mode->SEQ[i]);
		}
		ws2812_setting_flash(State_led);
		ws2812_update();
		if (flag == State_mode->count_SEQ && State_mode->mode[1] == WORKING_MODE)
			State_mode->ready = STATE_READY;
		else if (flag == State_mode->count_SEQ) {
			State_mode->ready = STATE_READY;
			ws2812_init();
			ws2812_update();
		}
	}
}

void Run_mode_SelfTest (_State_mode *State_mode, _State_led *State_led) {
	if (State_mode->flag_tst && State_mode->ready == WORKING_MODE) {
		uint8_t count_socket_close = 0;
		if (!State_led[0].state_check) {
			for (uint8_t i = 0; i < SOCKET_COUNT; i++) {
				State_led[i].state_check = SOCKET_CHECK;
				State_led[i].status = State_mode->status[0];
				State_led[i].R = State_mode->collor_led_on >> 16 & 0xFF;
				State_led[i].G = State_mode->collor_led_on >> 8 & 0xFF;
				State_led[i].B = State_mode->collor_led_on & 0xFF;
			}
		}
		CheckState_MUX(State_led);
		for (uint8_t i = 0; i < SOCKET_COUNT; i++) {
			if (State_led[i].state_close == SOCKET_CLOSE || State_led[i].state_check == SOCKET_COMPLETE) {
				if (State_mode->status[1] <= STATUS_LED_ON){
					State_led[i].R = State_mode->collor_led_off >> 16 & 0xFF;
					State_led[i].G = State_mode->collor_led_off >> 8 & 0xFF;
					State_led[i].B = State_mode->collor_led_off & 0xFF;
					State_led[i].status = STATUS_LED_ON;
				} else if (State_led[i].status != STATUS_LED_FLASH_CLOSE) {
					State_led[i].status = STATUS_LED_FLASH_CLOSE;
					State_led[i].R = State_mode->collor_led_off >> 16 & 0xFF;
					State_led[i].G = State_mode->collor_led_off >> 8 & 0xFF;
					State_led[i].B = State_mode->collor_led_off & 0xFF;
				}
				State_led[i].state_check = SOCKET_COMPLETE;
				count_socket_close++;
			} else {
				if (State_mode->status[0] <= STATUS_LED_ON) {
					State_led[i].status = STATUS_LED_ON;
					State_led[i].R = State_mode->collor_led_on >> 16 & 0xFF;
					State_led[i].G = State_mode->collor_led_on >> 8 & 0xFF;
					State_led[i].B = State_mode->collor_led_on & 0xFF;
				} else if (State_led[i].status != STATUS_LED_FLASH) {
					State_led[i].status = STATUS_LED_FLASH;
					State_led[i].R = State_mode->collor_led_on >> 16 & 0xFF;
					State_led[i].G = State_mode->collor_led_on >> 8 & 0xFF;
					State_led[i].B = State_mode->collor_led_on & 0xFF;
				}
			}
			ws2812_pixel_rgb_to_buf_dma(State_led[i].R,State_led[i].G,State_led[i].B,i);
		}
		ws2812_setting_flash(State_led);
		ws2812_update();
		if (count_socket_close == SOCKET_COUNT) {
			State_mode->flag_tst = STATE_READY;
			State_mode->ready = STATE_READY;
			ws2812_init();
			ws2812_update();
		}
	}
}
