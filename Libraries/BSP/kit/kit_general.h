/**
  ******************************************************************************
  * @file    kit_sd.h
  * @author  Ing. Martin Borýsek
  * @version V1.0.0
  * @date    3.8. 2015
  * @brief   This file includes Board Support Package (BSP) driver.
  ******************************************************************************/

#ifndef __KIT_GENERAL_H
#define __KIT_GENERAL_H

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32l1xx_hal.h"
   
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
	PIN_PA8 = 8,
	PIN_PA9 = 9,
	PIN_PA10 = 10,
	PIN_PA11 = 11,
	PIN_PA12 = 12,
	PIN_PA13 = 13,
	PIN_PA14 = 14,
	PIN_PA15 = 15,
	PIN_PB0 = 16,
	PIN_PB1 = 17,
	PIN_PB2 = 18,
	PIN_PB3 = 19,
	PIN_PB4 = 20,
	PIN_PB5 = 21,
	PIN_PB6 = 22,
	PIN_PB7 = 23,
	PIN_PB8 = 24,
	PIN_PB9 = 25,
	PIN_PB10 = 26,
	PIN_PB11 = 27,
	PIN_PB12 = 28,
	PIN_PB13 = 29,
	PIN_PB14 = 30,
	PIN_PB15 = 31,
	PIN_PC0 = 32,
	PIN_PC1 = 33,
	PIN_PC2 = 34,
	PIN_PC3 = 35,
	PIN_PC4 = 36,
	PIN_PC5 = 37,
	PIN_PC6 = 38,
	PIN_PC7 = 39,
	PIN_PC8 = 40,
	PIN_PC9 = 41,
	PIN_PC10 = 42,
	PIN_PC11 = 43,
	PIN_PC12 = 44,
	PIN_PC13 = 45,
	PIN_PD2 = 46
}Pin_TypeDef;

typedef enum
{  
  BUTTON_USR = 0,
}Button_TypeDef;

typedef enum 
{  
  BUTTON_MODE_GPIO = 0,
  BUTTON_MODE_EXTI = 1
}ButtonMode_TypeDef;

typedef enum 
{
  RS485 = 0,
  FTDI = 1
}COM_TypeDef;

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

#define PA8_PIN                         GPIO_PIN_8
#define PA8_GPIO_PORT                   GPIOA
#define PA8_GPIO_CLK_ENABLE()           __GPIOA_CLK_ENABLE()
#define PA8_GPIO_CLK_DISABLE()          __GPIOA_CLK_DISABLE()

#define PA9_PIN                         GPIO_PIN_9
#define PA9_GPIO_PORT                   GPIOA
#define PA9_GPIO_CLK_ENABLE()           __GPIOA_CLK_ENABLE()
#define PA9_GPIO_CLK_DISABLE()          __GPIOA_CLK_DISABLE()

#define PA10_PIN                         GPIO_PIN_10
#define PA10_GPIO_PORT                   GPIOA
#define PA10_GPIO_CLK_ENABLE()           __GPIOA_CLK_ENABLE()
#define PA10_GPIO_CLK_DISABLE()          __GPIOA_CLK_DISABLE()

#define PA11_PIN                         GPIO_PIN_11
#define PA11_GPIO_PORT                   GPIOA
#define PA11_GPIO_CLK_ENABLE()           __GPIOA_CLK_ENABLE()
#define PA11_GPIO_CLK_DISABLE()          __GPIOA_CLK_DISABLE()

#define PA12_PIN                         GPIO_PIN_12
#define PA12_GPIO_PORT                   GPIOA
#define PA12_GPIO_CLK_ENABLE()           __GPIOA_CLK_ENABLE()
#define PA12_GPIO_CLK_DISABLE()          __GPIOA_CLK_DISABLE()

#define PA13_PIN                         GPIO_PIN_13
#define PA13_GPIO_PORT                   GPIOA
#define PA13_GPIO_CLK_ENABLE()           __GPIOA_CLK_ENABLE()
#define PA13_GPIO_CLK_DISABLE()          __GPIOA_CLK_DISABLE()

