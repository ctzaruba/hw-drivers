/**
  ******************************************************************************
  * @file    kit_general.c
  * @author  Ing. Martin Borýsek
  * @version V1.0.0
  * @date    3.8. 2015
  * @brief   This file includes Board Support Package (BSP) driver.
  ******************************************************************************/

#include "kit_general.h"

GPIO_TypeDef* GPIO_PORT[PINn] = {PA0_GPIO_PORT,
								 PA1_GPIO_PORT,
								 PA2_GPIO_PORT,
								 PA3_GPIO_PORT,
								 PA4_GPIO_PORT,
								 PA5_GPIO_PORT,
								 PA6_GPIO_PORT,
								 PA7_GPIO_PORT,
								 PA8_GPIO_PORT,
								 PA9_GPIO_PORT,
								 PA10_GPIO_PORT,
								 PA11_GPIO_PORT,
								 PA12_GPIO_PORT,
								 PA13_GPIO_PORT,
								 PA14_GPIO_PORT,
								 PA15_GPIO_PORT,
								 PB0_GPIO_PORT,
								 PB1_GPIO_PORT,
								 PB2_GPIO_PORT,
								 PB3_GPIO_PORT,
								 PB4_GPIO_PORT,
								 PB5_GPIO_PORT,
								 PB6_GPIO_PORT,
								 PB7_GPIO_PORT,
								 PB8_GPIO_PORT,
								 PB9_GPIO_PORT,
								 PB10_GPIO_PORT,
								 PB11_GPIO_PORT,
								 PB12_GPIO_PORT,
								 PB13_GPIO_PORT,
								 PB14_GPIO_PORT,
								 PB15_GPIO_PORT,
								 PC0_GPIO_PORT,
								 PC1_GPIO_PORT,
								 PC2_GPIO_PORT,
								 PC3_GPIO_PORT,
								 PC4_GPIO_PORT,
								 PC5_GPIO_PORT,
								 PC6_GPIO_PORT,
								 PC7_GPIO_PORT,
								 PC8_GPIO_PORT,
								 PC9_GPIO_PORT,
								 PC10_GPIO_PORT,
								 PC11_GPIO_PORT,
								 PC12_GPIO_PORT,
								 PC13_GPIO_PORT,
								 PD2_GPIO_PORT};

const uint16_t GPIO_PIN[PINn] = {PA0_PIN,
								 PA1_PIN,
								 PA2_PIN,
								 PA3_PIN,
								 PA4_PIN,
								 PA5_PIN,
								 PA6_PIN,
								 PA7_PIN,
								 PA8_PIN,
								 PA9_PIN,
								 PA10_PIN,
								 PA11_PIN,
								 PA12_PIN,
								 PA13_PIN,
								 PA14_PIN,
								 PA15_PIN,
								 PB0_PIN,
								 PB1_PIN,
								 PB2_PIN,
								 PB3_PIN,
								 PB4_PIN,
								 PB5_PIN,
								 PB6_PIN,
								 PB7_PIN,
								 PB8_PIN,
								 PB9_PIN,
								 PB10_PIN,
								 PB11_PIN,
								 PB12_PIN,
								 PB13_PIN,
								 PB14_PIN,
								 PB15_PIN,
								 PC0_PIN,
								 PC1_PIN,
								 PC2_PIN,
								 PC3_PIN,
								 PC4_PIN,
								 PC5_PIN,
								 PC6_PIN,
								 PC7_PIN,
								 PC8_PIN,
								 PC9_PIN,
								 PC10_PIN,
								 PC11_PIN,
								 PC12_PIN,
								 PC13_PIN,
								 PD2_PIN};

GPIO_TypeDef* BUTTON_PORT[BUTTONn] = {USR_BUTTON_GPIO_PORT};

const uint16_t BUTTON_PIN[BUTTONn] = {USR_BUTTON_PIN};

const uint16_t BUTTON_IRQn[BUTTONn] = {USR_BUTTON_EXTI_IRQn};
                                       
USART_TypeDef* COM_USART[COMn] = {KIT_RS485,
									KIT_FTDI};

GPIO_TypeDef* COM_TX_PORT[COMn] = {KIT_RS485_TX_GPIO_PORT,
									KIT_FTDI_TX_GPIO_PORT};

GPIO_TypeDef* COM_RX_PORT[COMn] = {KIT_RS485_RX_GPIO_PORT,
									KIT_FTDI_RX_GPIO_PORT};

