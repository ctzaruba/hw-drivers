/**
  ******************************************************************************
  * File Name          : spi.c
  * Author
  * Description        : This file handles SPI
  *
  * How to use this library?
  ******************************************************************************/
    
#include "spi.h"

void SPI_Pins_Init(
  GPIO_TypeDef* GPIO_PortMOSI,
  GPIO_TypeDef* GPIO_PortMISO,
  GPIO_TypeDef* GPIO_PortCLK,
  GPIO_TypeDef* GPIO_PortSS,
  uint16_t GPIO_PinMOSI,
  uint16_t GPIO_PinMISO,
  uint16_t GPIO_PinCLK,
  uint16_t GPIO_PinSS
){

	GPIO_InitTypeDef GPIO_InitStruct;

  Clock_EnablePort(GPIO_PortMOSI);
  Clock_EnablePort(GPIO_PortMISO);
  Clock_EnablePort(GPIO_PortCLK);
  Clock_EnablePort(GPIO_PortSS);

}
