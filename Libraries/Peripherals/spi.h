/**
  ******************************************************************************
  * File Name          : spi.h
  * Description        : This file handles SPI bus
  ******************************************************************************/

#ifndef __SPI_H
#define __SPI_H

#include "stm32xxxx_hal.h"
#include "stm32xxxx_clock.h"
#include <stdio.h>
#include <string.h>

/*
 * Tady si uživatel specifikuje nastavení jednotlivých U(S)ARTů, velikost bufferů etc.
 */
#include "config_spi.h"

#ifdef __cplusplus
 extern "C" {
#endif

// inicializace SPI
void SPI_Pins_Init(
  GPIO_TypeDef* GPIO_PortMOSI,
  GPIO_TypeDef* GPIO_PortMISO,
  GPIO_TypeDef* GPIO_PortCLK,
  GPIO_TypeDef* GPIO_PortSS,
  uint16_t GPIO_PinMOSI,
  uint16_t GPIO_PinMISO,
  uint16_t GPIO_PinCLK,
  uint16_t GPIO_PinSS
);

#ifdef __cplusplus
}
#endif

#endif /* __SPI */
