/*
 * wizchip_port.c
 *
 *  Created on: Oct 27, 2025
 *      Author: controllerstech
 */

#include "main.h"
#include "wizchip_conf.h"
#include "stdio.h"
#include "string.h"
#include "socket.h"
#include "stdbool.h"
#include "DHCP/dhcp.h"
#include "Config.h"

wiz_NetInfo netInfo = {
    .mac = MAC_ADRES,
    .ip = STATIC_IP,
    .sn = SUBNET_MASK,
    .gw = GATE_WAY,
    .dns = {0,0,0,0},
#if USE_DHCP
	.dhcp = NETINFO_DHCP
#else
    .dhcp = NETINFO_STATIC
#endif
};


/*************************************************   NO Changes After This   ***************************************************************/

#define W5500_CS_LOW()     HAL_GPIO_WritePin(SPI1_OE_GPIO_Port, SPI1_OE_Pin, GPIO_PIN_RESET)
#define W5500_CS_HIGH()    HAL_GPIO_WritePin(SPI1_OE_GPIO_Port, SPI1_OE_Pin, GPIO_PIN_SET)
#define W5500_RST_LOW()    HAL_GPIO_WritePin(RESET_GPIO_Port, RESET_Pin, GPIO_PIN_RESET)
#define W5500_RST_HIGH()   HAL_GPIO_WritePin(RESET_GPIO_Port, RESET_Pin, GPIO_PIN_SET)

int _write(int fd, unsigned char *buf, int len) {
  if (fd == 1 || fd == 2) {
#ifdef DEBUG_INFO
    HAL_UART_Transmit(&huart2, buf, len, 999);
#endif
  }
  return len;
}

// SPI transmit/receive
void W5500_Select(void)   { W5500_CS_LOW(); }
void W5500_Unselect(void) { W5500_CS_HIGH(); }

uint8_t W5500_ReadByte(void)
{
    uint8_t rx;
    uint8_t tx = 0xFF;
    HAL_SPI_TransmitReceive(&W5500_SPI, &tx, &rx, 1, HAL_MAX_DELAY);
    return rx;
}

void W5500_WriteByte(uint8_t byte)
{
    HAL_SPI_Transmit(&W5500_SPI, &byte, 1, HAL_MAX_DELAY);
}

void W5500_ReadBuff (uint8_t* buff, uint16_t len) {
	HAL_SPI_Receive(&W5500_SPI, buff, len, HAL_MAX_DELAY);
}

void W5500_WriteBuff(uint8_t* buff,uint16_t len) {
	HAL_SPI_Transmit(&W5500_SPI, buff, len, HAL_MAX_DELAY);
}

//#if USE_DHCP
volatile bool ip_assigned = false;
#define DHCP_SOCKET   7  // last available socket

uint8_t DHCP_buffer[548];


void Callback_IPAssigned(void) {
    ip_assigned = true;
}

void Callback_IPConflict(void) {
    ip_assigned = false;
}
//#endif


int W5500_Init(void)
{
    uint8_t memsize[2][8] = {{2,2,2,2,2,2,2,2},{2,2,2,2,2,2,2,2}};

    /***** Reset Sequence  *****/
    W5500_RST_LOW();
    HAL_Delay(50);
    W5500_RST_HIGH();
    HAL_Delay(200);

    /***** Register callbacks  *****/
    reg_wizchip_cs_cbfunc(W5500_Select, W5500_Unselect);
    reg_wizchip_spi_cbfunc(W5500_ReadByte, W5500_WriteByte);
    reg_wizchip_spiburst_cbfunc(W5500_ReadBuff, W5500_WriteBuff);

    /***** Initialize the chip  *****/
    if (ctlwizchip(CW_INIT_WIZCHIP, (void*)memsize) == -1){
#ifdef DEBUG_INFO
    	printf("Error while initializing WIZCHIP\r\n");
#endif
    	return -1;
    }
#ifdef DEBUG_INFO
    printf("WIZCHIP Initialized\r\n");
#endif
    /***** check communication by reading Version  *****/
    uint8_t ver = getVERSIONR();
    if (ver != 0x04){
#ifdef DEBUG_INFO
    	printf("Error Communicating with W5500\t Version: 0x%02X\r\n", ver);
#endif
    	return -2;
    }
#ifdef DEBUG_INFO
    printf("Checking Link Status..\r\n");
#endif
 	/*****  CHeck Link Status  *****/
    uint8_t link = PHY_LINK_OFF;
    uint8_t retries = 10;
    while ((link != PHY_LINK_ON) && (retries > 0)){
        ctlwizchip(CW_GET_PHYLINK, &link);
#ifdef DEBUG_INFO
        if (link == PHY_LINK_ON) printf("Link: UP\r\n");
        else printf("Link: DOWN Retrying : %d\r\n", 10-retries);
#endif
        retries--;
        HAL_Delay(500);
    }
    if (link != PHY_LINK_ON){
#ifdef DEBUG_INFO
    	printf ("Link is Down,please reconnect and retry\nExiting Setup..\r\n");
#endif
    	return 3;
    }

	if (netInfo.dhcp == NETINFO_DHCP) {

#ifdef DEBUG_INFO
        printf ("Using DHCP.. Please Wait..\r\n");
    #endif
		setSHAR(netInfo.mac);
		DHCP_init(DHCP_SOCKET, DHCP_buffer);

		reg_dhcp_cbfunc(Callback_IPAssigned, Callback_IPAssigned,
				Callback_IPConflict);

		retries = 20;
		while ((!ip_assigned) && (retries > 0)) {
			DHCP_run();
			HAL_Delay(500);
			retries--;
		}
		if (!ip_assigned) {
			// DHCP Failed, switch to static IP
#ifdef DEBUG_INFO
        	printf ("DHCP Failed, switching to static IP\r\n");
    #endif
			ctlnetwork(CN_SET_NETINFO, (void*) &netInfo);
			netInfo.dhcp = 1;
		} else {
			// if IP is allocated, read it
			getIPfromDHCP(netInfo.ip);
			getGWfromDHCP(netInfo.gw);
			getSNfromDHCP(netInfo.sn);
			getDNSfromDHCP(netInfo.dns);

			// Now apply them to the chip
			ctlnetwork(CN_SET_NETINFO, (void*) &netInfo);
#ifdef DEBUG_INFO
            printf("DHCP IP assigned successfully. IP: %d.%d.%d.%d \r\n",netInfo.ip[0],netInfo.ip[1],netInfo.ip[2],netInfo.ip[3]);
    #endif
		}
	}
    else {
	// use static IP (Not DHCP)
#ifdef DEBUG_INFO
        printf ("Using Static IP: %d.%d.%d.%d \r\n", netInfo.ip[0],netInfo.ip[1],netInfo.ip[2],netInfo.ip[3]);
    #endif
	ctlnetwork(CN_SET_NETINFO, (void*) &netInfo);
    }
	return 0;
}
