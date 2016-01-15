/**
  ******************************************************************************
  * File Name          : led_rgb.h
  * Description        : This file handles RGB LED
  ******************************************************************************/

#ifndef __LED_RGB_H
#define __LED_RGB_H

#ifdef __cplusplus
 extern "C" {
#endif

 /**
   * @brief  RGB LED Handle Structure definition
   */
 typedef struct
 {
	 TIM_HandleTypeDef    	_timRGB;
	 TIM_OC_InitTypeDef		_confRGB;
	 TIM_TypeDef 			*timer;
	 GPIO_TypeDef 			*portR;
	 GPIO_TypeDef 			*portG;
	 GPIO_TypeDef 			*portB;
	 uint16_t				pinR;
	 uint16_t				pinG;
	 uint16_t				pinB;
	 uint8_t				afR;
	 uint8_t				afG;
	 uint8_t				afB;
	 uint32_t				channelR;
	 uint32_t				channelG;
	 uint32_t				channelB;
	 uint32_t				period;
 }RGB_LED_HandleTypeDef;

void RGB_LED_HandlerDefaults(RGB_LED_HandleTypeDef *ledHandler);
void RGB_LED_Init(RGB_LED_HandleTypeDef *ledHandler);
void RGB_LED_SetColor(RGB_LED_HandleTypeDef *ledHandler, uint8_t red, uint8_t green, uint8_t blue);
void RGB_LED_Error_Handler(void);

#ifdef __cplusplus
}
#endif

#endif /* __LED_RGB */
