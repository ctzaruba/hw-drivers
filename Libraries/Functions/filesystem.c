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
//#include "kit_leds.h"
//#include "msg.h"
#include "ff_gen_drv.h"
#include "sd_diskio.h"
//#include "interface_usb_list.h"
#include "main.h"

FATFS SDFatFs;  // File system object for SD card logical drive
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
		ucRes = f_open(pFileObj, pcFileName, FA_CREATE_NEW | FA_WRITE | FA_READ);
		if(ucRes == FR_OK) return FR_OK;
		if(ucRes == FR_EXIST) return FR_EXIST;

		if(i > NUMBER_OF_RETRY){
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
		// FA_OPEN_ALWAYS - pokud soubor existuje, tak ho otevře; jinak ho prvně vytvoří a pak otevře
		ucRes = f_open(pFileObj, pcFileName, FA_WRITE | FA_READ | FA_OPEN_ALWAYS);
		if(ucRes == FR_OK) break;

		if(i > NUMBER_OF_RETRY){
			return ucRes;
		}
		i++;
		HAL_Delay(1);
	}
	return FR_OK;
}



FRESULT FS_WriteDataToFile( FIL *pFileObj, char * pcData, uint32_t uwLength){
	unsigned char i = 0, ucRes = FR_OK;
	unsigned int uiBytesWritten;

	while(1){
		ucRes = f_write(pFileObj, pcData, uwLength, (void *)&uiBytesWritten);
		if(ucRes==FR_OK) break;

		if(i > NUMBER_OF_RETRY){
			return ucRes;
		}
		i++;
		HAL_Delay(1);
	}
	return FS_SaveFile(pFileObj);

}


FRESULT FS_WriteTextToFile( FIL *pFileObj, char * pcText){
	return FS_WriteDataToFile(pFileObj, pcText, strlen(pcText));
}



FRESULT FS_AppendTextToFile(FIL* pFileObj, const char* pcText){
	unsigned char i = 0, ucRes = FR_OK;

	while(1){
		// Seek to end of the file to append data
		ucRes = f_lseek(pFileObj, f_size(pFileObj));
		ucRes = FS_WriteTextToFile(pFileObj, pcText);
		if(ucRes == FR_OK) break;

		if(i > NUMBER_OF_RETRY){
			return ucRes;
		}
		i++;
		HAL_Delay(1);
	}

	ucRes = FS_SaveFile(pFileObj);
	if(ucRes) return ucRes;

	return FR_OK;
}


FRESULT FS_SaveFile( FIL *pFileObj){
	unsigned char i = 0, ucRes = FR_OK;

	while(1){
		ucRes = f_sync(pFileObj);
		if(ucRes == FR_OK) break;

		if(i > NUMBER_OF_RETRY){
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
	}

	while(1){
		ucRes = f_read(pFileObj, pcBuff, uiBytesToRead, (unsigned int *)puiRealBytesCnt);
		if(ucRes == FR_OK) break;

		if(i > NUMBER_OF_RETRY){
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
	}
	ucRes = f_gets(pcBuff, uiBytesToRead, pFileObj);

	return ucRes;
}


FRESULT FS_CloseFile( FIL *pFileObj){
	unsigned char i = 0, ucRes = FR_OK;

	while(1){
		ucRes = f_close(pFileObj);
		if(ucRes == FR_OK) break;

		if(i > NUMBER_OF_RETRY){
			return ucRes;
		}
		i++;
		HAL_Delay(1);
	}
	return FR_OK;
}

FRESULT FS_Format(){
	unsigned char i = 0, ucRes = FR_OK;

	while(1){
		ucRes = f_mkfs((TCHAR const*)SD_Path, 0, 0);
		if(ucRes == FR_OK) break;

		if(i > NUMBER_OF_RETRY){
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
		return FR_INVALID_NAME;
	}

	while(1){
		ucRes = f_rename(pcOldName, pcNewName);
		if(ucRes == FR_OK) break;

		if(i > NUMBER_OF_RETRY){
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
		return FR_INVALID_NAME;
	}

	while(1){
		ucRes = f_unlink(pcName);
		if(ucRes == FR_OK) break;

		if(i > NUMBER_OF_RETRY){
			return ucRes;
		}
		i++;
		HAL_Delay(1);
	}
	return FR_OK;
}



// Change current directory
// change to dir1 under root dir use FS_ChangeDir("/dir1");
FRESULT FS_ChangeDir(uint8_t* pcName){
	unsigned char i = 0, ucRes = FR_OK;

	if ((pcName == NULL) ){
		return FR_INVALID_NAME;
	}

	while(1){
		// Seek to end of the file to append data
		ucRes = f_chdir(pcName);
		if(ucRes == FR_OK) break;

		if(i > NUMBER_OF_RETRY){
			/*
			sprintf(usbbuffer, "File SeekToStart ERROR #%d\n", ucRes);
			msgListAdd(usbOutcommingList, 0, usbbuffer, strlen(usbbuffer), PRIORITY_NORMAL);
			Error_Handler();
			*/
			return ucRes;
		}
		i++;
		HAL_Delay(1);
	}

	return FR_OK;

}

FRESULT FS_Stat(uint8_t* pcName, FILINFO* fno){
	unsigned char i = 0, ucRes = FR_OK;

	if ((pcName == NULL) ){
		return FR_INVALID_NAME;
	}

	while(1){
		// Seek to end of the file to append data
		ucRes = f_stat(pcName, fno);
		if(ucRes == FR_OK) break;

		if(i > NUMBER_OF_RETRY){
			return ucRes;
		}
		i++;
		HAL_Delay(1);
	}
	return FR_OK;
}


// Specified path is followed from the root directory if a heading separator is exist.
// If not, it is followed from the current directory set with f_chdir function.
// Relative path feature MUST BE enabled (_FS_RPATH == 1)
inline FRESULT FS_GoToRoot(void){
	return FS_ChangeDir("/..");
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
			/*
			sprintf(usbbuffer, "File SeekToStart ERROR #%d\n", ucRes);
			msgListAdd(usbOutcommingList, 0, usbbuffer, strlen(usbbuffer), PRIORITY_NORMAL);
			Error_Handler();
			*/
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

	//TM_RTC_t sTime;
	DWORD dwTime = 0;

	/*
	RTC_GetDate(&sTime);
	RTC_GetTime(&sTime);

	dwTime = (20 + sTime.year) << 25;
	dwTime |= (sTime.month << 21);
	dwTime |= (sTime.day  << 16);
	dwTime |= (sTime.hours << 11);
	dwTime |= (sTime.minutes << 5);
	dwTime |= (sTime.seconds);
	*/

	return dwTime;
}