#define PA14_PIN                         GPIO_PIN_14
#define PA14_GPIO_PORT                   GPIOA
#define PA14_GPIO_CLK_ENABLE()           __GPIOA_CLK_ENABLE()
#define PA14_GPIO_CLK_DISABLE()          __GPIOA_CLK_DISABLE()

#define PA15_PIN                         GPIO_PIN_15
#define PA15_GPIO_PORT                   GPIOA
#define PA15_GPIO_CLK_ENABLE()           __GPIOA_CLK_ENABLE()
#define PA15_GPIO_CLK_DISABLE()          __GPIOA_CLK_DISABLE()

#define PB0_PIN                         GPIO_PIN_0
#define PB0_GPIO_PORT                   GPIOB
#define PB0_GPIO_CLK_ENABLE()           __GPIOB_CLK_ENABLE()
#define PB0_GPIO_CLK_DISABLE()          __GPIOB_CLK_DISABLE()

#define PB1_PIN                         GPIO_PIN_1
#define PB1_GPIO_PORT                   GPIOB
#define PB1_GPIO_CLK_ENABLE()           __GPIOB_CLK_ENABLE()
#define PB1_GPIO_CLK_DISABLE()          __GPIOB_CLK_DISABLE()

#define PB2_PIN                         GPIO_PIN_2
#define PB2_GPIO_PORT                   GPIOB
#define PB2_GPIO_CLK_ENABLE()           __GPIOB_CLK_ENABLE()
#define PB2_GPIO_CLK_DISABLE()          __GPIOB_CLK_DISABLE()

#define PB3_PIN                         GPIO_PIN_3
#define PB3_GPIO_PORT                   GPIOB
#define PB3_GPIO_CLK_ENABLE()           __GPIOB_CLK_ENABLE()
#define PB3_GPIO_CLK_DISABLE()          __GPIOB_CLK_DISABLE()

#define PB4_PIN                         GPIO_PIN_4
#define PB4_GPIO_PORT                   GPIOB
#define PB4_GPIO_CLK_ENABLE()           __GPIOB_CLK_ENABLE()
#define PB4_GPIO_CLK_DISABLE()          __GPIOB_CLK_DISABLE()

#define PB5_PIN                         GPIO_PIN_5
#define PB5_GPIO_PORT                   GPIOB
#define PB5_GPIO_CLK_ENABLE()           __GPIOB_CLK_ENABLE()
#define PB5_GPIO_CLK_DISABLE()          __GPIOB_CLK_DISABLE()

#define PB6_PIN                         GPIO_PIN_6
#define PB6_GPIO_PORT                   GPIOB
#define PB6_GPIO_CLK_ENABLE()           __GPIOB_CLK_ENABLE()
#define PB6_GPIO_CLK_DISABLE()          __GPIOB_CLK_DISABLE()

#define PB7_PIN                         GPIO_PIN_7
#define PB7_GPIO_PORT                   GPIOB
#define PB7_GPIO_CLK_ENABLE()           __GPIOB_CLK_ENABLE()
#define PB7_GPIO_CLK_DISABLE()          __GPIOB_CLK_DISABLE()

#define PB8_PIN                         GPIO_PIN_8
#define PB8_GPIO_PORT                   GPIOB
#define PB8_GPIO_CLK_ENABLE()           __GPIOB_CLK_ENABLE()
#define PB8_GPIO_CLK_DISABLE()          __GPIOB_CLK_DISABLE()

#define PB9_PIN                         GPIO_PIN_9
#define PB9_GPIO_PORT                   GPIOB
#define PB9_GPIO_CLK_ENABLE()           __GPIOB_CLK_ENABLE()
#define PB9_GPIO_CLK_DISABLE()          __GPIOB_CLK_DISABLE()

