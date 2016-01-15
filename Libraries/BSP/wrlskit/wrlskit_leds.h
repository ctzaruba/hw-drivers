/**
  ******************************************************************************
  * @file    wrlskit_leds.h
  * @author  Ing. Martin Borýsek
  * @version V1.0.0
  * @date    19. 11. 2015
  * @brief   This file handles LEDS on WRLSKIT kit.
  ******************************************************************************/

#ifndef __WRLSKIT_LEDS_H
#define __WRLSKIT_LEDS_H

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f0xx_hal.h"
   
typedef enum 
{
  GREEN1 = 0,
  GREEN2 = 1,
  RED1 = 2,
  RED2 = 3
}Led_TypeDef;

// LEDKY
#define LEDn                             4

#define GREEN1_PIN                         GPIO_PIN_0
#define GREEN1_GPIO_PORT                   GPIOB
#define GREEN1_GPIO_CLK_ENABLE()           __GPIOB_CLK_ENABLE()
#define GREEN1_GPIO_CLK_DISABLE()          __GPIOB_CLK_DISABLE()
    
    
#define GREEN2_PIN                         GPIO_PIN_3
#define GREEN2_GPIO_PORT                   GPIOA
#define GREEN2_GPIO_CLK_ENABLE()           __GPIOA_CLK_ENABLE()
#define GREEN2_GPIO_CLK_DISABLE()          __GPIOA_CLK_DISABLE()
  
#define RED1_PIN                         GPIO_PIN_2
#define RED1_GPIO_PORT                   GPIOA
#define RED1_GPIO_CLK_ENABLE()           __GPIOA_CLK_ENABLE()
#define RED1_GPIO_CLK_DISABLE()          __GPIOA_CLK_DISABLE()
  
#define RED2_PIN                         GPIO_PIN_1
#define RED2_GPIO_PORT                   GPIOA
#define RED2_GPIO_CLK_ENABLE()           __GPIOA_CLK_ENABLE()
#define RED2_GPIO_CLK_DISABLE()          __GPIOA_CLK_DISABLE()


// LED
    
#define LEDx_GPIO_CLK_ENABLE(__INDEX__)   do{if((__INDEX__) == 0) GREEN1_GPIO_CLK_ENABLE(); else \
                                           if((__INDEX__) == 1) GREEN2_GPIO_CLK_ENABLE(); else \
                                           if((__INDEX__) == 2) RED1_GPIO_CLK_ENABLE(); else \
                                           if((__INDEX__) == 3) RED2_GPIO_CLK_ENABLE();\
										  } while(0);

#define LEDx_GPIO_CLK_DISABLE(__INDEX__)  do{if((__INDEX__) == 0) GREEN1_GPIO_CLK_DISABLE(); else \
                                           if((__INDEX__) == 1) GREEN2_GPIO_CLK_DISABLE(); else \
                                           if((__INDEX__) == 2) RED1_GPIO_CLK_DISABLE(); else \
                                           if((__INDEX__) == 3) RED2_GPIO_CLK_DISABLE();\
										  } while(0);                 

void             BSP_LED_Init(Led_TypeDef Led);
void             BSP_LED_On(Led_TypeDef Led);
void             BSP_LED_Off(Led_TypeDef Led);
void             BSP_LED_Toggle(Led_TypeDef Led);

#ifdef __cplusplus
}
#endif

#endif /* __WRLSKIT_LEDS_H */
