/**
  ******************************************************************************
  * File Name          : flash.h
  * Author
  * Description        : This file handles flash memory
  *
  * How to use this library?
  *
  ******************************************************************************/


#include "flash.h"
//#include "lite_leds.h"

HAL_StatusTypeDef FLASH_WriteSingleWord(uint8_t address, uint32_t word){

	static FLASH_EraseInitTypeDef EraseInitStruct;
	
	uint32_t i = 0;
	uint32_t PageError = 0;
	uint32_t page[FLASH_PAGE_SIZE/4];

	// odemče FLASH, vymaže požadovanou stránku a nahraje novou
	HAL_FLASH_Unlock();

	// načte flash page do RAM
	for(i=0; i<(FLASH_PAGE_SIZE/4); i++){
		page[i] =  *(__IO uint32_t *)(ADDR_FLASH_DEFAULT_PAGE+4*i);
	}

	// nahradí požadovaný záznam
	page[address] = word;              

			EraseInitStruct.TypeErase = TYPEERASE_PAGEERASE;
			EraseInitStruct.PageAddress = ADDR_FLASH_DEFAULT_PAGE;
			EraseInitStruct.NbPages = 1;

			if (HAL_FLASHEx_Erase(&EraseInitStruct, &PageError) != HAL_OK) {
				return HAL_ERROR;
			}
                              
		for(i=0; i<(FLASH_PAGE_SIZE/4); i++){
			if (HAL_FLASH_Program(TYPEPROGRAM_WORD, (ADDR_FLASH_DEFAULT_PAGE+4*i), page[i]) != HAL_OK) {
				return HAL_ERROR;
			}
		}


	// ověří, že se stránka dobře zapsala
	for(i=0; i<(FLASH_PAGE_SIZE/4); i++){
		if(page[i] != *(__IO uint32_t *)(ADDR_FLASH_DEFAULT_PAGE+4*i)){
			return HAL_ERROR;
		}
	}

	HAL_FLASH_Lock();         

	return HAL_OK;

}

HAL_StatusTypeDef FLASH_ReadSingleWord(uint8_t address, uint32_t *word){

	word = (uint32_t*)(ADDR_FLASH_DEFAULT_PAGE+4*address);

	return HAL_OK;
}

/**
  * @brief  This function is executed in case of error occurrence on RGB LED module.
  * @param  None
  * @retval None
  */
__weak void FLASH_Error_Handler(void){

}
