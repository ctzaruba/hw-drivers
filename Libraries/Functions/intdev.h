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

#include "filesystem.h"
#include "ff.h"
#include "msg.h"
#include "ff_gen_drv.h"
#include "sd_diskio.h"
#include "interface_usb_list.h"
#include "main.h"

typedef enum
{
	INTDEV_LIST_OK      = 0x00, // vse OK
 	INTDEV_LIST_ERROR   = 0x01, // chyba
 	INTDEV_LIST_EMPTY   = 0x02, // list je prazdny
 	INTDEV_LIST_FULL    = 0x03, // list je plny
 	INTDEV_LIST_EXIST   = 0x04, // pri pridavani zarizeni existuje
 	INTDEV_LIST_MISSING = 0x05	// pri odebirani zarizeni neexistuje
} IntDevList_TypeDef;

struct node_intdev_struct {
	uint32_t address; 		// adresa zařízení
};

#define FILE_NAME_LIST_DEV			"DevList.txt"
#define FILE_NAME_LIST_DEV_TEMP 	"Temp.txt"
//#define FILE_NAME_LIST_ERR			"ErrList.txt"

#define FILE_HEADER_LIST_DEV		"# DEVICE LIST 0.00\n"
//#define FILE_HEADER_LIST_DEV_LENGTH (18)

//#define FILE_ERR_HANDLE_ALLOW		(1)
#define ADDRESS_LENGTH				(8)

IntDevList_TypeDef	Internal_DevListInit(void);

IntDevList_TypeDef	Internal_DevListAddDev(struct node_intdev_struct device);
IntDevList_TypeDef	Internal_DevListChangeDev(struct node_intdev_struct device);
IntDevList_TypeDef	Internal_DevListGetDev(struct node_intdev_struct *device, uint32_t cnt);
IntDevList_TypeDef	Internal_DevListRemoveDev(struct node_intdev_struct device);

// toto budou interní funkce
//IntDevList_TypeDef	Internal_DevListIsDevInList(char * pcDevAddr);
//unsigned char AreStringsEqual(char * pcOne, char * pcTwo, unsigned int iLength);
//inline unsigned char IsLineComment(char * pcLine);

uint32_t			Internal_DevListLength();

#ifdef __cplusplus
}
#endif

#endif /* __INTDEV_H */
