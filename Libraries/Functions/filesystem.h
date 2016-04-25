/**
  ******************************************************************************
  * File Name          : filesystem.h
  * Description        : 
  ******************************************************************************/

#ifndef __FILESYSTEM_H
#define __FILESYSTEM_H

#ifdef __cplusplus
 extern "C" {
#endif

#include "stm32xxxx_hal.h"

#include <stdio.h>
#include <inttypes.h>
#include <stdlib.h>
#include <string.h>
#include "ff.h"

typedef enum{
	FILESYSTEM_OK     = 0x00,
	FILESYSTEM_ERROR  = 0x01
} FS_TypeDef;



#ifdef __cplusplus
}
#endif

#define NUMBER_OF_RETRY 			(8)
#define ADDRESS_LENGTH				(8)



#define FILE_NAME_LIST_ERR			"ErrList.txt"

#define FILE_ERR_HANDLE_ALLOW		(1)


FRESULT FS_Init();
FRESULT FS_CreateFile( FIL *pFileObj, char * pcFileName);
FRESULT FS_OpenFile( FIL *pFileObj, char * pcFileName);
FRESULT FS_WriteTextToFile( FIL *pFileObj, char * pcText);
FRESULT FS_WriteDataToFile( FIL *pFileObj, char * pcData, uint32_t uwLength);

FRESULT FS_AppendTextToFile(FIL* fp, const char* pcText);
FRESULT FS_SaveFile( FIL *pFileObj);

FRESULT FS_ReadFile(FIL *pFileObj, char* pcBuff, unsigned int uiBytesToRead,  unsigned int * puiRealBytesCnt);
FRESULT FS_ReadNextLine(FIL *pFileObj, char* pcBuff, unsigned int uiBytesToRead);
FRESULT FS_CloseFile( FIL *pFileObj);
FRESULT FS_Format();
FRESULT FS_Stat(uint8_t* pcName, FILINFO* fno);
FRESULT FS_RenameFile( char * pcOldName, char * pcNewName);
FRESULT FS_RemoveFile( char * pcName);

FRESULT FS_ChangeDir(uint8_t* pcName);
inline FRESULT FS_GoToRoot(void);

unsigned char FS_EoF( FIL *pFileObj);
FRESULT FS_SeekToStart( FIL *pFileObj);

void Error_Handler(void);




#endif /* __FILESYSTEM_H */
