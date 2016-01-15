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
#include "kit_leds.h"
#include "msg.h"
#include "ff_gen_drv.h"
#include "sd_diskio.h"
#include "interface_usb_list.h"
#include "main.h"

FATFS SDFatFs;  // File system object for SD card logical drive
//FIL MyFile;     // File object
//uint8_t res;    /* Return value for SD */
char SD_Path[4];  /* SD logical drive path */

SD_HandleTypeDef hsd;
HAL_SD_CardInfoTypedef SDCardInfo;

FIL FileDevList, FileDevListTemp;





FRESULT FS_Init(){
	uint32_t i = 0;
	unsigned char ucRes = FR_OK;

	// pokusí se několikrát dokola inicializovat ovladač
	while(1){
		ucRes = FATFS_LinkDriver(&SD_Driver, SD_Path);
		if(ucRes==FR_OK) break;

		if(i>NUMBER_OF_RETRY){
			return ucRes;
		}
		i++;
		HAL_Delay(1);
	}

	// pokusí se několikrát dokola mountnout disk
	i=0;
	while(1){
		ucRes = f_mount(&SDFatFs, (TCHAR const*)SD_Path, 0);
		if(ucRes==FR_OK) break;

		if(i>NUMBER_OF_RETRY){
			return ucRes;
		}
		i++;
		HAL_Delay(1);
	}

	return FR_OK;
}




// Vytvori novy soubor pro zapis s nazvem pcFileName. Handler na soubour je pFileObj.
// Pristup k souboru je read-write.
FRESULT FS_CreateFile( FIL *pFileObj, char * pcFileName){
	unsigned char i = 0, ucRes = FR_OK;

	while(1){
		ucRes = f_open(pFileObj, pcFileName, FA_CREATE_ALWAYS | FA_WRITE | FA_READ);
		if(ucRes == FR_OK) break;

		if(i > NUMBER_OF_RETRY){
			sprintf(usbbuffer, "File create ERROR #%d\n", ucRes);
			msgListAdd(usbOutcommingList, 0, usbbuffer, strlen(usbbuffer), PRIORITY_NORMAL);
			Error_Handler();
			return ucRes;
		}
		i++;
		HAL_Delay(1);
	}
	return FR_OK;
}

// 	Opens the file if it is existing. If not, a new file will be created.
FRESULT FS_OpenFile( FIL *pFileObj, char * pcFileName){
	unsigned char i = 0, ucRes = FR_OK;

	while(1){
		ucRes = f_open(pFileObj, pcFileName, FA_WRITE | FA_READ | FA_OPEN_ALWAYS);
		if(ucRes == FR_OK) break;

		if(i > NUMBER_OF_RETRY){
			sprintf(usbbuffer, "File opening ERROR #%d\n", ucRes);
			msgListAdd(usbOutcommingList, 0, usbbuffer, strlen(usbbuffer), PRIORITY_NORMAL);
			Error_Handler();
			return ucRes;
		}
		i++;
		HAL_Delay(1);
	}
	return FR_OK;
}

FRESULT FS_WriteToFile( FIL *pFileObj, char * pcText){
	unsigned char i = 0, ucRes = FR_OK;
	unsigned int uiBytesWritten;

	while(1){
		ucRes = f_write(pFileObj, pcText, strlen(pcText), (void *)&uiBytesWritten);
		if(ucRes==FR_OK) break;

		if(i > NUMBER_OF_RETRY){
			sprintf(usbbuffer, "File write ERROR #%d\n", ucRes);
			msgListAdd(usbOutcommingList, 0, usbbuffer, strlen(usbbuffer), PRIORITY_NORMAL);
			Error_Handler();
			return ucRes;
		}
		i++;
		HAL_Delay(1);
	}
	return FS_SaveFile(pFileObj);
}


