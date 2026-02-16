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
 * File: $Id: porttimer_m.c,v 1.60 2013/08/13 15:07:05 Armink add Master Functions$
 */

/* ----------------------- Platform includes --------------------------------*/
#include "port.h"

/* ----------------------- Modbus includes ----------------------------------*/
#include "mb.h"
#include "mb_m.h"
#include "mbport.h"
#include "mbconfig.h"
#include "main.h"

#if MB_MASTER_RTU_ENABLED > 0 || MB_MASTER_ASCII_ENABLED > 0
/* ----------------------- Variables ----------------------------------------*/
static USHORT usT35TimeOut50us;
/* ----------------------- static functions ---------------------------------*/

/* ----------------------- Start implementation -----------------------------*/
BOOL xMBMasterPortTimersInit(USHORT usTimeOut50us) {
 TIM_HandleTypeDef htim;
// TIM_MasterConfigTypeDef sMasterConfig;

     /* backup T35 ticks */
// 	 usT35TimeOut50us = (50 * usTimeOut50us) - 1;
// 	 usT35TimeOut50us = (5 * usTimeOut50us) - 1;
 	 usT35TimeOut50us = usTimeOut50us - 1;
 	 __TIM7_CLK_ENABLE();
     HAL_NVIC_SetPriority(TIM7_IRQn, 12, 0);
     HAL_NVIC_EnableIRQ(TIM7_IRQn);
     /* Time Base configuration */
     htim.Instance = TIM7;
     htim.Init.Period = (uint32_t)usT35TimeOut50us;
     htim.Init.Prescaler = (uint32_t)(84000000 / 10000) - 1;    /* TIM7CLK = 84 MHz */
     htim.Init.ClockDivision = 0;
     htim.Init.CounterMode = TIM_COUNTERMODE_UP;
     htim.Init.RepetitionCounter = 0;
     HAL_TIM_Base_Init(&htim);
     return TRUE;
}

void vMBMasterPortTimersT35Enable(void) {
    /* Set current timer mode, don't change it.*/
    vMBMasterSetCurTimerMode(MB_TMODE_T35);
	/* Reload ARR register */
	TIM7->ARR = usT35TimeOut50us;
	TIM7->EGR = TIM_EGR_UG;
	TIM7->CNT = 0;
	/* Enable the TIM Counter */
	TIM7->CR1 |= (uint16_t)0x0001;
	/* Clear the IT pending Bit */
	TIM7->SR = (uint16_t)~TIM_IT_UPDATE;
	/* Enable TIM7 update interrupt */
	TIM7->DIER |= TIM_IT_UPDATE;
}

void vMBMasterPortTimersConvertDelayEnable(void) {
    /* Set current timer mode, don't change it.*/
    vMBMasterSetCurTimerMode(MB_TMODE_CONVERT_DELAY);
	/* Reload ARR register */
	TIM7->ARR = MB_MASTER_DELAY_MS_CONVERT * 10;
	TIM7->EGR = TIM_EGR_UG;
	TIM7->CNT = 0;
	/* Enable the TIM Counter */
	TIM7->CR1 |= (uint16_t)0x0001;
	/* Clear the IT pending Bit */
	TIM7->SR = (uint16_t)~TIM_IT_UPDATE;
	/* Enable TIM7 update interrupt */
	TIM7->DIER |= TIM_IT_UPDATE;
}

void vMBMasterPortTimersRespondTimeoutEnable(void) {
    /* Set current timer mode, don't change it.*/
    vMBMasterSetCurTimerMode(MB_TMODE_RESPOND_TIMEOUT);
	/* Relaod ARR register */
	TIM7->ARR = MB_MASTER_TIMEOUT_MS_RESPOND * 10;
	TIM7->EGR = TIM_EGR_UG;
	TIM7->CNT = 0;
	/* Enable the TIM Counter */
	TIM7->CR1 |= (uint16_t)0x0001;
	/* Clear the IT pending Bit */
	TIM7->SR = (uint16_t)~TIM_IT_UPDATE;
	/* Enable TIM7 update interrupt */
	TIM7->DIER |= TIM_IT_UPDATE;
}

void vMBMasterPortTimersDisable(void) {
	/* Disable TIM7 update interrupt */
	TIM7->DIER &= (uint16_t)~TIM_IT_UPDATE;
}
/**
  * @brief  This function handles TIM7 interrupt request.
  * @param  None
  * @retval : None
  */
void TIM7_IRQHandler(void) {
	if (TIM7->SR & TIM_IT_UPDATE) {
		/* Clear TIM7 update interrupt */
		TIM7->SR = ~TIM_IT_UPDATE;
		(void)pxMBMasterPortCBTimerExpired();
	}
}
#endif
