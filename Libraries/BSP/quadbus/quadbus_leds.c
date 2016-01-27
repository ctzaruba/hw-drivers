/**
  ******************************************************************************
  * @file    quadbus_leds.c
  * @author  Ing. Martin Borýsek
  * @version V1.0.0
  * @date    19. 11. 2015
  * @brief   This file handles LEDS on QUADBUS kit.
  ******************************************************************************/

#include "quadbus_leds.h"

GPIO_TypeDef* LED_PORT[LEDn] = {GREEN1_GPIO_PORT,
                                 RED1_GPIO_PORT,
								 BUS2_GPIO_PORT,
								 BUS3_GPIO_PORT,
                                 BUS4_GPIO_PORT};

const uint16_t LED_PIN[LEDn] = {GREEN1_PIN,
                                 RED1_PIN,
                                 BUS1_PIN,
								 BUS2_PIN,
								 BUS3_PIN,
                                 BUS4_PIN};

/**
  * @brief  Configures LED GPIO.
  * @param  Led: LED to be configured. 
  *          This parameter can be one of the following values:
  *            @arg  GREEN1
  *            @arg  GREEN2
  *            @arg  RED1
  *            @arg  RED2
  * @retval None
  */

void BSP_LED_Init(Led_TypeDef Led) {
  GPIO_InitTypeDef  GPIO_InitStruct;

  // Enable the GPIO_LED clock
  LEDx_GPIO_CLK_ENABLE(Led);

  // Configure the GPIO_LED pin
  GPIO_InitStruct.Pin = LED_PIN[Led];
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_HIGH;

  HAL_GPIO_Init(LED_PORT[Led], &GPIO_InitStruct);

  HAL_GPIO_WritePin(LED_PORT[Led], LED_PIN[Led], GPIO_PIN_RESET);
}

/**
  * @brief  Turns selected LED On.
  * @param  Led: LED to be set on 
  *          This parameter can be one of the following values:
  *            @arg  GREEN1
  *            @arg  GREEN2
  *            @arg  RED1
  *            @arg  RED2
  * @retval None
  */
void BSP_LED_On(Led_TypeDef Led) {
  HAL_GPIO_WritePin(LED_PORT[Led], LED_PIN[Led], GPIO_PIN_SET);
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
void BSP_LED_Off(Led_TypeDef Led) {
  HAL_GPIO_WritePin(LED_PORT[Led], LED_PIN[Led], GPIO_PIN_RESET);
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
void BSP_LED_Toggle(Led_TypeDef Led) {
  HAL_GPIO_TogglePin(LED_PORT[Led], LED_PIN[Led]);
}
