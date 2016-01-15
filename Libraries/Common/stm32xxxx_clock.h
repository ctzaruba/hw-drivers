/**
  ******************************************************************************
  * @file    stm32xxxx_clock.h
  * @author  Ing. Martin Borýsek
  * @version V1.0.0
  * @date    23. 11. 2015
  * @brief   This file enables clock for various peripherals
  ******************************************************************************/

#ifndef __STM32XXXX_CLOCK_H
#define __STM32XXXX_CLOCK_H

#include "stm32xxxx_hal.h"

#ifdef __cplusplus
 extern "C" {
#endif

void Clock_EnableUsart(UART_HandleTypeDef *huart);
void Clock_EnablePort(GPIO_TypeDef *PORTx);
              
#ifdef __cplusplus
}
#endif

#endif /* __STM32XXXX_CLOCK_H */
