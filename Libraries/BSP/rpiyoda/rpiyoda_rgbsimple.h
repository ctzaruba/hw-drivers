/**
  ******************************************************************************
  * @file    rpiyoda_rgbsimple.h
  * @author  Ing. Martin Borýsek
  * @version V1.0.0
  * @date    19. 11. 2015
  * @brief   This file handles LEDS on LITE kit.
  ******************************************************************************/

#ifndef __RPIYODA_RGBSIMPLE_H
#define __RPIYODA_RGBSIMPLE_H

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f2xx_hal.h"
   
typedef enum 
{
  RGB_R1 = 0,
  RGB_G1 = 1,
  RGB_B1 = 2,
  RGB_R2 = 3,
  RGB_G2 = 4,
  RGB_B2 = 5
}Rgb_TypeDef;

// LEDKY
#define LEDn                             6

#define RGBR1_PIN                         GPIO_PIN_1
#define RGBR1_GPIO_PORT                   GPIOA
#define RGBR1_GPIO_CLK_ENABLE()           __GPIOA_CLK_ENABLE()
#define RGBR1_GPIO_CLK_DISABLE()          __GPIOA_CLK_DISABLE()
                                                                   
#define RGBG1_PIN                         GPIO_PIN_9
#define RGBG1_GPIO_PORT                   GPIOF
#define RGBG1_GPIO_CLK_ENABLE()           __GPIOF_CLK_ENABLE()
#define RGBG1_GPIO_CLK_DISABLE()          __GPIOF_CLK_DISABLE()
                                                                     
#define RGBB1_PIN                         GPIO_PIN_8
#define RGBB1_GPIO_PORT                   GPIOF
#define RGBB1_GPIO_CLK_ENABLE()           __GPIOF_CLK_ENABLE()
#define RGBB1_GPIO_CLK_DISABLE()          __GPIOF_CLK_DISABLE()

#define RGBR2_PIN                         GPIO_PIN_1
#define RGBR2_GPIO_PORT                   GPIOB
#define RGBR2_GPIO_CLK_ENABLE()           __GPIOB_CLK_ENABLE()
#define RGBR2_GPIO_CLK_DISABLE()          __GPIOB_CLK_DISABLE()

#define RGBG2_PIN                         GPIO_PIN_0
#define RGBG2_GPIO_PORT                   GPIOB
#define RGBG2_GPIO_CLK_ENABLE()           __GPIOB_CLK_ENABLE()
#define RGBG2_GPIO_CLK_DISABLE()          __GPIOB_CLK_DISABLE()

#define RGBB2_PIN                         GPIO_PIN_6
#define RGBB2_GPIO_PORT                   GPIOE
#define RGBB2_GPIO_CLK_ENABLE()           __GPIOE_CLK_ENABLE()
#define RGBB2_GPIO_CLK_DISABLE()          __GPIOE_CLK_DISABLE()

// LED
    
#define RGBx_GPIO_CLK_ENABLE(__INDEX__)   do{if((__INDEX__) == 0) RGBR1_GPIO_CLK_ENABLE(); else \
                                           if((__INDEX__) == 1) RGBG1_GPIO_CLK_ENABLE(); else \
                                           if((__INDEX__) == 2) RGBB1_GPIO_CLK_ENABLE(); else \
                                           if((__INDEX__) == 3) RGBR2_GPIO_CLK_ENABLE(); else \
                                            if((__INDEX__) == 4) RGBG2_GPIO_CLK_ENABLE(); else \
                                            if((__INDEX__) == 5) RGBB2_GPIO_CLK_ENABLE();\
										  } while(0);

#define RGBx_GPIO_CLK_DISABLE(__INDEX__)   do{if((__INDEX__) == 0) RGBR1_GPIO_CLK_DISABLE(); else \
                                           if((__INDEX__) == 1) RGBG1_GPIO_CLK_DISABLE(); else \
                                           if((__INDEX__) == 2) RGBB1_GPIO_CLK_DISABLE(); else \
                                           if((__INDEX__) == 3) RGBR2_GPIO_CLK_DISABLE(); else \
                                            if((__INDEX__) == 4) RGBG2_GPIO_CLK_DISABLE(); else \
                                            if((__INDEX__) == 5) RGBB2_GPIO_CLK_DISABLE();\
										  } while(0);       

void             BSP_RGB_Init(Rgb_TypeDef Led);
void             BSP_RGB_On(Rgb_TypeDef Led);
void             BSP_RGB_Off(Rgb_TypeDef Led);
void             BSP_RGB_Toggle(Rgb_TypeDef Led);

#ifdef __cplusplus
}
#endif

#endif /* __RPIYODA_RGBSIMPLE_H */
