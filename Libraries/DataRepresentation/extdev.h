/**
  ******************************************************************************
  * File Name          : extdev.h
  * Description        : This file handles message storing
  ******************************************************************************/

#ifndef __EXTDEV_H
#define __EXTDEV_H

#ifdef __cplusplus
 extern "C" {
#endif

#include "stm32xxxx_hal.h"
#include "stdio.h"
#include "stdint.h"
#include <stdlib.h>
#include <string.h>
#include "list.h"

typedef enum
{
	EXTDEV_LIST_OK      = 0x00, // vse OK
	EXTDEV_LIST_ERROR   = 0x01, // chyba
	EXTDEV_LIST_EMPTY   = 0x02, // list je prazdny
	EXTDEV_LIST_FULL    = 0x03, // list je plny
	EXTDEV_LIST_EXIST   = 0x04, // pri pridavani zarizeni existuje
	EXTDEV_LIST_MISSING = 0x05	// pri odebirani zarizeni neexistuje
} ExtDevList_TypeDef;

typedef enum
{
	EXTDEV_STATUS_AVAILABLE	= 0b00000001,	// zařízení je přítomno na sběrnici
	EXTDEV_STATUS_KNOWN		= 0b00000010,	// zařízení mám uloženo v paměti (např. na kartě) a znám ho
	EXTDEV_STATUS_WORKING	= 0b00000100,	// pokud je zařízení přítomno na sběrnici a zároveň ho mám uložené, prohlásím ho za funkční
	EXTDEV_STATUS_TIMEOUT	= 0b00001000,	// zařízení neodpovědělo při posledním dotazu
	EXTDEV_STATUS_DEAD		= 0b00010000	// zařízení jsem prohlásil za mrtvé/odpojené a dál se s ním nebudu bavit
} ExtDevList_StatusTypeDef;

struct node_extdev_struct {
   struct node_exttdev_struct *next;
   uint8_t	interface;     	// druh připojení (1 drát, 2 bezdrát)
   uint32_t address; 		// adresa zařízení
   uint32_t configuration;	// hardwarová konfigurace zařízení, popř. model, hw verze atd..
   uint32_t intState;		// jeho vnitřní stav (zapnuto, vypnuto, analogová hodnota)
   uint32_t type;			// typ zařízení (vypínač, světlo...)
   uint8_t	status;			// status zařízení (viz StatusTypeDef)
   uint32_t timeoutCnt;		// při každé detekci timeoutu se counter inkrementuje
};

void 				External_DevListInit(void);

ExtDevList_TypeDef	External_DevListAddDev(struct node_extdev_struct device);
ExtDevList_TypeDef	External_DevListChangeDev(struct node_extdev_struct *device, uint32_t cnt);
ExtDevList_TypeDef 	External_DevListIsInListInt(uint32_t ulAddress);
ExtDevList_TypeDef 	External_DevListIsInList(uint8_t* pucAddress);
ExtDevList_TypeDef	External_DevListGetDev(struct node_extdev_struct *device, uint32_t cnt);
ExtDevList_TypeDef	External_DevListRemoveDev(struct node_extdev_struct device);

uint32_t			External_DevListLength();

#ifdef __cplusplus
}
#endif

#endif /* __EXTDEV_H */
