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

// zapnutí hodin jednotlivého portu (argument je GPIOA, GPIOB...)
void Clock_EnablePort(GPIO_TypeDef *PORTx);

// zapnutí hodin pro U(S)ART
void Clock_EnableUsart(UART_HandleTypeDef *huart);

#ifdef HAL_SPI_MODULE_ENABLED
// zapnutí hodin pro SPI
void Clock_EnableSPI(SPI_HandleTypeDef *hspi);
#endif
              
#ifdef __cplusplus
}
#endif

#endif /* __STM32XXXX_CLOCK_H */
