/**
  ******************************************************************************
  * @file    quadbus_leds.h
  * @author  Ing. Martin Borýsek
  * @version V1.0.0
  * @date    26. 1. 2016
  * @brief   This file handles LEDS on QUADBUS kit.
  ******************************************************************************/

#ifndef __QUADBUS_LEDS_H
#define __QUADBUS_LEDS_H

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32xxxx_hal.h"
   
typedef enum 
{
  GREEN1 = 0,
  RED1 = 1,
  BUS1 = 2,
  BUS2 = 3,
  BUS3 = 4,
  BUS4 = 5
}Led_TypeDef;

// LEDKY
#define LEDn                             6

#define GREEN1_PIN                       GPIO_PIN_10
#define GREEN1_GPIO_PORT                 GPIOB
#define GREEN1_GPIO_CLK_ENABLE()         __GPIOB_CLK_ENABLE()
#define GREEN1_GPIO_CLK_DISABLE()        __GPIOB_CLK_DISABLE()

#define RED1_PIN                         GPIO_PIN_11
#define RED1_GPIO_PORT                   GPIOB
#define RED1_GPIO_CLK_ENABLE()           __GPIOB_CLK_ENABLE()
#define RED1_GPIO_CLK_DISABLE()          __GPIOB_CLK_DISABLE()
  
#define BUS1_PIN                         GPIO_PIN_4
#define BUS1_GPIO_PORT                   GPIOA
#define BUS1_GPIO_CLK_ENABLE()           __GPIOA_CLK_ENABLE()
#define BUS1_GPIO_CLK_DISABLE()          __GPIOA_CLK_DISABLE()

#define BUS2_PIN                         GPIO_PIN_5
#define BUS2_GPIO_PORT                   GPIOA
#define BUS2_GPIO_CLK_ENABLE()           __GPIOA_CLK_ENABLE()
#define BUS2_GPIO_CLK_DISABLE()          __GPIOA_CLK_DISABLE()

#define BUS3_PIN                         GPIO_PIN_6
#define BUS3_GPIO_PORT                   GPIOA
#define BUS3_GPIO_CLK_ENABLE()           __GPIOA_CLK_ENABLE()
#define BUS3_GPIO_CLK_DISABLE()          __GPIOA_CLK_DISABLE()

#define BUS4_PIN                         GPIO_PIN_7
#define BUS4_GPIO_PORT                   GPIOA
#define BUS4_GPIO_CLK_ENABLE()           __GPIOA_CLK_ENABLE()
#define BUS4_GPIO_CLK_DISABLE()          __GPIOA_CLK_DISABLE()


// LED
    
#define LEDx_GPIO_CLK_ENABLE(__INDEX__)   do{if((__INDEX__) == 0) GREEN1_GPIO_CLK_ENABLE(); else \
                                           if((__INDEX__) == 1) RED1_GPIO_CLK_ENABLE(); else \
                                           if((__INDEX__) == 2) BUS1_GPIO_CLK_ENABLE(); else \
                                           if((__INDEX__) == 3) BUS2_GPIO_CLK_ENABLE(); else \
                                           if((__INDEX__) == 4) BUS3_GPIO_CLK_ENABLE(); else \
                                           if((__INDEX__) == 5) BUS4_GPIO_CLK_ENABLE();\
										  } while(0);

#define LEDx_GPIO_CLK_DISABLE(__INDEX__)  do{if((__INDEX__) == 0) GREEN1_GPIO_CLK_DISABLE(); else \
                                           if((__INDEX__) == 1) RED1_GPIO_CLK_DISABLE(); else \
                                           if((__INDEX__) == 2) BUS1_GPIO_CLK_DISABLE(); else \
                                           if((__INDEX__) == 3) BUS2_GPIO_CLK_DISABLE(); else \
                                           if((__INDEX__) == 4) BUS3_GPIO_CLK_DISABLE(); else \
                                           if((__INDEX__) == 5) RED4_GPIO_CLK_DISABLE();\
										  } while(0);           

void             BSP_LED_Init(Led_TypeDef Led);
void             BSP_LED_On(Led_TypeDef Led);
void             BSP_LED_Off(Led_TypeDef Led);
void             BSP_LED_Toggle(Led_TypeDef Led);

#ifdef __cplusplus
}
#endif

#endif /* __QUADBUS_LEDS_H */
