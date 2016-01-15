/**
  ******************************************************************************
  * File Name          : filesystem.c
  * Author             : Ing. Martin Borýsek
  * Description        : This library helps to work with files 
  *
  * How to use this library?
  *
  ******************************************************************************/
#include "filesystem.h"
#include "ff.h"
#include "ff_gen_drv.h"
#include "sd_diskio.h"


FATFS SDFatFs;  // File system object for SD card logical drive
FIL MyFile;     // File object
uint8_t res;    /* Return value for SD */
char SD_Path[4];  /* SD logical drive path */

// todo: něco s tím udělat
#ifndef NUMBER_OF_RETRY
#define NUMBER_OF_RETRY 16
#endif

Filesystem_TypeDef filesystemInit(){

	uint32_t i = 0;

	// pokusí se několikrát dokola inicializovat ovladač
	while(1){
		res = FATFS_LinkDriver(&SD_Driver, SD_Path);
		if(res==FR_OK) break;

		if(i>NUMBER_OF_RETRY){
			return FILESYSTEM_ERROR;
		}
		i++;
		HAL_Delay(1);
	}

	// pokusí se několikrát dokola mountnout disk
	i=0;
	while(1){
		res = f_mount(&SDFatFs, (TCHAR const*)SD_Path, 0);
		if(res==FR_OK) break;

		if(i>NUMBER_OF_RETRY){
			return FILESYSTEM_ERROR;
		}
		i++;
		HAL_Delay(1);
	}

	return FILESYSTEM_OK;
}

/**
  * @brief  Gets Time from RTC
  * @param  None
  * @retval Time in DWORD
  */
DWORD get_fattime(void)
{
  /* USER CODE BEGIN get_fattime */
  return 0;
  /* USER CODE END get_fattime */
}
