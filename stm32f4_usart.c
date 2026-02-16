/**
  ******************************************************************************  
  */ 

/* Includes ------------------------------------------------------------------*/
#include <stm32f4xx.h>

/* Private define ------------------------------------------------------------*/

/*!< USART CR1 register clear Mask ((~(uint16_t)0xE9F3)) */
#define CR1_CLEAR_MASK            ((uint16_t)(USART_CR1_M | USART_CR1_PCE | \
                                              USART_CR1_PS | USART_CR1_TE | \
                                              USART_CR1_RE))

/*!< USART CR2 register clock bits clear Mask ((~(uint16_t)0xF0FF)) */
#define CR2_CLOCK_CLEAR_MASK      ((uint16_t)(USART_CR2_CLKEN | USART_CR2_CPOL | \
                                              USART_CR2_CPHA | USART_CR2_LBCL))

/*!< USART CR3 register clear Mask ((~(uint16_t)0xFCFF)) */
#define CR3_CLEAR_MASK            ((uint16_t)(USART_CR3_RTSE | USART_CR3_CTSE))

/*!< USART Interrupts mask */
#define IT_MASK                   ((uint16_t)0x001F)

/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Private functions ---------------------------------------------------------*/

/**
  * @brief  Enables or disables the specified USART interrupts.
  * @param  USARTx: where x can be 1, 2, 3, 4, 5, 6, 7 or 8 to select the USART or 
  *         UART peripheral.
  * @param  USART_IT: specifies the USART interrupt sources to be enabled or disabled.
  *          This parameter can be one of the following values:
  *            @arg USART_IT_CTS:  CTS change interrupt
  *            @arg USART_IT_LBD:  LIN Break detection interrupt
  *            @arg USART_IT_TXE:  Transmit Data Register empty interrupt
  *            @arg USART_IT_TC:   Transmission complete interrupt
  *            @arg USART_IT_RXNE: Receive Data register not empty interrupt
  *            @arg USART_IT_IDLE: Idle line detection interrupt
  *            @arg USART_IT_PE:   Parity Error interrupt
  *            @arg USART_IT_ERR:  Error interrupt(Frame error, noise error, overrun error)
  * @param  NewState: new state of the specified USARTx interrupts.
  *          This parameter can be: ENABLE or DISABLE.
  * @retval None
  */
void USART_ITConfig(USART_TypeDef* USARTx, uint16_t USART_IT, FunctionalState NewState) {
 uint32_t usartreg = 0x00, itpos = 0x00, itmask = 0x00;
 uint32_t usartxbase = 0x00;
    
  	  usartxbase = (uint32_t)USARTx;
  	  /* Get the USART register index */
  	  usartreg = (((uint8_t)USART_IT) >> 0x05);
  	  /* Get the interrupt position */
  	  itpos = USART_IT & IT_MASK;
  	  itmask = (((uint32_t)0x01) << itpos);
    
  	  if (usartreg == 0x01) {/* The IT is in CR1 register */
  		  usartxbase += 0x0C;
  	  } else if (usartreg == 0x02) {/* The IT is in CR2 register */
  		  usartxbase += 0x10;
  	  } else {/* The IT is in CR3 register */
  		  usartxbase += 0x14;
  	  }
  	  if (NewState != DISABLE) {
  		  *(__IO uint32_t*)usartxbase  |= itmask;
  	  } else {
  		  *(__IO uint32_t*)usartxbase &= ~itmask;
  	  }
}

