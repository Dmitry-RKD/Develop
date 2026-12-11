/*
 * ws2812.c
 *
 *  Created on: 5 июн. 2026 г.
 *      Author: Dmitrii
 */


#include "ws2812.h"


extern uint16_t BUF_DMA [ARRAY_LEN] ;


void ws2812_init(void){
  int i;
  for(i=DELAY_LEN;i<ARRAY_LEN-1;i++)
	  BUF_DMA[i] = LOW;
}

void ws2812_pixel_rgb_to_buf_dma(uint8_t Rpixel, uint8_t Gpixel, uint8_t Bpixel, uint16_t posX) {
	volatile uint16_t i;
	if (posX >= 0 && posX <= 7)
		posX = 7 - (posX );
	else if (posX >= 16 && posX <= 23)
		posX = 23 - (posX - 16);
	else if (posX >= 32 && posX <= 42)
		posX = 42 - (posX - 32);
	posX *= LEDS_GRUP;
	for (uint16_t j = posX; j < posX + LEDS_GRUP; j++) {
		for (i = 0; i < 8; i++) {
			if (BitIsSet(Rpixel,(7-i)) == 1)
				BUF_DMA[DELAY_LEN + j * 24 + i + 8] = HIGH;
			else
				BUF_DMA[DELAY_LEN + j * 24 + i + 8] = LOW;
			if (BitIsSet(Gpixel,(7-i)) == 1)
				BUF_DMA[DELAY_LEN + j * 24 + i + 0] = HIGH;
			else
				BUF_DMA[DELAY_LEN + j * 24 + i + 0] = LOW;
			if (BitIsSet(Bpixel,(7-i)) == 1)
				BUF_DMA[DELAY_LEN + j * 24 + i + 16] = HIGH;
			else
				BUF_DMA[DELAY_LEN + j * 24 + i + 16] = LOW;
		}
	}
}
void ws2812_setting_flash(_State_led *data) {
	static 	int8_t direction = FLASH_TEMP;
	static uint8_t brightness = 0;
	uint8_t original_R = 0;
	uint8_t original_G = 0;
	uint8_t original_B = 0;
	for (uint8_t i = 0; i < SOCKET_COUNT; i++) {
		if (data[i].status < 2)
			continue;

		if (data[i].status == STATUS_LED_FLASH) {
			original_R = State_mode.collor_led_on >> 16 & 0xFF;
			original_G = State_mode.collor_led_on >> 8 & 0xFF;
			original_B = State_mode.collor_led_on & 0xFF;
		} else if (data[i].status == STATUS_LED_FLASH_CLOSE) {
			original_R = State_mode.collor_led_off >> 16 & 0xFF;
			original_G = State_mode.collor_led_off >> 8 & 0xFF;
			original_B = State_mode.collor_led_off & 0xFF;
		} else {
			original_R = State_mode.collor_err >> 16 & 0xFF;
			original_G = State_mode.collor_err >> 8 & 0xFF;
			original_B = State_mode.collor_err & 0xFF;
		}

		data[i].R =((uint16_t)original_R*brightness)/255;
		data[i].G =((uint16_t)original_G*brightness)/255;
		data[i].B =((uint16_t)original_B*brightness)/255;

		ws2812_pixel_rgb_to_buf_dma(data[i].R, data[i].G, data[i].B, i);

		if (direction > 0) {
			if (brightness >= 255 - FLASH_TEMP) {
				brightness = 255;
				direction = -FLASH_TEMP;
			} else
				brightness += FLASH_TEMP;
		} else {
			if (brightness <= FLASH_TEMP) {
				brightness = 0;
				direction = FLASH_TEMP;
			} else
				brightness -= FLASH_TEMP;
		}
	}
}



void ws2812_update (void) {
	HAL_DMA_StateTypeDef state;
	state = HAL_DMA_GetState(&CH_WS2812);
	if (state == HAL_DMA_STATE_BUSY) {
		for (uint8_t i = 0; i < 100; i++) {
			state = HAL_DMA_GetState(&CH_WS2812);
			if (state == HAL_DMA_STATE_READY)
				break;
			HAL_Delay(5);
		}
	}
	if (state != HAL_DMA_STATE_READY)
		return;
	  HAL_TIM_PWM_Start_DMA(&TIM_WS2812,TIM_CH_WS2812,(uint32_t*)&BUF_DMA,ARRAY_LEN);
	  HAL_Delay(20);
}


