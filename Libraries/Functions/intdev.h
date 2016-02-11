/**
  ******************************************************************************
  * File Name          : intdev.h
  * Description        : 
  ******************************************************************************/

#ifndef __INTDEV_H
#define __INTDEV_H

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


#define FILE_NAME_LIST_DEV			"DevList.txt"
#define FILE_NAME_LIST_DEV_TEMP 	"Temp.txt"
//#define FILE_NAME_LIST_ERR			"ErrList.txt"

#define FILE_HEADER_LIST_DEV		"# DEVICE LIST 0.00\n"
//#define FILE_HEADER_LIST_DEV_LENGTH (18)

//#define FILE_ERR_HANDLE_ALLOW		(1)
#define ADDRESS_LENGTH				(8)

unsigned char	Internal_DevListInit(void);
unsigned char	Internal_DevListIsDevInList(char * pcDevAddr);
unsigned char	Internal_DevListAddDev(char * pcDevAddr);
int 			Internal_DevListLength();
unsigned char	Internal_DevListGetDev(char * pcDevAddr, uint32_t cnt);
unsigned char	Internal_DevListRemoveDev(char * pcDevAddrDeleted);

unsigned char AreStringsEqual(char * pcOne, char * pcTwo, unsigned int iLength);
inline unsigned char IsLineComment(char * pcLine);


#endif /* __INTDEV_H */
