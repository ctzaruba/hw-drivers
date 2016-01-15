/**
  ******************************************************************************
  * @file    rs485_pinconf.h
  * @author  Ing. Martin Borýsek
  * @brief   This file configures PINS for the whole project
  ******************************************************************************/

#ifndef __RS485_PINCONF_H
#define __RS485_PINCONF_H

#ifdef __cplusplus
 extern "C" {
#endif

#include "stm32xxxx_hal.h"

#ifndef BUSCNT
#define BUSCNT 	2
#endif

#ifndef RS485_USART
#define RS485_USART 	USART1
#endif

#ifndef RS485_PORTRX
#define RS485_PORTRX 	GPIOA
#endif

#ifndef RS485_PORTTX
#define RS485_PORTTX	GPIOA
#endif

#ifndef RS485_PINRX
#define RS485_PINRX 	GPIO_PIN_3
#endif

#ifndef RS485_PINTX
#define RS485_PINTX 	GPIO_PIN_2
#endif

#ifndef RS485_AFRX
#define RS485_AFRX 		GPIO_AF1_USART1
#endif

#ifndef RS485_AFTX
#define RS485_AFTX		GPIO_AF1_USART1
#endif

#ifndef RS485_PORTDIR
#define RS485_PORTDIR 	GPIOB
#endif

#ifndef RS485_PINDIR
#define RS485_PINDIR 	GPIO_PIN_1
#endif

#ifndef RS485_IRQN
#define RS485_IRQN 		USART1_IRQn
#endif

#ifndef RS485_BAUD
#define RS485_BAUD 		115200
#endif

#ifndef RS485_RXCLK_ENABLE
#define RS485_RXCLK_ENABLE __HAL_RCC_GPIOA_CLK_ENABLE()
#endif

#ifndef RS485_TXCLK_ENABLE
#define RS485_TXCLK_ENABLE __HAL_RCC_GPIOA_CLK_ENABLE()
#endif  

#ifndef RS485_DIRCLK_ENABLE
#define RS485_DIRCLK_ENABLE __HAL_RCC_GPIOB_CLK_ENABLE()
#endif 

#ifndef RS485_USARTCLK_ENABLE
#define RS485_USARTCLK_ENABLE __HAL_RCC_USART1_CLK_ENABLE()
#endif

#ifdef __cplusplus
}
#endif

#endif /* __RS485_PINCONF_H */
