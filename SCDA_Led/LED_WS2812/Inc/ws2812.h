/*
 * ws2812.h
 *
 *  Created on: 5 июн. 2026 г.
 *      Author: Dmitrii
 */

#ifndef INC_WS2812_H_
#define INC_WS2812_H_

#include "Config.h"
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

extern _State_mode State_mode;

void ws2812_init(void);
void ws2812_pixel_rgb_to_buf_dma(uint8_t Rpixel , uint8_t Gpixel, uint8_t Bpixel, uint16_t posX);
void ws2812_setting_flash (_State_led *data);
void ws2812_update (void);
#endif /* INC_WS2812_H_ */
