/**
  ******************************************************************************
  * @file    quadbus_general.h
  * @author  Ing. Martin Borýsek
  * @version V1.0.0
  * @date    3.8. 2015
  * @brief   This file includes Board Support Package (BSP) driver.
  ******************************************************************************/

#ifndef __QUADBUS_GENERAL_H
#define __QUADBUS_GENERAL_H

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32xxxx_hal.h"
   
typedef enum 
{
	PIN_PA0 = 0,
	PIN_PA1 = 1,
	PIN_PA2 = 2,
	PIN_PA3 = 3,
	PIN_PA4 = 4,
	PIN_PA5 = 5,
	PIN_PA6 = 6,
	PIN_PA7 = 7,    
	PIN_PA9 = 9,
	PIN_PA10 = 10,    
	PIN_PA13 = 13,
	PIN_PA14 = 14,    
	PIN_PB1 = 17
}Pin_TypeDef;

// PINY
#define PINn                             47
                                                                          
#define PA0_PIN                         GPIO_PIN_0
#define PA0_GPIO_PORT                   GPIOA
#define PA0_GPIO_CLK_ENABLE()           __GPIOA_CLK_ENABLE()
#define PA0_GPIO_CLK_DISABLE()          __GPIOA_CLK_DISABLE()

#define PA1_PIN                         GPIO_PIN_1
#define PA1_GPIO_PORT                   GPIOA
#define PA1_GPIO_CLK_ENABLE()           __GPIOA_CLK_ENABLE()
#define PA1_GPIO_CLK_DISABLE()          __GPIOA_CLK_DISABLE()

#define PA2_PIN                         GPIO_PIN_2
#define PA2_GPIO_PORT                   GPIOA
#define PA2_GPIO_CLK_ENABLE()           __GPIOA_CLK_ENABLE()
#define PA2_GPIO_CLK_DISABLE()          __GPIOA_CLK_DISABLE()

#define PA3_PIN                         GPIO_PIN_3
#define PA3_GPIO_PORT                   GPIOA
#define PA3_GPIO_CLK_ENABLE()           __GPIOA_CLK_ENABLE()
#define PA3_GPIO_CLK_DISABLE()          __GPIOA_CLK_DISABLE()

#define PA4_PIN                         GPIO_PIN_4
#define PA4_GPIO_PORT                   GPIOA
#define PA4_GPIO_CLK_ENABLE()           __GPIOA_CLK_ENABLE()
#define PA4_GPIO_CLK_DISABLE()          __GPIOA_CLK_DISABLE()

#define PA5_PIN                         GPIO_PIN_5
#define PA5_GPIO_PORT                   GPIOA
#define PA5_GPIO_CLK_ENABLE()           __GPIOA_CLK_ENABLE()
#define PA5_GPIO_CLK_DISABLE()          __GPIOA_CLK_DISABLE()

#define PA6_PIN                         GPIO_PIN_6
#define PA6_GPIO_PORT                   GPIOA
#define PA6_GPIO_CLK_ENABLE()           __GPIOA_CLK_ENABLE()
#define PA6_GPIO_CLK_DISABLE()          __GPIOA_CLK_DISABLE()

#define PA7_PIN                         GPIO_PIN_7
#define PA7_GPIO_PORT                   GPIOA
#define PA7_GPIO_CLK_ENABLE()           __GPIOA_CLK_ENABLE()
#define PA7_GPIO_CLK_DISABLE()          __GPIOA_CLK_DISABLE()

#define PA9_PIN                         GPIO_PIN_9
#define PA9_GPIO_PORT                   GPIOA
#define PA9_GPIO_CLK_ENABLE()           __GPIOA_CLK_ENABLE()
#define PA9_GPIO_CLK_DISABLE()          __GPIOA_CLK_DISABLE()

#define PA10_PIN                         GPIO_PIN_10
#define PA10_GPIO_PORT                   GPIOA
#define PA10_GPIO_CLK_ENABLE()           __GPIOA_CLK_ENABLE()
#define PA10_GPIO_CLK_DISABLE()          __GPIOA_CLK_DISABLE()