#define PB10_PIN                         GPIO_PIN_10
#define PB10_GPIO_PORT                   GPIOB
#define PB10_GPIO_CLK_ENABLE()           __GPIOB_CLK_ENABLE()
#define PB10_GPIO_CLK_DISABLE()          __GPIOB_CLK_DISABLE()

#define PB11_PIN                         GPIO_PIN_11
#define PB11_GPIO_PORT                   GPIOB
#define PB11_GPIO_CLK_ENABLE()           __GPIOB_CLK_ENABLE()
#define PB11_GPIO_CLK_DISABLE()          __GPIOB_CLK_DISABLE()

#define PB12_PIN                         GPIO_PIN_12
#define PB12_GPIO_PORT                   GPIOB
#define PB12_GPIO_CLK_ENABLE()           __GPIOB_CLK_ENABLE()
#define PB12_GPIO_CLK_DISABLE()          __GPIOB_CLK_DISABLE()

#define PB13_PIN                         GPIO_PIN_13
#define PB13_GPIO_PORT                   GPIOB
#define PB13_GPIO_CLK_ENABLE()           __GPIOB_CLK_ENABLE()
#define PB13_GPIO_CLK_DISABLE()          __GPIOB_CLK_DISABLE()

#define PB14_PIN                         GPIO_PIN_14
#define PB14_GPIO_PORT                   GPIOB
#define PB14_GPIO_CLK_ENABLE()           __GPIOB_CLK_ENABLE()
#define PB14_GPIO_CLK_DISABLE()          __GPIOB_CLK_DISABLE()

#define PB15_PIN                         GPIO_PIN_15
#define PB15_GPIO_PORT                   GPIOB
#define PB15_GPIO_CLK_ENABLE()           __GPIOB_CLK_ENABLE()
#define PB15_GPIO_CLK_DISABLE()          __GPIOB_CLK_DISABLE()

#define PC0_PIN                         GPIO_PIN_0
#define PC0_GPIO_PORT                   GPIOC
#define PC0_GPIO_CLK_ENABLE()           __GPIOC_CLK_ENABLE()
#define PC0_GPIO_CLK_DISABLE()          __GPIOC_CLK_DISABLE()

#define PC1_PIN                         GPIO_PIN_1
#define PC1_GPIO_PORT                   GPIOC
#define PC1_GPIO_CLK_ENABLE()           __GPIOC_CLK_ENABLE()
#define PC1_GPIO_CLK_DISABLE()          __GPIOC_CLK_DISABLE()

#define PC2_PIN                         GPIO_PIN_2
#define PC2_GPIO_PORT                   GPIOC
#define PC2_GPIO_CLK_ENABLE()           __GPIOC_CLK_ENABLE()
#define PC2_GPIO_CLK_DISABLE()          __GPIOC_CLK_DISABLE()

#define PC3_PIN                         GPIO_PIN_3
#define PC3_GPIO_PORT                   GPIOC
#define PC3_GPIO_CLK_ENABLE()           __GPIOC_CLK_ENABLE()
#define PC3_GPIO_CLK_DISABLE()          __GPIOC_CLK_DISABLE()

#define PC4_PIN                         GPIO_PIN_4
#define PC4_GPIO_PORT                   GPIOC
#define PC4_GPIO_CLK_ENABLE()           __GPIOC_CLK_ENABLE()
#define PC4_GPIO_CLK_DISABLE()          __GPIOC_CLK_DISABLE()

#define PC5_PIN                         GPIO_PIN_5
#define PC5_GPIO_PORT                   GPIOC
#define PC5_GPIO_CLK_ENABLE()           __GPIOC_CLK_ENABLE()
#define PC5_GPIO_CLK_DISABLE()          __GPIOC_CLK_DISABLE()

#define PC6_PIN                         GPIO_PIN_6
#define PC6_GPIO_PORT                   GPIOC
#define PC6_GPIO_CLK_ENABLE()           __GPIOC_CLK_ENABLE()
#define PC6_GPIO_CLK_DISABLE()          __GPIOC_CLK_DISABLE()

