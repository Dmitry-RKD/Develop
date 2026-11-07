/*
 * scpi_app.c
 *
 *  Created on: Mar 12, 2026
 *      Author: VirtWin10
 */

#include "main.h"
#include "stdio.h"
#include "string.h"
#include "stdlib.h"
#include "socket.h"
#include "wizchip_conf.h"
#include "wizchip_port.h"
#include "Config.h"
#include "scpi/scpi.h"
#include "relay.h"
#include "scpi_app.h"
#include "scpi_cmd.h"



//*********************************************************************

char scpi_input_buffer[SIZE_SCPI_BUFFER];
scpi_error_t scpi_error_queue_data[SIZE_BUFFER_ERROR];
scpi_t scpi_context;
uint8_t rx_buf[SIZE_ETHERNET_BUFFER];

//--------------------------------------------------------------------
size_t SCPI_Write(scpi_t * context, const char * data, size_t len) {

    int32_t sn = (intptr_t)context->user_context;
    if (getSn_SR(sn) == SOCK_ESTABLISHED) {
        return send(sn, (uint8_t *)data, len);
    }
    return 0;
}
//---------------------------------------------------------------------

//---------------------------------------------------------------------
int SCPI_Error(scpi_t * context, int_fast16_t err) {
#ifdef DEBUG_INFO
    printf("SCPI Error: %d\r\n", (int)err);
#endif
    return 0;
}
//---------------------------------------------------------------------


//*********************************************************************
scpi_interface_t scpi_interface = {
    .error = SCPI_Error,
    .write = SCPI_Write,
    .control = NULL,
    .flush = NULL,
    .reset = NULL,
};


//**********************************************************************
scpi_command_t scpi_commands[] = {
	{ .pattern = "ROUTe:CLOSe", .callback = SCPI_CmdClose},
	{ .pattern = "ROUTe:OPEN", .callback = SCPI_CmdOpen},
    {.pattern = "*OPC?", .callback = SCPI_CoreOpc,},
    { .pattern = "*IDN?", .callback = SCPI_CoreIdnQ},
	{ .pattern = "*TST?", .callback = SCPI_TST},
	{ .pattern = "*RST", .callback = SCPI_CmdReset},
	{ .pattern = "*CLS", .callback = SCPI_CoreCls},
    {.pattern = "*OPC", .callback = SCPI_CoreOpcQ,},
    {.pattern = "SYSTem:ERRor[:NEXT]?", .callback = SCPI_SystemErrorNextQ,},
    {.pattern = "SYSTem:ERRor:COUNt?", .callback = SCPI_SystemErrorCountQ,},
	{.pattern = "SYSTem:CTYPe?", .callback = SCPI_CmdCtyp},
	{.pattern = "INST:DMM?", .callback = SCPI_CmdDMM},
	{.pattern = "ROUTe:OPEN:ALL", .callback = SCPI_CmdReset},
    SCPI_CMD_LIST_END,
};
//***********************************************************************

//-----------------------------------------------------------------------
void SCPI_App_Init() {
	SCPI_Init(&scpi_context, scpi_commands, &scpi_interface, scpi_units_def,
			"Ethernet Switch", "Chanel:72", " SERIAL_№ 0001", " SOFTWARE_VERSION 0001",
			scpi_input_buffer, sizeof(scpi_input_buffer), scpi_error_queue_data,SIZE_BUFFER_ERROR);
}
//-----------------------------------------------------------------------

//-----------------------------------------------------------------------
void SCPI_App_Loop(void)
{
    int32_t len;
    uint8_t status;
	scpi_context.user_context = TCP_SERVER_SOCKET;
    // Step 1: Open socket in TCP mode
    if (socket(TCP_SERVER_SOCKET, Sn_MR_TCP, TCP_SERVER_PORT, 0) != TCP_SERVER_SOCKET) {
#ifdef DEBUG_INFO
        printf("Socket open failed\r\n");
#endif
        return;
    }

    // Step 2: Listen for incoming connections
    if (listen(TCP_SERVER_SOCKET) != SOCK_OK) {
#ifdef DEBUG_INFO
        printf("Socket listen failed\r\n");
#endif
        close(TCP_SERVER_SOCKET);
        return;
    }
#ifdef DEBUG_INFO
    printf("TCP Server listening on port %d\r\n", TCP_SERVER_PORT);
#endif
    // Step 3: Loop forever
    while (1) {
        status = getSn_SR(TCP_SERVER_SOCKET);

        switch (status) {
        case SOCK_ESTABLISHED:
            if (getSn_IR(TCP_SERVER_SOCKET) & Sn_IR_CON) {
#ifdef DEBUG_INFO
        0        printf("Client connected!\r\n");
#endif
                setSn_IR(TCP_SERVER_SOCKET, Sn_IR_CON);  // clear flag
            }

            // Step 4: Receive data
            len = recv(TCP_SERVER_SOCKET, rx_buf, sizeof(rx_buf));
            if (len > 0) {
                rx_buf[len] = '\0';
#ifdef DEBUG_INFO
                printf("Received (%ld bytes): %s\r\n", len, rx_buf);
#endif
                SCPI_Input(&scpi_context, (char*)rx_buf, len);


#ifdef DEBUG_INFO
//                // Step 5: Echo data back
                send(TCP_SERVER_SOCKET, rx_buf, len);
#endif
#ifdef DEBUG_INFO
                printf("Echoed back\r\n");
#endif
            }
            break;

        case SOCK_CLOSE_WAIT:
#ifdef DEBUG_INFO
            printf("Client disconnected\r\n");
#endif
            disconnect(TCP_SERVER_SOCKET);
            break;

        case SOCK_CLOSED:
#ifdef DEBUG_INFO
            printf("Socket closed, reopening...\r\n");
#endif
            if (socket(TCP_SERVER_SOCKET, Sn_MR_TCP, TCP_SERVER_PORT, 0) == TCP_SERVER_SOCKET){
                listen(TCP_SERVER_SOCKET);
#ifdef DEBUG_INFO
                printf("TCP Server listening on port %d\r\n", TCP_SERVER_PORT);
#endif
            }
            break;

        default:
            break;
        }

        HAL_Delay(1);
    }
}

