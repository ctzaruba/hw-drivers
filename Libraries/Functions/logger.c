/**
  ******************************************************************************
  * File Name          : logger.c
  * Author             : Ing. Martin Borýsek
  * Description        : This library helps to work with files 
  *
  * How to use this library?
  *
  ******************************************************************************/
#include "filesystem.h"
#include "logger.h"
#include "ff.h"
//#include "kit_leds.h"
#include "msg.h"
#include "ff_gen_drv.h"
#include "sd_diskio.h"
#include "interface_usb_list.h"
#include "main.h"
//#include "kit_time.h"


FIL FileLogger, FileLoggerTemp;



FRESULT Logger_Init(void){
	char ucRes = FR_OK;
	unsigned long ulSize;

	ucRes = FS_OpenFile(&FileLogger, FILE_NAME_LOGGER);
	if(ucRes != FR_OK){
		return ucRes;
	}

#if LOGGER_AUTO_CLEAN == 1
	// Velikost logu je:
	ulSize = f_size(&FileLogger);
	if(ulSize > LOGGER_LEFT_BYTES*2){
		ucRes = Logger_ShorterLog(ulSize);
	}
#endif
	return ucRes;
}

FRESULT Logger_ShorterLog(unsigned long ulSize){
	char ucRes = 0, ucCntr = 0, pcBuff[128];
	unsigned long ulLength = 0;

	ucRes = FS_CreateFile(&FileLoggerTemp, FILE_NAME_LOGGER_TEMP);
	ucRes = FS_SeekToStart(&FileLogger);
	if (ucRes != FR_OK){
		return 2; // Problem s FS.
	}

	// projedu psotupne cely txt soubor
	while(FS_EoF(&FileLogger) == 0){
		FS_ReadNextLine(&FileLogger, pcBuff, 128);
		ulLength += strlen(pcBuff);

		if(ulLength > (ulSize - LOGGER_LEFT_BYTES)){
			FS_AppendTextToFile(&FileLoggerTemp, pcBuff);
		}
	}

	ucRes = FS_CloseFile(&FileLogger);	// Zavru originalni soubor
	ucRes = FS_RemoveFile(FILE_NAME_LOGGER);	// Odstaranim orig. soubor
	ucRes = FS_CloseFile(&FileLoggerTemp); // Zavru i docasny soubor
	ucRes = FS_RenameFile(FILE_NAME_LOGGER_TEMP, FILE_NAME_LOGGER); // prejmenuju docasny na originalni
	ucRes = FS_OpenFile(&FileLogger, FILE_NAME_LOGGER);	// Originalni zpatky otviram pro dalsi praci s nim
	if (ucRes != FR_OK){
		return 2; // Problem s FS.
	}
}


FRESULT Logger_AddText(unsigned char ucLvl, char * pcText){
	/*
	char pcTimeStamp[60], pcTime[15];
	TM_RTC_t sTime;


	if(pcText == NULL){
		return 1;
	}

	// Pokud je logovaci uroven mimo masku, neloguju danou uroven.
	if((ucLvl & LOG_ALLOW_MASK) == 0){
		return 0;
	}

	RTC_GetTime(&sTime);
	strcpy(pcTimeStamp, "\n\r");
	TM_RTC_DateToString(&sTime, pcTime);
	strcat(pcTimeStamp, pcTime);
	strcat(pcTimeStamp, " ");
	TM_RTC_TimeToString(&sTime, pcTime);
	strcat(pcTimeStamp, pcTime);
	strcat(pcTimeStamp, ": ");

	if(FS_AppendTextToFile(&FileLogger, pcTimeStamp) != FR_OK){ // Pridam ho tam.
		return 2; // Pridani se nepovedlo kvuli FS.
	}
	if(FS_AppendTextToFile(&FileLogger, pcText) != FR_OK){ // Pridam ho tam.
		return 2; // Pridani se nepovedlo kvuli FS.
	}
	return 0; // Pridani je ok.
	*/
}