#define PC7_PIN                         GPIO_PIN_7
#define PC7_GPIO_PORT                   GPIOC
#define PC7_GPIO_CLK_ENABLE()           __GPIOC_CLK_ENABLE()
#define PC7_GPIO_CLK_DISABLE()          __GPIOC_CLK_DISABLE()

#define PC8_PIN                         GPIO_PIN_8
#define PC8_GPIO_PORT                   GPIOC
#define PC8_GPIO_CLK_ENABLE()           __GPIOC_CLK_ENABLE()
#define PC8_GPIO_CLK_DISABLE()          __GPIOC_CLK_DISABLE()

#define PC9_PIN                         GPIO_PIN_9
#define PC9_GPIO_PORT                   GPIOC
#define PC9_GPIO_CLK_ENABLE()           __GPIOC_CLK_ENABLE()
#define PC9_GPIO_CLK_DISABLE()          __GPIOC_CLK_DISABLE()

#define PC10_PIN                         GPIO_PIN_10
#define PC10_GPIO_PORT                   GPIOC
#define PC10_GPIO_CLK_ENABLE()           __GPIOC_CLK_ENABLE()
#define PC10_GPIO_CLK_DISABLE()          __GPIOC_CLK_DISABLE()

#define PC11_PIN                         GPIO_PIN_11
#define PC11_GPIO_PORT                   GPIOC
#define PC11_GPIO_CLK_ENABLE()           __GPIOC_CLK_ENABLE()
#define PC11_GPIO_CLK_DISABLE()          __GPIOC_CLK_DISABLE()

#define PC12_PIN                         GPIO_PIN_12
#define PC12_GPIO_PORT                   GPIOC
#define PC12_GPIO_CLK_ENABLE()           __GPIOC_CLK_ENABLE()
#define PC12_GPIO_CLK_DISABLE()          __GPIOC_CLK_DISABLE()

#define PC13_PIN                         GPIO_PIN_13
#define PC13_GPIO_PORT                   GPIOC
#define PC13_GPIO_CLK_ENABLE()           __GPIOC_CLK_ENABLE()
#define PC13_GPIO_CLK_DISABLE()          __GPIOC_CLK_DISABLE()

#define PD2_PIN                         GPIO_PIN_2
#define PD2_GPIO_PORT                   GPIOD
#define PD2_GPIO_CLK_ENABLE()           __GPIOD_CLK_ENABLE()
#define PD2_GPIO_CLK_DISABLE()          __GPIOD_CLK_DISABLE()

// PIN CLK
#define PINx_GPIO_CLK_ENABLE(__INDEX__)   do{if((__INDEX__) == 0) PA0_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 1) PA1_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 2) PA2_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 3) PA3_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 4) PA4_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 5) PA5_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 6) PA6_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 7) PA7_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 8) PA8_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 9) PA9_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 10) PA10_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 11) PA11_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 12) PA12_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 13) PA13_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 14) PA14_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 15) PA15_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 16) PB0_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 17) PB1_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 18) PB2_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 19) PB3_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 20) PB4_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 21) PB5_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 22) PB6_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 23) PB7_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 24) PB8_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 25) PB9_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 26) PB10_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 27) PB11_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 28) PB12_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 29) PB13_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 30) PB14_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 31) PB15_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 32) PC0_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 33) PC1_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 34) PC2_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 35) PC3_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 36) PC4_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 37) PC5_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 38) PC6_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 39) PC7_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 40) PC8_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 41) PC9_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 42) PC10_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 43) PC11_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 44) PC12_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 45) PC13_GPIO_CLK_ENABLE(); else \
                                             if((__INDEX__) == 46) PD2_GPIO_CLK_ENABLE(); \
										  } while(0);

