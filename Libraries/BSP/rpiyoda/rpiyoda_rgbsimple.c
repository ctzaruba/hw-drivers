/**
  ******************************************************************************
  * @file    rpiyoda_leds.c
  * @author  Ing. Martin Borýsek
  * @version V1.0.0
  * @date    19. 11. 2015
  * @brief   This file handles LEDS on LITE kit.
  ******************************************************************************/

#include "rpiyoda_rgbsimple.h"

GPIO_TypeDef* RGB_PORT[LEDn] = {RGBR1_GPIO_PORT,
                                 RGBG1_GPIO_PORT,
                                 RGBB1_GPIO_PORT,
                                 RGBR2_GPIO_PORT,
                                 RGBG2_GPIO_PORT,
                                 RGBB2_GPIO_PORT};

const uint16_t RGB_PIN[LEDn] = {RGBR1_PIN,
                                 RGBG1_PIN,
                                 RGBB1_PIN,
                                RGBR2_PIN,
                                RGBG2_PIN,
                                 RGBB2_PIN};

/**
  * @brief  Configures LED GPIO.
  * @param  Led: LED to be configured. 
  *          This parameter can be one of the following values:
  *            @arg  .. //TODO: DOPLNIT
  * @retval None
  */

void BSP_RGB_Init(Rgb_TypeDef Led) {
  GPIO_InitTypeDef  GPIO_InitStruct;

  // Enable the GPIO_LED clock
  RGBx_GPIO_CLK_ENABLE(Led);

  // Configure the GPIO_LED pin
  GPIO_InitStruct.Pin = RGB_PIN[Led];
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_HIGH;

  HAL_GPIO_Init(RGB_PORT[Led], &GPIO_InitStruct);

  HAL_GPIO_WritePin(RGB_PORT[Led], RGB_PIN[Led], GPIO_PIN_RESET);
}

/**
  * @brief  Turns selected LED On.
  * @param  Led: LED to be set on 
  *          This parameter can be one of the following values:
  *            @arg  .. // TODO: doplnit
  * @retval None
  */
void BSP_RGB_On(Rgb_TypeDef Led) {
  HAL_GPIO_WritePin(RGB_PORT[Led], RGB_PIN[Led], GPIO_PIN_SET);
}

/**
  * @brief  Turns selected LED Off. 
  * @param  Led: LED to be set off
  *          This parameter can be one of the following values:
  *            @arg  GREEN1
  *            @arg  GREEN2
  *            @arg  RED1
  *            @arg  RED2
  * @retval None
  */
void BSP_RGB_Off(Rgb_TypeDef Led) {
  HAL_GPIO_WritePin(RGB_PORT[Led], RGB_PIN[Led], GPIO_PIN_RESET);
}

/**
  * @brief  Toggles the selected LED.
  * @param  Led: LED to be toggled
  *          This parameter can be one of the following values:
  *            @arg  GREEN1
  *            @arg  GREEN2
  *            @arg  RED1
  *            @arg  RED2
  * @retval None
  */
void BSP_RGB_Toggle(Rgb_TypeDef Led) {
  HAL_GPIO_TogglePin(RGB_PORT[Led], RGB_PIN[Led]);
}