FRESULT FS_AppendTextToFile(FIL* pFileObj, const char* pcText){
	unsigned char i = 0, ucRes = FR_OK;

	while(1){
		// Seek to end of the file to append data
		ucRes = f_lseek(pFileObj, f_size(pFileObj));
		ucRes = FS_WriteToFile(pFileObj, pcText);
		if(ucRes == FR_OK) break;

		if(i > NUMBER_OF_RETRY){
			sprintf(usbbuffer, "File write-append ERROR #%d\n", ucRes);
			msgListAdd(usbOutcommingList, 0, usbbuffer, strlen(usbbuffer), PRIORITY_NORMAL);
			Error_Handler();
			return ucRes;
		}
		i++;
		HAL_Delay(1);
	}

	return FS_SaveFile(pFileObj);
}


FRESULT FS_SaveFile( FIL *pFileObj){
	unsigned char i = 0, ucRes = FR_OK;

	while(1){
		ucRes = f_sync(pFileObj);
		if(ucRes == FR_OK) break;

		if(i > NUMBER_OF_RETRY){
			sprintf(usbbuffer, "File save ERROR #%d\n", ucRes);
			msgListAdd(usbOutcommingList, 0, usbbuffer, strlen(usbbuffer), PRIORITY_NORMAL);
			Error_Handler();
			return ucRes;
		}
		i++;
		HAL_Delay(1);
	}
	return FR_OK;
}


FRESULT FS_ReadFile(FIL *pFileObj, char* pcBuff, unsigned int uiBytesToRead,  unsigned int * puiRealBytesCnt){
	unsigned char i = 0, ucRes = FR_OK;

	if (uiBytesToRead < 0 ){
		return FILESYSTEM_OK;
	}
	if (pcBuff == NULL){
		return FILESYSTEM_ERROR;
		sprintf(usbbuffer, "File read ERROR - no space in buffer\n");
		msgListAdd(usbOutcommingList, 0, usbbuffer, strlen(usbbuffer), PRIORITY_NORMAL);
		Error_Handler();
		return ucRes;
	}

	while(1){
		ucRes = f_read(pFileObj, pcBuff, uiBytesToRead, (unsigned int *)puiRealBytesCnt);
		if(ucRes == FR_OK) break;

		if(i > NUMBER_OF_RETRY){
			sprintf(usbbuffer, "File read ERROR #%d\n", ucRes);
			msgListAdd(usbOutcommingList, 0, usbbuffer, strlen(usbbuffer), PRIORITY_NORMAL);
			Error_Handler();
			return ucRes;
		}
		i++;
		HAL_Delay(1);
	}
	return FR_OK;
}

// Read line by line
// Pointer uvnitr souboru zustava tam, kde jsem dokoncil cteni!
// The read string is terminated with a '\0'
FRESULT FS_ReadNextLine(FIL *pFileObj, char* pcBuff, unsigned int uiBytesToRead){
	unsigned char ucRes = FR_OK;

	if (pcBuff == NULL){
		return FILESYSTEM_ERROR;
		sprintf(usbbuffer, "File ReadNextLine ERROR - no space in buffer\n");
		msgListAdd(usbOutcommingList, 0, usbbuffer, strlen(usbbuffer), PRIORITY_NORMAL);
		Error_Handler();
		return ucRes;
	}
	pcBuff = f_gets(pcBuff, uiBytesToRead, pFileObj);

	return 0;
}


FRESULT FS_CloseFile( FIL *pFileObj){
	unsigned char i = 0, ucRes = FR_OK;

	while(1){
		ucRes = f_close(pFileObj);
		if(ucRes == FR_OK) break;

		if(i > NUMBER_OF_RETRY){
			sprintf(usbbuffer, "File close ERROR #%d\n", ucRes);
			msgListAdd(usbOutcommingList, 0, usbbuffer, strlen(usbbuffer), PRIORITY_NORMAL);
			Error_Handler();
			return ucRes;
		}
		i++;
		HAL_Delay(1);
	}
	return FR_OK;
}