#define PINx_GPIO_CLK_DISABLE(__INDEX__)   do{if((__INDEX__) == 0) PA0_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 1) PA1_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 2) PA2_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 3) PA3_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 4) PA4_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 5) PA5_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 6) PA6_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 7) PA7_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 8) PA8_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 9) PA9_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 10) PA10_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 11) PA11_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 12) PA12_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 13) PA13_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 14) PA14_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 15) PA15_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 16) PB0_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 17) PB1_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 18) PB2_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 19) PB3_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 20) PB4_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 21) PB5_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 22) PB6_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 23) PB7_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 24) PB8_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 25) PB9_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 26) PB10_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 27) PB11_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 28) PB12_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 29) PB13_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 30) PB14_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 31) PB15_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 32) PC0_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 33) PC1_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 34) PC2_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 35) PC3_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 36) PC4_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 37) PC5_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 38) PC6_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 39) PC7_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 40) PC8_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 41) PC9_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 42) PC10_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 43) PC11_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 44) PC12_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 45) PC13_GPIO_CLK_DISABLE(); else \
                                             if((__INDEX__) == 46) PD2_GPIO_CLK_DISABLE(); \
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

#define BUTTONn                             2

#define USR_BUTTON_PIN                   GPIO_PIN_0
#define USR_BUTTON_GPIO_PORT             GPIOA
#define USR_BUTTON_GPIO_CLK_ENABLE()     __GPIOA_CLK_ENABLE()
#define USR_BUTTON_GPIO_CLK_DISABLE()    __GPIOA_CLK_DISABLE()
#define USR_BUTTON_EXTI_IRQn             EXTI0_IRQn

#define BUTTONx_GPIO_CLK_ENABLE(__INDEX__)  do{if((__INDEX__) == 0) USR_BUTTON_GPIO_CLK_ENABLE();\
										  } while(0);

#define BUTTONx_GPIO_CLK_DISABLE(__INDEX__)  do{if((__INDEX__) == 0) USR_BUTTON_GPIO_CLK_DISABLE();\
										  } while(0);

										  /*
#define BUTTONx_GPIO_CLK_ENABLE(__INDEX__)    (((__INDEX__) == 0) ? WAKEUP_BUTTON_GPIO_CLK_ENABLE() :\
                                               ((__INDEX__) == 1) ? TAMPER_BUTTON_GPIO_CLK_ENABLE() : KEY_BUTTON_GPIO_CLK_ENABLE())

#define BUTTONx_GPIO_CLK_DISABLE(__INDEX__)    (((__INDEX__) == 0) ? WAKEUP_BUTTON_GPIO_CLK_DISABLE() :\
                                                ((__INDEX__) == 1) ? TAMPER_BUTTON_GPIO_CLK_DISABLE() : KEY_BUTTON_GPIO_CLK_DISABLE())
                                            */
                                                

// SÉRIOVÉ LINKY

#define COMn                                 3

// RS485
#define KIT_RS485                            USART3
#define KIT_RS485_CLK_ENABLE()               __USART3_CLK_ENABLE()
#define KIT_RS485_CLK_DISABLE()              __USART3_CLK_DISABLE()
#define KIT_RS485_TX_PIN                     GPIO_PIN_10
#define KIT_RS485_TX_GPIO_PORT               GPIOB
#define KIT_RS485_TX_GPIO_CLK_ENABLE()       __GPIOB_CLK_ENABLE()
#define KIT_RS485_TX_GPIO_CLK_DISABLE()      __GPIOB_CLK_DISABLE()
#define KIT_RS485_TX_AF                      GPIO_AF7_USART3
#define KIT_RS485_RX_PIN                     GPIO_PIN_11
#define KIT_RS485_RX_GPIO_PORT               GPIOB
#define KIT_RS485_RX_GPIO_CLK_ENABLE()       __GPIOB_CLK_ENABLE()
#define KIT_RS485_RX_GPIO_CLK_DISABLE()      __GPIOB_CLK_DISABLE()
#define KIT_RS485_RX_AF                      GPIO_AF7_USART3
#define KIT_RS485_IRQn                       USART3_IRQn

