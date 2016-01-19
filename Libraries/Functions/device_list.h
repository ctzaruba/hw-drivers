/**
  ******************************************************************************
  * File Name          : device_list.h
  * Description        : 
  ******************************************************************************/

#ifndef __DEVICE_LIST_H
#define __DEVICE_LIST_H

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
#define FILE_NAME_LIST_ERR			"ErrList.txt"

#define FILE_HEADER_LIST_DEV		"# DEVICE LIST 0.00\n\r"
#define FILE_HEADER_LIST_DEV_LENGTH (18)

#define FILE_ERR_HANDLE_ALLOW		(1)
#define ADDRESS_LENGTH				(8)




unsigned char DevList_Init(void);
unsigned char DevList_IsDeviceInList(char * pcDevAddr);
unsigned char DevList_AddDevice(char * pcDevAddr);
unsigned char DevList_RemoveDevice(char * pcDevAddrDeleted);
unsigned char AreStringsEqual(char * pcOne, char * pcTwo, unsigned int iLength);
inline unsigned char IsLineCommnet(char * pcLine);


#endif /* __DEVICE_LIST_H */
