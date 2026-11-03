/*
 * RS485_protocol.c
 *
 *  Created on: 1 нояб. 2026 г.
 *      Author: Dmitry
 */

#include "RS485_protocol.h"

extern UART_HandleTypeDef huart1;

void RS485_SetTransmitMode(void)
{
    HAL_GPIO_WritePin(
        RS485_DE_RE_GPIO_Port,
        RS485_DE_RE_Pin,
        GPIO_PIN_SET
    );
}

void RS485_SetReceiveMode(void)
{
    HAL_GPIO_WritePin(
        RS485_DE_RE_GPIO_Port,
        RS485_DE_RE_Pin,
        GPIO_PIN_RESET
    );
}

void RS485_Init(void)
{
    RS485_SetReceiveMode();
}

HAL_StatusTypeDef RS485_Transmit(uint8_t *data, uint16_t length, uint32_t timeout)
{
    if (data == NULL || length == 0)
        return HAL_ERROR;

    RS485_SetTransmitMode();

    HAL_StatusTypeDef status =
        HAL_UART_Transmit(&huart1, data, length, timeout);

    if (status == HAL_OK)
    {
        while (__HAL_UART_GET_FLAG(&huart1, UART_FLAG_TC) == RESET)
        {
        }
    }

    RS485_SetReceiveMode();

    return status;
}

HAL_StatusTypeDef RS485_Receive( uint8_t *data, uint16_t length, uint32_t timeout)
{
    if (data == NULL || length == 0)
        return HAL_ERROR;

    RS485_SetReceiveMode();

    return HAL_UART_Receive(
        &huart1,
        data,
        length,
        timeout
    );
}

#define RS485_DE_RE_GPIO_Port    GPIOA
#define RS485_DE_RE_Pin          GPIO_PIN_8
