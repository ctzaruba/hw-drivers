/**
  ******************************************************************************
  * @file    stm32xxxx_clock.c
  * @author  Ing. Martin Borýsek
  * @version V1.0.0
  * @date    23. 11. 2015
  * @brief   This file includes all MCUs and their proper HAL drivers
  ******************************************************************************/

#include "stm32xxxx_clock.h"

void Clock_EnablePort(GPIO_TypeDef *PORTx){

	#ifdef GPIOA
		if(PORTx==GPIOA){
			__GPIOA_CLK_ENABLE();
		}
	#endif

	#ifdef GPIOB
		if(PORTx==GPIOB){
			__GPIOB_CLK_ENABLE();
		}
	#endif

	#ifdef GPIOC
		if(PORTx==GPIOC){
			__GPIOC_CLK_ENABLE();
		}
	#endif

	#ifdef GPIOD
		if(PORTx==GPIOD){
			__GPIOD_CLK_ENABLE();
		}
	#endif

	#ifdef GPIOE
		if(PORTx==GPIOE){
			__GPIOE_CLK_ENABLE();
		}
	#endif

	#ifdef GPIOF
		if(PORTx==GPIOF){
			__GPIOF_CLK_ENABLE();
		}
	#endif

	#ifdef GPIOG
		if(PORTx==GPIOG){
			__GPIOB_CLK_ENABLE();
		}
	#endif

	#ifdef GPIOH
		if(PORTx==GPIOH){
			__GPIOH_CLK_ENABLE();
		}
	#endif

	#ifdef GPIOI
		if(PORTx==GPIOI){
			__GPIOI_CLK_ENABLE();
		}
	#endif

	#ifdef GPIOJ
		if(PORTx==GPIOJ){
			__GPIOJ_CLK_ENABLE();
		}
	#endif

	#ifdef GPIOK
		if(PORTx==GPIOK){
			__GPIOK_CLK_ENABLE();
		}
	#endif

}

void Clock_EnableUsart(UART_HandleTypeDef *huart){

	#ifdef USART1
		if(huart->Instance==USART1){
			__USART1_CLK_ENABLE();
		}
	#endif

	#ifdef USART2
		if(huart->Instance==USART2){
			__USART2_CLK_ENABLE();
		}
	#endif

	#ifdef USART3
		if(huart->Instance==USART3){
			__USART3_CLK_ENABLE();
		}
	#endif

	#ifdef USART4
		if(huart->Instance==USART4){
			__USART4_CLK_ENABLE();
		}
	#endif

	#ifdef USART5
		if(huart->Instance==USART5){
			__USART5_CLK_ENABLE();
		}
	#endif

	#ifdef USART6
		if(huart->Instance==USART6){
			__USART6_CLK_ENABLE();
		}
	#endif

	#ifdef USART7
		if(huart->Instance==USART7){
			__USART7_CLK_ENABLE();
		}
	#endif

	#ifdef USART8
		if(huart->Instance==USART8){
			__USART8_CLK_ENABLE();
		}
	#endif

	#ifdef UART1
		if(huart->Instance==UART1){
			__UART1_CLK_ENABLE();
		}
	#endif

	#ifdef UART2
		if(huart->Instance==UART2){
			__UART2_CLK_ENABLE();
		}
	#endif

	#ifdef UART3
		if(huart->Instance==UART3){
			__UART3_CLK_ENABLE();
		}
	#endif

	#ifdef UART4
		if(huart->Instance==UART4){
			__UART4_CLK_ENABLE();
		}
	#endif

	#ifdef UART5
		if(huart->Instance==UART5){
			__UART5_CLK_ENABLE();
		}
	#endif

	#ifdef UART6
		if(huart->Instance==UART6){
			__UART6_CLK_ENABLE();
		}
	#endif

	#ifdef UART7
		if(huart->Instance==UART7){
			__UART7_CLK_ENABLE();
		}
	#endif

	#ifdef UART8
		if(huart->Instance==UART8){
			__UART8_CLK_ENABLE();
		}
	#endif
}

#ifdef HAL_SPI_MODULE_ENABLED
void Clock_EnableSPI(SPI_HandleTypeDef *hspi){

	#ifdef SPI1
		if(hspi->Instance==SPI1){
			__HAL_RCC_SPI1_CLK_ENABLE();
		}
	#endif

	#ifdef SPI2
		if(hspi->Instance==SPI2){
			__HAL_RCC_SPI2_CLK_ENABLE();
		}
	#endif

	#ifdef SPI3
		if(hspi->Instance==SPI3){
			__HAL_RCC_SPI3_CLK_ENABLE();
		}
	#endif

	#ifdef SPI4
		if(hspi->Instance==SPI4){
			__HAL_RCC_SPI4_CLK_ENABLE();
		}
	#endif

	#ifdef SPI5
		if(hspi->Instance==SPI5){
			__HAL_RCC_SPI5_CLK_ENABLE();
		}
	#endif

	#ifdef SPI6
		if(hspi->Instance==SPI6){
			__HAL_RCC_SPI6_CLK_ENABLE();
		}
	#endif

	#ifdef SPI7
		if(hspi->Instance==SPI7){
			__HAL_RCC_SPI7_CLK_ENABLE();
		}
	#endif

	#ifdef SPI8
		if(hspi->Instance==SPI8){
			__HAL_RCC_SPI8_CLK_ENABLE();
		}
	#endif

}
#endif
