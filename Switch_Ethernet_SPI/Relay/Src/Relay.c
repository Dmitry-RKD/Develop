/*
 * Relay.c
 *
 *  Created on: Mar 12, 2026
 *      Author: Dmitry
 */
#include "main.h"
#include "Relay.h"
#include "string.h"

uint8_t relay_mask[MASK_BUFFER_SIZE];

const RelayMap_t relay_map[73] =
{
    [1]  = {2, 1<<2},
    [2]  = {2, 1<<3},
    [3]  = {2, 1<<4},
    [4]  = {2, 1<<5},
    [5]  = {2, 1<<6},
    [6]  = {2, 1<<7},
    [7]  = {3, 1},
    [8]  = {3, 1<<1},
    [9]  = {3, 1<<2},
    [10] = {3, 1<<3},
    [11] = {4, 1<<3},
    [12] = {4, 1<<2},
    [13] = {4, 1<<1},
    [14] = {4, 1},
    [15] = {3, 1<<7},
    [16] = {3, 1<<6},
    [17] = {3, 1<<5},
    [18] = {3, 1<<4},
    [19] = {2, 1<<1},
    [20] = {2, 1},
    [21] = {1, 1<<7},
    [22] = {1, 1<<6},
    [23] = {1, 1<<5},
    [24] = {1, 1<<4},
    [25] = {1, 1<<3},
    [26] = {1, 1<<2},
    [27] = {1, 1<<1},
    [28] = {1, 1},
    [29] = {0, 1},
    [30] = {0, 1<<1},
    [31] = {0, 1<<2},
    [32] = {0, 1<<3},
    [33] = {0, 1<<4},
    [34] = {0, 1<<5},
    [35] = {0, 1<<6},
    [36] = {0, 1<<7},
    [37] = {6, 1<<6},
    [38] = {6, 1<<7},
    [39] = {7, 1},
    [40] = {7, 1<<1},
    [41] = {7, 1<<2},
    [42] = {7, 1<<3},
    [43] = {7, 1<<4},
    [44] = {7, 1<<5},
    [45] = {7, 1<<6},
    [46] = {7, 1<<7},
    [47] = {8, 1},
    [48] = {8, 1<<7},
    [49] = {8, 1<<6},
    [50] = {8, 1<<5},
    [51] = {8, 1<<4},
    [52] = {8, 1<<3},
    [53] = {8, 1<<2},
    [54] = {8, 1<<1},
    [55] = {6, 1<<5},
    [56] = {6, 1<<4},
    [57] = {6, 1<<3},
    [58] = {6, 1<<2},
    [59] = {6, 1<<1},
    [60] = {6, 1},
    [61] = {5, 1<<7},
    [62] = {5, 1<<6},
    [63] = {5, 1<<5},
    [64] = {5, 1<<4},
    [65] = {5, 1<<3},
    [66] = {4, 1<<4},
    [67] = {4, 1<<5},
    [68] = {4, 1<<6},
    [69] = {4, 1<<7},
    [70] = {5, 1},
    [71] = {5, 1<<1},
    [72] = {5, 1<<2},
};

void Reverse_relay_bit (uint8_t *data, uint8_t len) {
	for (uint8_t i = 0; i< len/2 ;i++) {
		uint8_t temp = data[i];
		data[i] = data[len-i-1];
		data[len-i-1] = temp;
	}
}

void set_relay_bit(uint8_t *Relay_buffer, uint8_t *number, uint8_t state) {
	if (state == CLOSE)
		Relay_buffer[relay_map[*number].byte] |= relay_map[*number].mask;
	else
		Relay_buffer[relay_map[*number].byte] &= ~relay_map[*number].mask;
}


void Update_Data(void) {
	RESET_RCLK_HC595;
	SET_RCLK_HC595;
	RESET_RCLK_HC595;
}

void Relay_Reset (void) {
	RESET_MR_HC595;
	SET_MR_HC595;
	SET_OE_HC595;
	memset(relay_mask,0x00,sizeof(relay_mask));
	HAL_SPI_Transmit(HC595_SPI, relay_mask, sizeof(relay_mask), DELAY_MS_74HC595);
	HAL_Delay(1);
	Update_Data ();
	RESET_OE_HC595;
	HAL_Delay(1);
	RESET_MR_HC595;
	HAL_Delay(1);
	Update_Data();
	HAL_Delay(1);
	SET_OE_HC595;
	SET_MR_HC595;
}

void Set_Relay (uint8_t *data, uint8_t len_data) {
	HAL_SPI_Transmit(HC595_SPI, data, len_data, DELAY_MS_74HC595);
	Update_Data();
	HAL_Delay(1);
	RESET_OE_HC595;
	HAL_Delay(1);
	RESET_MR_HC595;
	HAL_Delay(1);
	Update_Data();
	HAL_Delay(1);
	SET_OE_HC595;
	SET_MR_HC595;
}