FRESULT FS_RenameFile( char * pcOldName, char * pcNewName){
	unsigned char i = 0, ucRes = FR_OK;

	if ((pcOldName == NULL) || (pcNewName == NULL)){
		sprintf(usbbuffer, "File RenameFile - empty names\n");
		msgListAdd(usbOutcommingList, 0, usbbuffer, strlen(usbbuffer), PRIORITY_NORMAL);
		Error_Handler();
		return FR_INVALID_NAME;
	}

	while(1){
		ucRes = f_rename(pcOldName, pcNewName);
		if(ucRes == FR_OK) break;

		if(i > NUMBER_OF_RETRY){
			sprintf(usbbuffer, "File rename ERROR #%d\n", ucRes);
			msgListAdd(usbOutcommingList, 0, usbbuffer, strlen(usbbuffer), PRIORITY_NORMAL);
			Error_Handler();
			return ucRes;
		}
		i++;
		HAL_Delay(1);
	}
	return FR_OK;
}


FRESULT FS_RemoveFile( char * pcName){
	unsigned char i = 0, ucRes = FR_OK;

	if ((pcName == NULL) ){
		sprintf(usbbuffer, "File RemoveFile - empty name\n");
		msgListAdd(usbOutcommingList, 0, usbbuffer, strlen(usbbuffer), PRIORITY_NORMAL);
		Error_Handler();
		return FR_INVALID_NAME;
	}

	while(1){
		ucRes = f_unlink(pcName);
		if(ucRes == FR_OK) break;

		if(i > NUMBER_OF_RETRY){
			sprintf(usbbuffer, "File remove ERROR #%d\n", ucRes);
			msgListAdd(usbOutcommingList, 0, usbbuffer, strlen(usbbuffer), PRIORITY_NORMAL);
			Error_Handler();
			return ucRes;
		}
		i++;
		HAL_Delay(1);
	}
	return FR_OK;
}




// Vraci 1 kdyz bylo dosazeno konce soboru.
// Jinak vraci 0.
unsigned char FS_EoF( FIL *pFileObj){
	if((f_eof(pFileObj))){
		return 1;
	}else{
		return 0;
	}
}


FRESULT FS_SeekToStart( FIL *pFileObj){
	unsigned char i = 0, ucRes = FR_OK;

	while(1){
		// Seek to end of the file to append data
		ucRes = f_lseek(pFileObj, 0);
		if(ucRes == FR_OK) break;

		if(i > NUMBER_OF_RETRY){
			sprintf(usbbuffer, "File SeekToStart ERROR #%d\n", ucRes);
			msgListAdd(usbOutcommingList, 0, usbbuffer, strlen(usbbuffer), PRIORITY_NORMAL);
			Error_Handler();
			return ucRes;
		}
		i++;
		HAL_Delay(1);
	}

	return FR_OK;
}



/**
  * @brief  This function is executed in case of error occurrence.
  * @param  None
  * @retval None
  */
void Error_Handler(void) {
	#if FILE_ERR_HANDLE_ALLOW == 1
		BSP_LED_Off(RED1);
		BSP_LED_Off(RED2);
		while(1){
			BSP_LED_Toggle(RED1);
			BSP_LED_Toggle(RED2);
			HAL_Delay(200);
		}
	#endif
}

/**
  * @brief  Gets Time from RTC
  * @param  None
  * @retval Time in DWORD
  */
DWORD get_fattime(void){
	TM_RTC_t sTime;
	DWORD dwTime = 0;

	RTC_GetDate(&sTime);
	RTC_GetTime(&sTime);

	dwTime = (20 + sTime.year) << 25;
	dwTime |= (sTime.month << 21);
	dwTime |= (sTime.day  << 16);
	dwTime |= (sTime.hours << 11);
	dwTime |= (sTime.minutes << 5);
	dwTime |= (sTime.seconds);

	return dwTime;
}