/**
  * @brief  Checks whether the specified USART interrupt has occurred or not.
  * @param  USARTx: where x can be 1, 2, 3, 4, 5, 6, 7 or 8 to select the USART or 
  *         UART peripheral.
  * @param  USART_IT: specifies the USART interrupt source to check.
  *          This parameter can be one of the following values:
  *            @arg USART_IT_CTS:  CTS change interrupt (not available for UART4 and UART5)
  *            @arg USART_IT_LBD:  LIN Break detection interrupt
  *            @arg USART_IT_TXE:  Transmit Data Register empty interrupt
  *            @arg USART_IT_TC:   Transmission complete interrupt
  *            @arg USART_IT_RXNE: Receive Data register not empty interrupt
  *            @arg USART_IT_IDLE: Idle line detection interrupt
  *            @arg USART_IT_ORE_RX : OverRun Error interrupt if the RXNEIE bit is set
  *            @arg USART_IT_ORE_ER : OverRun Error interrupt if the EIE bit is set  
  *            @arg USART_IT_NE:   Noise Error interrupt
  *            @arg USART_IT_FE:   Framing Error interrupt
  *            @arg USART_IT_PE:   Parity Error interrupt
  * @retval The new state of USART_IT (SET or RESET).
  */
ITStatus USART_GetITStatus(USART_TypeDef* USARTx, uint16_t USART_IT) {
 uint32_t bitpos = 0x00, itmask = 0x00, usartreg = 0x00;
 ITStatus bitstatus = RESET;
    
  	  /* Get the USART register index */
  	  usartreg = (((uint8_t)USART_IT) >> 0x05);
  	  /* Get the interrupt position */
  	  itmask = USART_IT & IT_MASK;
  	  itmask = (uint32_t)0x01 << itmask;
  	  if (usartreg == 0x01) {/* The IT  is in CR1 register */
  		  itmask &= USARTx->CR1;
  	  } else if (usartreg == 0x02) {/* The IT  is in CR2 register */
  		  itmask &= USARTx->CR2;
  	  } else {/* The IT  is in CR3 register */
  		  itmask &= USARTx->CR3;
  	  }
  	  bitpos = USART_IT >> 0x08;
  	  bitpos = (uint32_t)0x01 << bitpos;
  	  bitpos &= USARTx->SR;
  	  if ((itmask != (uint16_t)RESET)&&(bitpos != (uint16_t)RESET)) {
  		  bitstatus = SET;
  	  } else {
  		  bitstatus = RESET;
  	  }
  	  return bitstatus;
}

/**
  * @brief  Clears the USARTx's interrupt pending bits.
  * @param  USARTx: where x can be 1, 2, 3, 4, 5, 6, 7 or 8 to select the USART or 
  *         UART peripheral.
  * @param  USART_IT: specifies the interrupt pending bit to clear.
  *          This parameter can be one of the following values:
  *            @arg USART_IT_CTS:  CTS change interrupt (not available for UART4 and UART5)
  *            @arg USART_IT_LBD:  LIN Break detection interrupt
  *            @arg USART_IT_TC:   Transmission complete interrupt. 
  *            @arg USART_IT_RXNE: Receive Data register not empty interrupt.
  *
  * @note   PE (Parity error), FE (Framing error), NE (Noise error), ORE (OverRun 
  *          error) and IDLE (Idle line detected) pending bits are cleared by 
  *          software sequence: a read operation to USART_SR register 
  *          (USART_GetITStatus()) followed by a read operation to USART_DR register 
  *          (USART_ReceiveData()).
  * @note   RXNE pending bit can be also cleared by a read to the USART_DR register 
  *          (USART_ReceiveData()).
  * @note   TC pending bit can be also cleared by software sequence: a read 
  *          operation to USART_SR register (USART_GetITStatus()) followed by a write 
  *          operation to USART_DR register (USART_SendData()).
  * @note   TXE pending bit is cleared only by a write to the USART_DR register 
  *          (USART_SendData()).
  *  
  * @retval None
  */
void USART_ClearITPendingBit(USART_TypeDef* USARTx, uint16_t USART_IT) {
 uint16_t bitpos = 0x00, itmask = 0x00;
    
  	  bitpos = USART_IT >> 0x08;
  	  itmask = ((uint16_t)0x01 << (uint16_t)bitpos);
  	  USARTx->SR = (uint16_t)~itmask;
}

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
