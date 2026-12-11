/*
 * tcp_scpi_server.c
 *
 *  Created on: Aug 10, 2026
 *      Author: VirtWin10
 */



#include "tcp_scpi_server.h"


_tcp tcp ;

scpi_error_t scpi_error_queue_data[SIZE_BUFFER_ERROR];
scpi_t scpi_context;
uint8_t socket_TCP = TCP_SERVER_SOCKET;


//--------------------------------------------------------------------
size_t SCPI_Write(scpi_t * context) {

    int32_t sn = (intptr_t)context->user_context;
    size_t len = (size_t) (tcp.ptr_tx_buf - tcp.tx_buf);
    if (getSn_SR(sn) == SOCK_ESTABLISHED) {
    	tcp.ptr_tx_buf = tcp.tx_buf;
        return send(sn, (uint8_t *)tcp.tx_buf, len);
    }
    return 0;
}
//---------------------------------------------------------------------

//--------------------------------------------------------------------
size_t SCPI_Write_buf(scpi_t * context, const char * data, size_t len) {
	memcpy(tcp.ptr_tx_buf,data,len);
	tcp.ptr_tx_buf = tcp.ptr_tx_buf+len;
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
    .write = SCPI_Write_buf,
	.write_soket = SCPI_Write,
    .control = NULL,
    .flush = NULL,
    .reset = NULL,
};


//**********************************************************************
scpi_command_t scpi_commands[] = {

    {.pattern = "*OPC?", .callback = SCPI_CoreOpcQ,},
	{ .pattern = "*IDN?", .callback = SCPI_CoreIdnQ}, /* Возвращает ИДН оборудования */
    { .pattern = "LED:GROup:STAte", .callback = SCPI_CmdState}, // Принимает аргументы ON/OFF
	{ .pattern = "LED:GROup:STAtus?", .callback = SCPI_CmdStatus},  // Возвращает 2 - последовательность завершена, 1 - в работе, 0 -выключена
	{ .pattern = "LED:GROup:MODE", .callback = SCPI_CmdModde}, // Принимает аргументы 0 - SEQ, 1 - Single, 2 - multi , 3 -self
	{ .pattern = "LED:GROup:MODE?", .callback = SCPI_CmdModdeQ},  // Возвращает текущий режим
	{ .pattern = "LED:GROup:FLASh", .callback = SCPI_CmdFlash}, // 0 - выклеченно, 1 - горение, 2 - мигание
	{ .pattern = "LED:GROup:COLor", .callback = SCPI_CmdGroupColor},  // Принимает 3 аргумента цвета
	{ .pattern = "LED:GROup:COLor?", .callback = SCPI_CmdGroupColorQ},
	{ .pattern = "LED:GROup:SET", .callback = SCPI_CmdGroupSet},
    {.pattern = "SYSTem:ERRor[:NEXT]?", .callback = SCPI_SystemErrorNextQ,},
    {.pattern = "SYSTem:ERRor:COUNt?", .callback = SCPI_SystemErrorCountQ,},
	{ .pattern = "*TST?", .callback = SCPI_CmdTstQ},
	{ .pattern = "*TST", .callback = SCPI_CmdTst},
	{ .pattern = "*RST", .callback = SCPI_CmdReset},
	{ .pattern = "*CLS", .callback = SCPI_CoreCls},
    SCPI_CMD_LIST_END,
};
//***********************************************************************

// LED:GROup:MODE 1 ; LED:GROup:FLASh 1 ; LED:GROup:SET (@1) ; LED:GROup:STAte  ON

HAL_StatusTypeDef tcp_scpi_server_init(void) {
	SCPI_Init(&scpi_context, scpi_commands, &scpi_interface, scpi_units_def,"Granit","LED Panel","SN 0001","SV 0001",
			tcp.scpi_rx_buf, sizeof(tcp.scpi_rx_buf), scpi_error_queue_data,SIZE_BUFFER_ERROR);

	tcp.ptr_tx_buf = tcp.tx_buf;
	scpi_context.user_context = (void*)(uintptr_t)TCP_SERVER_SOCKET; 	// Step 1: Open socket in TCP mode

    if (socket(TCP_SERVER_SOCKET, Sn_MR_TCP, TCP_SERVER_PORT, 0) != TCP_SERVER_SOCKET) {
#ifdef DEBUG_INFO_TCP
        printf("Socket open failed\r\n");
#endif
        return HAL_ERROR;
    }
    // Step 2: Listen for incoming connections
    if (listen(TCP_SERVER_SOCKET) != SOCK_OK) {
#ifdef DEBUG_INFO_TCP
        printf("Socket listen failed\r\n");
#endif
        close(TCP_SERVER_SOCKET);
        return HAL_ERROR;
    }
#ifdef DEBUG_INFO_TCP
    printf("TCP Server listening on port %d\r\n", TCP_SERVER_PORT);
#endif
    return HAL_OK;
}

void run_tcp_scpi_server(void) {
	static int32_t len ;
	static uint8_t status;
    status = getSn_SR(TCP_SERVER_SOCKET);

	switch (status) {
	case SOCK_ESTABLISHED:
		if (getSn_IR(TCP_SERVER_SOCKET) & Sn_IR_CON) {
#ifdef DEBUG_INFO_TCP
			printf("Client connected!\r\n");
#endif
			setSn_IR(TCP_SERVER_SOCKET, Sn_IR_CON);  // clear flag
		}

		// Step 4: Receive data

		uint16_t size = getSn_RX_RSR(TCP_SERVER_SOCKET);
		if (size > 0) {
			len = recv(TCP_SERVER_SOCKET, tcp.rx_buf, sizeof(tcp.rx_buf));
			if (len > 0) {
				tcp.rx_buf[len] = '\0';
				SCPI_Input(&scpi_context, (char*) tcp.rx_buf, len);
			}
		}
		break;

	case SOCK_CLOSE_WAIT:
		disconnect(TCP_SERVER_SOCKET);
		break;

	case SOCK_CLOSED:
		if (socket(TCP_SERVER_SOCKET, Sn_MR_TCP, TCP_SERVER_PORT,
				0) == TCP_SERVER_SOCKET) {
			listen(TCP_SERVER_SOCKET);
		}
		break;
	default:
		break;
	}
}