// FTDI
#define KIT_FTDI                            	USART1
#define KIT_FTDI_CLK_ENABLE()               	__USART1_CLK_ENABLE()
#define KIT_FTDI_CLK_DISABLE()              	__USART1_CLK_DISABLE()
#define KIT_FTDI_TX_PIN                     	GPIO_PIN_9
#define KIT_FTDI_TX_GPIO_PORT               	GPIOA
#define KIT_FTDI_TX_GPIO_CLK_ENABLE()       	__GPIOA_CLK_ENABLE()
#define KIT_FTDI_TX_GPIO_CLK_DISABLE()      	__GPIOA_CLK_DISABLE()
#define KIT_FTDI_TX_AF                      	GPIO_AF7_USART1
#define KIT_FTDI_RX_PIN                     	GPIO_PIN_10
#define KIT_FTDI_RX_GPIO_PORT               	GPIOA
#define KIT_FTDI_RX_GPIO_CLK_ENABLE()       	__GPIOA_CLK_ENABLE()
#define KIT_FTDI_RX_GPIO_CLK_DISABLE()      	__GPIOA_CLK_DISABLE()
#define KIT_FTDI_RX_AF                      	GPIO_AF7_USART1
#define KIT_FTDI_IRQn                       	USART1_IRQn    

// SPOLEÈNÉ MAKRA

#define KIT_COMx_CLK_ENABLE(__INDEX__)          	do{if((__INDEX__) == 0) KIT_RS485_CLK_ENABLE(); else \
													   if((__INDEX__) == 1) KIT_FTDI_CLK_ENABLE();\
													} while (0);

#define KIT_COMx_CLK_DISABLE(__INDEX__)          	do{if((__INDEX__) == 0) KIT_RS485_CLK_DISABLE(); else \
													   if((__INDEX__) == 1) KIT_FTDI_CLK_DISABLE();\
													} while (0);

#define KIT_COMx_TX_GPIO_CLK_ENABLE(__INDEX__)	do{if((__INDEX__) == 0) KIT_RS485_TX_GPIO_CLK_ENABLE(); else\
													   if((__INDEX__) == 1) KIT_FTDI_TX_GPIO_CLK_ENABLE();\
													}while (0);

#define KIT_COMx_TX_GPIO_CLK_DISABLE(__INDEX__)	do{if((__INDEX__) == 0) KIT_RS485_TX_GPIO_CLK_DISABLE(); else\
													   if((__INDEX__) == 1) KIT_FTDI_TX_GPIO_CLK_DISABLE();\
													}while (0);

#define KIT_COMx_RX_GPIO_CLK_ENABLE(__INDEX__)	do{if((__INDEX__) == 0) KIT_RS485_RX_GPIO_CLK_ENABLE(); else\
													   if((__INDEX__) == 1) KIT_FTDI_RX_GPIO_CLK_ENABLE();\
													}while (0);

#define KIT_COMx_RX_GPIO_CLK_DISABLE(__INDEX__)	do{if((__INDEX__) == 0) KIT_RS485_RX_GPIO_CLK_DISABLE(); else\
													   if((__INDEX__) == 1) KIT_FTDI_RX_GPIO_CLK_DISABLE();\
													}while (0);

void             BSP_PIN_Init(Pin_TypeDef Pin);
void             BSP_PIN_Set(Pin_TypeDef Pin);
void             BSP_PIN_Reset(Pin_TypeDef Pin);
void             BSP_PIN_Toggle(Pin_TypeDef Pin);
void             BSP_PB_Init(Button_TypeDef Button, ButtonMode_TypeDef Button_Mode);
uint32_t         BSP_PB_GetState(Button_TypeDef Button);
void             BSP_COM_Init(COM_TypeDef COM, UART_HandleTypeDef *husart);

#ifdef __cplusplus
}
#endif

#endif /* __KIT_GENERAL_H */
