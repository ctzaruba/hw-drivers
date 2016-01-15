/**
  ******************************************************************************
  * File Name          : led_rgb.c
  * Author
  * Description        : This file handles RGB LED
  *
  * How to use this library?
  *
  ******************************************************************************/

#include "stm32l1xx_hal.h"     
#include "led_rgb.h"
//#include "main.h"¨
#include "kit_general.h"

// private function
void RGB_LED_MSP_Init(RGB_LED_HandleTypeDef *ledHandler);

/**
   * @brief RGB LED pins initialization
   * @param None
   * @retval None
   */
 void RGB_LED_MSP_Init(RGB_LED_HandleTypeDef *ledHandler){

	GPIO_InitTypeDef   GPIO_InitStruct;

	__HAL_RCC_TIMx_CLK_ENABLE(ledHandler->timer);
	__HAL_RCC_GPIOx_CLK_ENABLE(ledHandler->portR);
	__HAL_RCC_GPIOx_CLK_ENABLE(ledHandler->portG);
	__HAL_RCC_GPIOx_CLK_ENABLE(ledHandler->portB);

	// common configuration
	GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	GPIO_InitStruct.Speed = GPIO_SPEED_HIGH;

	// PWM configuration for each R,G,B channel
	GPIO_InitStruct.Alternate = ledHandler->afR;
	GPIO_InitStruct.Pin = ledHandler->pinR;
	HAL_GPIO_Init(ledHandler->portR, &GPIO_InitStruct);

	GPIO_InitStruct.Alternate = ledHandler->afG;
	GPIO_InitStruct.Pin = ledHandler->pinG;
	HAL_GPIO_Init(ledHandler->portG, &GPIO_InitStruct);

	GPIO_InitStruct.Alternate = ledHandler->afB;
	GPIO_InitStruct.Pin = ledHandler->pinB;
	HAL_GPIO_Init(ledHandler->portB, &GPIO_InitStruct);
 }

void RGB_LED_HandlerDefaults(RGB_LED_HandleTypeDef *ledHandler){
	ledHandler->timer = TIM3;
	ledHandler->portR = GPIOB;
	ledHandler->portG = GPIOB;
	ledHandler->portB = GPIOB;
	ledHandler->pinR = GPIO_PIN_4;
	ledHandler->pinG = GPIO_PIN_5;
	ledHandler->pinB = GPIO_PIN_0;
	ledHandler->afR = GPIO_AF2_TIM3;
	ledHandler->afG = GPIO_AF2_TIM3;
	ledHandler->afB = GPIO_AF2_TIM3;
	ledHandler->channelR = TIM_CHANNEL_1;
	ledHandler->channelG = TIM_CHANNEL_2;
	ledHandler->channelB = TIM_CHANNEL_3;
	ledHandler->period = (666 - 1);
 }

void RGB_LED_Init(RGB_LED_HandleTypeDef *ledHandler){

	uint32_t uhPrescalerValue = 0;

	// Compute the prescaler value to have TIM2 counter clock equal to 16000000 Hz
	uhPrescalerValue = (uint32_t)(SystemCoreClock / 16000000) - 1;

	RGB_LED_MSP_Init(ledHandler);

	ledHandler->_timRGB.Instance = ledHandler->timer;
	ledHandler->_timRGB.Init.Prescaler         = uhPrescalerValue;
	ledHandler->_timRGB.Init.Period            = ledHandler->period;
	ledHandler->_timRGB.Init.ClockDivision     = 0;
	ledHandler->_timRGB.Init.CounterMode       = TIM_COUNTERMODE_UP;
	if (HAL_TIM_PWM_Init(&ledHandler->_timRGB) != HAL_OK)
	{
		RGB_LED_Error_Handler();
	}

	ledHandler->_confRGB.OCMode       = TIM_OCMODE_PWM1;
	ledHandler->_confRGB.OCPolarity   = TIM_OCPOLARITY_HIGH;
	ledHandler->_confRGB.OCFastMode   = TIM_OCFAST_DISABLE;
	ledHandler->_confRGB.OCIdleState  = TIM_OCIDLESTATE_RESET;
}

void RGB_LED_SetColor(RGB_LED_HandleTypeDef *ledHandler, uint8_t red, uint8_t green, uint8_t blue){

	// RED CHANNEL
	HAL_TIM_PWM_Stop(&ledHandler->_timRGB, ledHandler->channelR);
	ledHandler->_confRGB.Pulse = (uint32_t)((ledHandler->period*red)/0xFF);

	if (HAL_TIM_PWM_ConfigChannel(&ledHandler->_timRGB, &ledHandler->_confRGB, ledHandler->channelR) != HAL_OK){
		RGB_LED_Error_Handler();
	}

	HAL_TIM_PWM_Start(&ledHandler->_timRGB, ledHandler->channelR);

	// GREEN CHANNEL
	HAL_TIM_PWM_Stop(&ledHandler->_timRGB, ledHandler->channelG);
	ledHandler->_confRGB.Pulse = (uint32_t)((ledHandler->period*green)/0xFF);

	if (HAL_TIM_PWM_ConfigChannel(&ledHandler->_timRGB, &ledHandler->_confRGB, ledHandler->channelG) != HAL_OK){
		RGB_LED_Error_Handler();
	}

	HAL_TIM_PWM_Start(&ledHandler->_timRGB, ledHandler->channelG);

	// BLUE CHANNEL
	HAL_TIM_PWM_Stop(&ledHandler->_timRGB, ledHandler->channelB);
	ledHandler->_confRGB.Pulse = (uint32_t)((ledHandler->period*blue)/0xFF);

	if (HAL_TIM_PWM_ConfigChannel(&ledHandler->_timRGB, &ledHandler->_confRGB, ledHandler->channelB) != HAL_OK){
		RGB_LED_Error_Handler();
	}

	HAL_TIM_PWM_Start(&ledHandler->_timRGB, ledHandler->channelB);

}

/**
  * @brief  This function is executed in case of error occurrence on RGB LED module.
  * @param  None
  * @retval None
  */
__weak void RGB_LED_Error_Handler(void){

}
