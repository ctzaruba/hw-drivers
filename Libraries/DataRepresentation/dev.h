/**
  ******************************************************************************
  * File Name          : dev.h
  * Description        : This file handles message storing
  ******************************************************************************/

#ifndef __DEV_H
#define __DEV_H

#ifdef __cplusplus
 extern "C" {
#endif

#include "stm32xxxx_hal.h"
#include "stdio.h"
#include "stdint.h"
#include <stdlib.h>
#include <string.h>
#include "list.h"
//#include "kit_general.h"

struct node_dev_struct {
   struct node_dev_struct *next;
   uint8_t	connection;     // druh připojení (1 drát, 2 bezdrát)
   uint32_t address; 		// adresa zařízení
   uint32_t config;			// hardwarová konfigurace zařízení, popř. model, hw verze atd..
   uint32_t state;			// jeho vnitřní stav (zapnuto, vypnuto, analogová hodnota)
   uint32_t type;			// typ zařízení (vypínač, světlo...)
   uint8_t	status;			// poznámka YODY (funguje normálně, timeout, zařízení se zabilo...)
   uint32_t timeoutCnt;		// při každé detekci timeoutu se counter inkrementuje
};

typedef enum
{
	DEV_LIST_OK      = 0x00,
	DEV_LIST_EMPTY   = 0x01,
	DEV_LIST_FULL    = 0x02
} DevList_StatusTypeDef;

typedef enum
{
	DEVICE_OK      		= 0x00,
	DEVICE_TIMEOUT		= 0x01,
	DEVICE_DEAD		    = 0x02
} Device_StatusTypeDef;

void devListInit(void);      
DevList_StatusTypeDef devListAdd(uint32_t address);

DevList_StatusTypeDef devListGetConfig(uint32_t address, uint32_t *config);
DevList_StatusTypeDef devListSetConfig(uint32_t address, uint32_t config);

DevList_StatusTypeDef devListGetState(uint32_t address, uint32_t *state);
DevList_StatusTypeDef devListSetState(uint32_t address, uint32_t state);

DevList_StatusTypeDef devListGetType(uint32_t address, uint32_t *type);
DevList_StatusTypeDef devListSetType(uint32_t address, uint32_t type);

DevList_StatusTypeDef devListGetStatus(uint32_t address, Device_StatusTypeDef *status);
DevList_StatusTypeDef devListSetStatus(uint32_t address, Device_StatusTypeDef status);

DevList_StatusTypeDef devListGetTimeoutCnt(uint32_t address, uint32_t *timeoutCnt);
DevList_StatusTypeDef devListIncrementTimeoutCnt(uint32_t address);
DevList_StatusTypeDef devListSetTimeoutCnt(uint32_t address, uint32_t timeoutCnt);

DevList_StatusTypeDef devListGetDev(uint8_t cnt, uint32_t *address);

uint8_t devListLength();

#ifdef __cplusplus
}
#endif

#endif /* __DEV_H */
