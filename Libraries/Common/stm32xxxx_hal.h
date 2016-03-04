/**
  ******************************************************************************
  * @file    stm32xxxx_hal.h
  * @author  Ing. Martin Bor�sek
  * @version V1.0.0
  * @date    23. 11. 2015
  * @brief   This file includes all MCUs and their proper HAL drivers
  ******************************************************************************/

#ifndef __STM32XXXX_HAL_H
#define __STM32XXXX_HAL_H

#ifdef __cplusplus
 extern "C" {
#endif

#if defined(STM32L151xD) || defined(STM32L151xDX)
#include "stm32l1xx_hal.h"
#endif

#if defined(STM32F030x6)
#include "stm32f0xx_hal.h"
#endif

#if defined(STM32F205xx)
#include "stm32f2xx_hal.h"
#endif

#if defined(STM32F407xx)
#include "stm32f4xx_hal.h"
#endif

#if defined(STM32F070xB)
#include "stm32f0xx_hal.h"
#endif

#if defined(STM32F070x6)
#include "stm32f0xx_hal.h"
#endif
              
#ifdef __cplusplus
}
#endif

#endif /* __STM32XXXX_HAL_H */
