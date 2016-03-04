/**
  ******************************************************************************
  * File Name          : flash.h
  * Description        : This file handles FLASH memory for address, groups and settings
  ******************************************************************************/

#ifndef __FLASH_H
#define __FLASH_H

#ifdef __cplusplus
 extern "C" {
#endif

#include "stm32xxxx_hal.h"

#if defined(STM32L151xD) || defined(STM32L151xDX)
#define ADDR_FLASH_DEFAULT_PAGE			((uint32_t)0x08007F00)
#endif

#if defined(STM32F030F4P6) // kit LITE030, malý 20 nožičkový šváb
#define ADDR_FLASH_DEFAULT_PAGE 		((uint32_t)0x08003C00) // posledni stranka v 16kB
#elif defined(STM32F030x6) // wrlskit, 32 nožičkový šváb
#define ADDR_FLASH_DEFAULT_PAGE 		((uint32_t)0x08007C00) // posledni stranka v 32kB
#endif

#if defined(STM32F030K6T6)
#define ADDR_FLASH_DEFAULT_PAGE 		((uint32_t)0x08003C00) // posledni stranka v 16kB
#endif

#if defined(STM32F070xB)
 // page 48
 //http://www.st.com/web/en/resource/technical/document/reference_manual/DM00091010.pdf

#define ADDR_FLASH_DEFAULT_PAGE 		((uint32_t)0x0801F800) // posledni stranka ve 128kB
#endif

#if defined(STM32F070x6) // kit LITE070, malý 20 nožičkový šváb
 // page 48
 //http://www.st.com/web/en/resource/technical/document/reference_manual/DM00091010.pdf

#define ADDR_FLASH_DEFAULT_PAGE 		((uint32_t)0x08007C00) // posledni stranka v 32kB
#endif

HAL_StatusTypeDef  FLASH_WriteSingleWord(uint8_t address, uint32_t word);
HAL_StatusTypeDef  FLASH_ReadSingleWord(uint8_t address, uint32_t *word);
void FLASH_Error_Handler(void);

#ifdef __cplusplus
}
#endif

#endif /* __FLASH_H */
