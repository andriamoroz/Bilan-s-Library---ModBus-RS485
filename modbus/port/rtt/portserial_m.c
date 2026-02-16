/*
 * FreeModbus Libary: RT-Thread Port
 * Copyright (C) 2013 Armink <armink.ztl@gmail.com>
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
 *
 * File: $Id: portserial_m.c,v 1.60 2013/08/13 15:07:05 Armink add Master Functions $
 */

#include "port.h"

/* ----------------------- Modbus includes ----------------------------------*/
#include "mb.h"
#include "mbport.h"
#include "mbconfig.h"
#include "main.h"
#include "stm32f4xx_hal_uart.h"
#include "stm32f4_usart.h"

extern UnitSeting_t UnitSeting;
extern UART_HandleTypeDef hRS485;
#if MB_MASTER_RTU_ENABLED > 0 || MB_MASTER_ASCII_ENABLED > 0

extern volatile USHORT usMasterSndBufferCount;
/* ----------------------- Static variables ---------------------------------*/

/* ----------------------- Defines ------------------------------------------*/
/* serial transmit event */
#define EVENT_SERIAL_TRANS_START    (1<<0)

/* ----------------------- static functions ---------------------------------*/
static void prvvUARTTxReadyISR(void);
static void prvvUARTRxISR(void);

/* ----------------------- Start implementation -----------------------------*/
BOOL xMBMasterPortSerialInit(ULONG ulBaudRate, UCHAR ucDataBits, eMBParity eParity, UCHAR ucStopBits) {
	hRS485.Instance      	= RS485;
	HAL_UART_DeInit(&hRS485);
	hRS485.Init.BaudRate	= ulBaudRate;
    switch(ucDataBits)
    {
    	case 8:
    		hRS485.Init.WordLength = UART_WORDLENGTH_8B;
    		break;
    	case 9:
    		hRS485.Init.WordLength = UART_WORDLENGTH_9B;
    		break;
    	default:
    		return FALSE;
    }
    switch(ucStopBits)
    {
    	case 0:
    		hRS485.Init.StopBits = UART_STOPBITS_1;
    		break;
    	case 1:
    		hRS485.Init.StopBits = UART_STOPBITS_2;
    		break;
    	default:
    		return FALSE;
    }
	switch(eParity)
	{
		case MB_PAR_NONE:
			hRS485.Init.Parity = UART_PARITY_NONE;
			break;
		case MB_PAR_EVEN:
			hRS485.Init.Parity = UART_PARITY_EVEN;
			break;
		case MB_PAR_ODD:
			hRS485.Init.Parity = UART_PARITY_ODD;
			break;
		default:
			return FALSE;
	}
	hRS485.Init.HwFlowCtl	= UART_HWCONTROL_NONE;
	hRS485.Init.Mode = UART_MODE_TX_RX;
	hRS485.Init.OverSampling = UART_OVERSAMPLING_8;	//UART_OVERSAMPLING_16;

	HAL_UART_Init(&hRS485);
	USART_ClearITPendingBit(RS485, USART_IT_TXE_OLD);
	USART_ClearITPendingBit(RS485, USART_IT_TC_OLD);
	vMBMasterPortSerialEnable(TRUE, FALSE);
    return TRUE;
}
/**
  * @brief UART MSP Initialization
  *        This function configures the hardware resources used in this example:
  *           - Peripheral's clock enable
  *           - Peripheral's GPIO Configuration
  *           - NVIC configuration for UART interrupt request enable
  * @param huart: UART handle pointer
  * @retval None
  */
