/**
  ******************************************************************************
  * File Name          : device_list.h
  * Description        : 
  ******************************************************************************/

#ifndef __LOGGER_H
#define __LOGGER_H

#ifdef __cplusplus
 extern "C" {
#endif

#include "stm32xxxx_hal.h"

#include <stdio.h>
#include <inttypes.h>
#include <stdlib.h>
#include <string.h>


#ifdef __cplusplus
}
#endif

#define LOGGER_AUTO_CLEAN			(1)		// Po startu zarizeni automaticky cisti log soubor (0/1 - on/off)

#define FILE_NAME_LOGGER			"Log.txt"
#define FILE_NAME_LOGGER_TEMP		"LogTemp.txt"

#define	LOGGER_LEFT_BYTES			(4096)


#define LOG_ERR					(0b0001)
#define LOG_WARN				(0b0010)
#define LOG_DEB					(0b0100)

#define LOG_ALLOW_MASK			(0b0110)




FRESULT Logger_Init(void);
FRESULT Logger_ShorterLog(unsigned long ulSize);
FRESULT Logger_AddText(unsigned char ucLvl, char * pcText);


#endif /* __LOGGER_H */