#define PA13_PIN                         GPIO_PIN_13
#define PA13_GPIO_PORT                   GPIOA
#define PA13_GPIO_CLK_ENABLE()           __GPIOA_CLK_ENABLE()
#define PA13_GPIO_CLK_DISABLE()          __GPIOA_CLK_DISABLE()

#define PA14_PIN                         GPIO_PIN_14
#define PA14_GPIO_PORT                   GPIOA
#define PA14_GPIO_CLK_ENABLE()           __GPIOA_CLK_ENABLE()
#define PA14_GPIO_CLK_DISABLE()          __GPIOA_CLK_DISABLE()

#define PB1_PIN                         GPIO_PIN_1
#define PB1_GPIO_PORT                   GPIOB
#define PB1_GPIO_CLK_ENABLE()           __GPIOB_CLK_ENABLE()
#define PB1_GPIO_CLK_DISABLE()          __GPIOB_CLK_DISABLE()

// PIN CLK
#define PINx_GPIO_CLK_ENABLE(__INDEX__)   do{if((__INDEX__) == 0) PA0_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 1) PA1_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 2) PA2_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 3) PA3_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 4) PA4_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 5) PA5_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 6) PA6_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 7) PA7_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 9) PA9_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 10) PA10_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 13) PA13_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 14) PA14_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 17) PB1_GPIO_CLK_ENABLE(); \
										                      } while(0);

#define PINx_GPIO_CLK_DISABLE(__INDEX__)   do{if((__INDEX__) == 0) PA0_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 1) PA1_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 2) PA2_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 3) PA3_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 4) PA4_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 5) PA5_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 6) PA6_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 7) PA7_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 9) PA9_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 10) PA10_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 13) PA13_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 14) PA14_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 17) PB1_GPIO_CLK_DISABLE(); \
										  } while(0);

// TIMER

#define __HAL_RCC_TIMx_CLK_ENABLE(__INDEX__)   do{if((__INDEX__) == TIM2) __HAL_RCC_TIM2_CLK_ENABLE(); else \
												  if((__INDEX__) == TIM3) __HAL_RCC_TIM3_CLK_ENABLE(); else \
												  if((__INDEX__) == TIM4) __HAL_RCC_TIM4_CLK_ENABLE(); else \
												  if((__INDEX__) == TIM5) __HAL_RCC_TIM5_CLK_ENABLE(); else \
												  if((__INDEX__) == TIM6) __HAL_RCC_TIM6_CLK_ENABLE(); else \
												  if((__INDEX__) == TIM7) __HAL_RCC_TIM7_CLK_ENABLE(); else \
												  if((__INDEX__) == TIM9) __HAL_RCC_TIM9_CLK_ENABLE(); else \
												  if((__INDEX__) == TIM10) __HAL_RCC_TIM10_CLK_ENABLE(); else \
												  if((__INDEX__) == TIM11) __HAL_RCC_TIM11_CLK_ENABLE(); \
												} while(0);

#define __HAL_RCC_GPIOx_CLK_ENABLE(__INDEX__)   do{if((__INDEX__) == GPIOA) __HAL_RCC_GPIOA_CLK_ENABLE(); else \
												  if((__INDEX__) == GPIOB) __HAL_RCC_GPIOB_CLK_ENABLE(); else \
												  if((__INDEX__) == GPIOC) __HAL_RCC_GPIOC_CLK_ENABLE(); else \
												  if((__INDEX__) == GPIOD) __HAL_RCC_GPIOD_CLK_ENABLE(); else \
												  if((__INDEX__) == GPIOH) __HAL_RCC_GPIOH_CLK_ENABLE(); \
												} while(0);

void             BSP_PIN_Init(Pin_TypeDef Pin);
void             BSP_PIN_Set(Pin_TypeDef Pin);
void             BSP_PIN_Reset(Pin_TypeDef Pin);
void             BSP_PIN_Toggle(Pin_TypeDef Pin);

#ifdef __cplusplus
}
#endif

#endif /* __QUADBUS_GENERAL_H */
