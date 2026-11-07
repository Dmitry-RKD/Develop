/*
 * MUX_74HC4051.c
 *
 *  Created on: Jun 15, 2026
 *      Author: VirtWin10
 */

#include "MUX_74HC4051.h"

void CheckState_MUX(_State_led *data) {
	RESET_OE_74HC4051;
	uint8_t count_check_socket = 0;
	uint8_t check_line = 0;
	for (uint8_t i = 0; (i < MUX1_LINE_COUNT && count_check_socket < COUNT_CHECK_SOCKET); i++) {
		Set_Line(1, i);
		if (i < 4)
			check_line = 8;
		else
			check_line = MUX2_LINE_COUNT;

		for (uint8_t j = 0; (j < check_line && count_check_socket < COUNT_CHECK_SOCKET); j++) {
 			Set_Line(2, j);
			data[count_check_socket++].state_close = READ_DATA_MUX();
		}
	}
	SET_OE_74HC4051;
}


void Set_Line(uint8_t mux, uint8_t line) {
	if (mux == 1) {
		switch (line) {
		case 0:
			WRITE_LINE0_MUX1();
			break;
		case 1:
			WRITE_LINE1_MUX1();
			break;
		case 2:
			WRITE_LINE2_MUX1();
			break;
		case 3:
			WRITE_LINE3_MUX1();
			break;
		case 4:
			WRITE_LINE4_MUX1();
			break;
		case 5:
			WRITE_LINE5_MUX1();
			break;
		case 6:
			WRITE_LINE6_MUX1();
			break;
		case 7:
			WRITE_LINE7_MUX1();
			break;
		case 8:
			WRITE_LINE8_MUX1();
			break;
		case 9:
			WRITE_LINE9_MUX1();
			break;
		case 10:
			WRITE_LINE10_MUX1();
			break;
		case 11:
			WRITE_LINE11_MUX1();
			break;
		case 12:
			WRITE_LINE12_MUX1();
			break;
		case 13:
			WRITE_LINE13_MUX1();
			break;
		case 14:
			WRITE_LINE14_MUX1();
			break;
		case 15:
			WRITE_LINE15_MUX1();
			break;
		}
	}
	else if (mux == 2) {
		switch (line) {
		case 7:
			WRITE_LINE0_MUX2();
			break;
		case 6:
			WRITE_LINE1_MUX2();
			break;
		case 5:
			WRITE_LINE2_MUX2();
			break;
		case 4:
			WRITE_LINE3_MUX2();
			break;
		case 3:
			WRITE_LINE4_MUX2();
			break;
		case 2:
			WRITE_LINE5_MUX2();
			break;
		case 1:
			WRITE_LINE6_MUX2();
			break;
		case 0:
			WRITE_LINE7_MUX2();
			break;
		}
	}
}