void init_RS485_msp(void) {
 GPIO_InitTypeDef  GPIO_InitStruct;

	/* Enable GPIO clock */
 	RS485_RX_CLK_ENABLE();
 	RS485_TX_CLK_ENABLE();
 	RS485_DE_CLK_ENABLE();
 	/* Enable USART2 clock */
 	RS485_CLK_ENABLE();
	/* RS485 DE GPIO pin configuration  */
	GPIO_InitStruct.Pin       = RS485_DE_PIN;
	GPIO_InitStruct.Mode      = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull      = GPIO_PULLDOWN;
	GPIO_InitStruct.Speed     = GPIO_SPEED_FAST;
	HAL_GPIO_Init(RS485_DE_PORT, &GPIO_InitStruct);
	/* UART TX GPIO pin configuration  */
	GPIO_InitStruct.Pin       = RS485_TX_PIN;
	GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
	GPIO_InitStruct.Alternate = RS485_TX_AF;
	HAL_GPIO_Init(RS485_TX_PORT, &GPIO_InitStruct);
	/* UART RX GPIO pin configuration  */
	GPIO_InitStruct.Pin 	  = RS485_RX_PIN;
	GPIO_InitStruct.Alternate = RS485_TX_AF;
	HAL_GPIO_Init(RS485_RX_PORT, &GPIO_InitStruct);
	USART_ITConfig(RS485, USART_IT_RXNE_OLD, ENABLE);
	/* NVIC for USARTx */
	HAL_NVIC_SetPriority(RS485_IRQn, 7, 0);
	HAL_NVIC_EnableIRQ(RS485_IRQn);
}

void vMBMasterPortSerialEnable(BOOL xRxEnable, BOOL xTxEnable) {
uint8_t bt;
    /* If xRXEnable enable serial receive interrupts. If xTxENable enable
     * transmitter empty interrupts.
     */
	if (xRxEnable) {
		RS485_DE_LOW;
		bt = RS485->DR;
	    USART_ITConfig(RS485, USART_IT_RXNE_OLD, ENABLE);
	} else {
	    USART_ITConfig(RS485, USART_IT_RXNE_OLD, DISABLE);
	}
	if (xTxEnable) {
		RS485_DE_HIGH;
	    USART_ITConfig(RS485, USART_IT_TXE_OLD, ENABLE);
	} else {
	    USART_ITConfig(RS485, USART_IT_TXE_OLD, DISABLE);
	}
}

BOOL xMBMasterPortSerialPutByte(CHAR ucByte) {
	if (usMasterSndBufferCount == 1) {
	    USART_ITConfig(RS485, USART_IT_TXE_OLD, DISABLE);
	    USART_ITConfig(RS485, USART_IT_TC_OLD, ENABLE);
	}
	RS485->DR = ucByte;
    return TRUE;
}

BOOL xMBMasterPortSerialGetByte(CHAR *pucByte) {
    *pucByte = RS485->DR;
    return TRUE;
}
/* 
 * Create an interrupt handler for the transmit buffer empty interrupt
 * (or an equivalent) for your target processor. This function should then
 * call pxMBFrameCBTransmitterEmpty( ) which tells the protocol stack that
 * a new character can be sent. The protocol stack will then call 
 * xMBPortSerialPutByte( ) to send the character.
 */
static void prvvUARTTxReadyISR(void) {
	if (UnitSeting.RS485_Port.Config.b.Master) {
		pxMBMasterFrameCBTransmitterEmpty();
	} else {
		pxMBFrameCBTransmitterEmpty();
	}
}
/* 
 * Create an interrupt handler for the receive interrupt for your target
 * processor. This function should then call pxMBFrameCBByteReceived( ). The
 * protocol stack will then call xMBPortSerialGetByte( ) to retrieve the
 * character.
 */
static void prvvUARTRxISR(void) {
	if (UnitSeting.RS485_Port.Config.b.Master) {
		pxMBMasterFrameCBByteReceived();
	} else {
		pxMBFrameCBByteReceived();
	}
}

static uint8_t uByte;

void RS485_IRQHandler(void) {
    if (USART_GetITStatus(RS485, USART_IT_RXNE_OLD) != RESET) {
    	prvvUARTRxISR();
    } else if (USART_GetITStatus(RS485, USART_IT_TXE_OLD) != RESET) {
    	USART_ClearITPendingBit(RS485, USART_IT_TXE_OLD);
    	prvvUARTTxReadyISR();
    } else if (USART_GetITStatus(RS485, USART_IT_TC_OLD) != RESET) {
    	USART_ClearITPendingBit(RS485, USART_IT_TC_OLD);
    	prvvUARTTxReadyISR();
    } else if (USART_GetITStatus(RS485, USART_IT_LBD_OLD) != RESET) {
    	USART_ClearITPendingBit(RS485, USART_IT_LBD_OLD);
    } else {
    	uByte = RS485->DR;
    }
}
#endif
