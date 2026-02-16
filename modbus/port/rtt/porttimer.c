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
 * File: $Id: porttimer.c,v 1.60 2013/08/13 15:07:05 Armink $
 */

/* ----------------------- Platform includes --------------------------------*/
#include "port.h"

/* ----------------------- Modbus includes ----------------------------------*/
#include "mb.h"
#include "mbport.h"
#include "main.h"

/* ----------------------- static functions ---------------------------------*/

/* ----------------------- Start implementation -----------------------------*/
BOOL xMBPortTimersInit(USHORT usTimeOut50us) {
 TIM_HandleTypeDef htim;
// TIM_MasterConfigTypeDef sMasterConfig;

 	 __TIM6_CLK_ENABLE();
     HAL_NVIC_SetPriority(TIM6_DAC_IRQn, 12, 0);
     HAL_NVIC_EnableIRQ(TIM6_DAC_IRQn);
     /* Time Base configuration */
     htim.Instance = TIM6;
     htim.Init.Period = (uint32_t)usTimeOut50us - 1;
     htim.Init.Prescaler = (uint32_t)(84000000 / 10000) - 1;    /* TIM6CLK = 84 MHz */
     htim.Init.ClockDivision = 0;
     htim.Init.CounterMode = TIM_COUNTERMODE_UP;
     htim.Init.RepetitionCounter = 0;
     HAL_TIM_Base_Init(&htim);
     return TRUE;
}

void vMBPortTimersEnable(void) {
	TIM6->CNT = 0;
	/* Enable the TIM Counter */
	TIM6->CR1 |= (uint16_t)TIM_CR1_CEN;
	/* Clear the IT pending Bit */
	TIM6->SR = (uint16_t)~TIM_IT_UPDATE;
	/* Enable TIM6 update interrupt */
	TIM6->DIER |= TIM_IT_UPDATE;
}

void vMBPortTimersDisable(void) {
	/* Disable TIM6 update interrupt */
	TIM6->DIER &= (uint16_t)~TIM_IT_UPDATE;
}
/**
  * @brief  This function handles TIM6 interrupt request.
  * @param  None
  * @retval : None
  */
void TIM6_DAC_IRQHandler(void) {
	if (TIM6->SR & TIM_IT_UPDATE) {
		/* Clear TIM6 update interrupt */
		TIM6->SR = ~TIM_IT_UPDATE;
		(void)pxMBPortCBTimerExpired();
     }
}
