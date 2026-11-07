 /*
 * Modbus.c
 *
 *  Created on: Feb 17, 2026
 *      Author: VirtWin10
 */

#include "Modbus.h"
#include "Relay.h"


Protocol_info_t protocol_data;

void CRC16_modbus(uint8_t *buf, uint8_t len, uint8_t *CRCHigh, uint8_t *CRCLow) {
	uint16_t CRCFull = 0xFFFF;
	for (int pos = 0; pos < len; pos++) {
		CRCFull ^=(uint16_t)buf[pos];
		for (int j = 0; j < 8; j++) {
			if ((CRCFull & 0x0001) == 0)
				CRCFull = (uint16_t)(CRCFull >> 1);
			else {
				CRCFull = (uint16_t)((CRCFull >> 1) ^ 0xA001);
			}
		}
	}
	*CRCHigh = (uint8_t)((CRCFull >> 8) & 0xFF);
	*CRCLow = (uint8_t)(CRCFull & 0xFF);
}

void Protocol_init (void) {
	protocol_data.slave_addr= 0;
	uint8_t bit_read[4] = {0,};
	bit_read[0] = HAL_GPIO_ReadPin(ADR_S0_GPIO_Port, ADR_S0_Pin);
	bit_read[1] = HAL_GPIO_ReadPin(ADR_S1_GPIO_Port, ADR_S1_Pin);
	bit_read[2] = HAL_GPIO_ReadPin(ADR_S2_GPIO_Port, ADR_S2_Pin);
	bit_read[3] = HAL_GPIO_ReadPin(ADR_S3_GPIO_Port, ADR_S3_Pin);
	protocol_data.slave_addr |= (bit_read[0] | (bit_read[1] << 1) | (bit_read[2] << 2) | (bit_read[3] << 3));
	protocol_data.rx_len = 0 ;
}

void Protocol_RxByte(uint8_t byte)
{
    if (protocol_data.rx_len == 0 && byte != protocol_data.slave_addr)
    	return;
    protocol_data.rx_buffer[protocol_data.rx_len++] = byte;
    protocol_data.rx_expected = 1;

}

void Protocol_ProcessCheck(void)
{
	if (protocol_data.rx_len > 0 && protocol_data.rx_expected == 1 && protocol_data.rx_len > 2) {
		uint8_t crc_calc[2];
		CRC16_modbus(protocol_data.rx_buffer, protocol_data.rx_len - 2, &crc_calc[1], &crc_calc[0]);
		if (crc_calc[0] == protocol_data.rx_buffer[protocol_data.rx_len-2] && crc_calc[1] == protocol_data.rx_buffer[protocol_data.rx_len-1]){
			protocol_data.cmd = protocol_data.rx_buffer[1];
			protocol_data.rx_complete++;
			protocol_data.err_cmd = 0;
		} else
			protocol_data.err_cmd =1;
			return;
	}
}