const uint16_t COM_TX_PIN[COMn] = {KIT_RS485_TX_PIN,
									KIT_FTDI_TX_PIN};

const uint16_t COM_RX_PIN[COMn] = {KIT_RS485_RX_PIN,
									KIT_FTDI_RX_PIN};

const uint16_t COM_TX_AF[COMn] = {KIT_RS485_TX_AF,
									KIT_FTDI_TX_AF};

const uint16_t COM_RX_AF[COMn] = {KIT_RS485_RX_AF,
									KIT_FTDI_RX_AF};

const uint16_t COM_IRQn[COMn] = {KIT_RS485_IRQn,
                                    KIT_FTDI_IRQn};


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

/**
  * @brief  Configures button GPIO and EXTI Line.
  * @param  Button: Button to be configured
  *          This parameter can be one of the following values:
  *            @arg  BUTTON_USR
  * @param  Button_Mode: Button mode
  *          This parameter can be one of the following values:
  *            @arg  BUTTON_MODE_GPIO: Button will be used as simple IO
  *            @arg  BUTTON_MODE_EXTI: Button will be connected to EXTI line 
  *                                    with interrupt generation capability  
  * @retval None
  */

void BSP_PB_Init(Button_TypeDef Button, ButtonMode_TypeDef Button_Mode)
{
  GPIO_InitTypeDef GPIO_InitStruct;
  
  // Enable the BUTTON clock
  BUTTONx_GPIO_CLK_ENABLE(Button);
  
  // ovìøit, jestli je potøeba
  __HAL_RCC_GPIOA_CLK_ENABLE();

  if(Button_Mode == BUTTON_MODE_GPIO)
  {
    // Configure Button pin as input
    GPIO_InitStruct.Pin = BUTTON_PIN[Button];
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_HIGH;
    HAL_GPIO_Init(BUTTON_PORT[Button], &GPIO_InitStruct);
  }
  
  if(Button_Mode == BUTTON_MODE_EXTI)
  {
    // Configure Button pin as input with External interrupt
    GPIO_InitStruct.Pin = BUTTON_PIN[Button];
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_HIGH;
    GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
    HAL_GPIO_Init(BUTTON_PORT[Button], &GPIO_InitStruct);
    
    // Enable and set Button EXTI Interrupt to the lowest priority
    HAL_NVIC_SetPriority((IRQn_Type)(BUTTON_IRQn[Button]), 0x0F, 0x00);
    HAL_NVIC_EnableIRQ((IRQn_Type)(BUTTON_IRQn[Button]));
  }
}


/**
  * @brief  Returns the selected button state.
  * @param  Button: Button to be checked
  *          This parameter can be one of the following values:
  *            @arg  BUTTON_WAKEUP: Wakeup Push Button 
  *            @arg  BUTTON_TAMPER: Tamper Push Button 
  *            @arg  BUTTON_KEY: Key Push Button
  * @retval The Button GPIO pin value
  */
uint32_t BSP_PB_GetState(Button_TypeDef Button)
{
  return HAL_GPIO_ReadPin(BUTTON_PORT[Button], BUTTON_PIN[Button]);
}                         

void BSP_COM_Init(COM_TypeDef COM, UART_HandleTypeDef *huart)
{
  GPIO_InitTypeDef GPIO_InitStruct;

  KIT_COMx_TX_GPIO_CLK_ENABLE(COM);
  KIT_COMx_RX_GPIO_CLK_ENABLE(COM);

  KIT_COMx_CLK_ENABLE(COM);

  // Configure USART Tx as alternate function
  GPIO_InitStruct.Pin = COM_TX_PIN[COM];
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Speed = GPIO_SPEED_HIGH;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Alternate = COM_TX_AF[COM];
  HAL_GPIO_Init(COM_TX_PORT[COM], &GPIO_InitStruct);

  // Configure USART Rx as alternate function
  GPIO_InitStruct.Pin = COM_RX_PIN[COM];
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Alternate = COM_RX_AF[COM];
  HAL_GPIO_Init(COM_RX_PORT[COM], &GPIO_InitStruct);

  // USART configuration
  huart->Instance = COM_USART[COM];

  // Interrupt

  HAL_NVIC_SetPriority(COM_IRQn[COM], 0, 0);
  HAL_NVIC_EnableIRQ(COM_IRQn[COM]);

  HAL_UART_Init(huart);
}
