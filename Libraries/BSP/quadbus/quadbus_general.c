/**
  ******************************************************************************
  * @file    quadbus_general.c
  * @author  Ing. Martin Bor�sek
  * @version V1.0.0
  * @date    3.8. 2015
  * @brief   This file includes Board Support Package (BSP) driver.
  ******************************************************************************/

#include "quadbus_general.h"

GPIO_TypeDef* GPIO_PORT[PINn] = {
                 PA0_GPIO_PORT,
								 PA1_GPIO_PORT,
								 PA2_GPIO_PORT,
								 PA3_GPIO_PORT,
								 PA4_GPIO_PORT,
								 PA5_GPIO_PORT,
								 PA6_GPIO_PORT,
								 PA7_GPIO_PORT,
								 PA9_GPIO_PORT,
								 PA10_GPIO_PORT,    								 
								 PA13_GPIO_PORT,
								 PA14_GPIO_PORT,       								 
								 PB1_GPIO_PORT
                 };

const uint16_t GPIO_PIN[PINn] = {
                PA0_PIN,
								 PA1_PIN,
								 PA2_PIN,
								 PA3_PIN,
								 PA4_PIN,
								 PA5_PIN,
								 PA6_PIN,
								 PA7_PIN,
								 PA9_PIN,
								 PA10_PIN,  								 
								 PA13_PIN,
								 PA14_PIN,								 
								 PB1_PIN
								 };

/**
  * @brief  Configures PIN GPIO.
  * @param  Pin: PIN to be configured.
  *          This parameter can be one of the following values:
  *            @arg  PA0-PA15, PB0-PB15, PC0-PC13, PD2
  * @retval None
  */

void BSP_PIN_Init(Pin_TypeDef Pin)
{
  GPIO_InitTypeDef  GPIO_InitStruct;

  // Enable the GPIO_LED clock
  PINx_GPIO_CLK_ENABLE(Pin);

  // Configure the GPIO_LED pin
  GPIO_InitStruct.Pin = GPIO_PIN[Pin];
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_HIGH;

  HAL_GPIO_Init(GPIO_PORT[Pin], &GPIO_InitStruct);

  HAL_GPIO_WritePin(GPIO_PORT[Pin], GPIO_PIN[Pin], GPIO_PIN_RESET);
}

/**
  * @brief  Sets selected pin HIGH.
  * @param  PIN: Pin to be set high
  *          This parameter can be one of the following values:
  *            @arg  PA0-PA15, PB0-PB15, PC0-PC13, PD2
  * @retval None
  */
void BSP_PIN_Set(Pin_TypeDef Pin)
{
  HAL_GPIO_WritePin(GPIO_PORT[Pin], GPIO_PIN[Pin], GPIO_PIN_SET);
}

/**
  * @brief  Sets selected pin LOW.
  * @param  PIN: Pin to be set low
  *          This parameter can be one of the following values:
  *            @arg  PA0-PA15, PB0-PB15, PC0-PC13, PD2
  * @retval None
  */
void BSP_PIN_Reset(Pin_TypeDef Pin)
{
  HAL_GPIO_WritePin(GPIO_PORT[Pin], GPIO_PIN[Pin], GPIO_PIN_RESET);
}

/**
  * @brief  Sets selected pin LOW.
  * @param  PIN: Pin to be set low
  *          This parameter can be one of the following values:
  *            @arg  PA0-PA15, PB0-PB15, PC0-PC13, PD2
  * @retval None
  */
void BSP_PIN_Toggle(Pin_TypeDef Pin)
{
	HAL_GPIO_TogglePin(GPIO_PORT[Pin], GPIO_PIN[Pin]);
}
