/**
  ******************************************************************************
  * File Name          : msg.h
  * Description        : This file handles message storing
  ******************************************************************************/

#ifndef __MSG_H
#define __MSG_H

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

struct node_msg_struct {
   struct node_msg_struct *next; // další prvek spojového seznamu; musí to tak být z definice list.h
   uint8_t itfNum; // číslo rozhraní, odkud přišel/odejde požadavek (např. sériovka0, 1, atd.)
   uint8_t len;
   char *msg; // ukazatel na pole znaků; samotná zpráva
};

typedef enum
{
	MSG_LIST_OK      = 0x00,
	MSG_LIST_EMPTY   = 0x01,
	MSG_LIST_FULL    = 0x02,
	MSG_LIST_ERROR	 = 0x03
} MsgList_StatusTypeDef;

// jaká je maximální velikost jedné fronty v msgList bufferu
#define MSG_LIST_MAX_LENGTH		16

/*
typedef enum
{
	USB_INCOMMING		= 0x00,
	USB_OUTCOMMING		= 0x01,
	SERIAL_INCOMMING	= 0x02,
	SERIAL_OUTCOMMING	= 0x03,
	WIRELESS_INCOMMING	= 0x04,
	WIRELESS_OUTCOMMING = 0x05
} MsgList_NameTypeDef;
*/

typedef enum
{
	ADD_CRLF		= 0x00,
	REMOVE_CRLF		= 0x01,
	KEEP_CRLF		= 0x02
} MsgList_EndingTypeDef;

typedef enum
{
	PRIORITY_NORMAL		= 0x00, // zprávy se budou přidávat na KONEC seznamu
	PRIORITY_HIGH		= 0x01	// zprávy se budou přidávat na ZAČÁTEK seznamu
} MsgList_PriorityTypeDef;

typedef enum
{
	DELETE_FIRST		= 0x00,
	DELETE_LAST			= 0x01
} MsgList_SpecifierTypeDef;

MsgList_StatusTypeDef msgListAdd(list_t list, uint8_t itfNum, char *msg, uint8_t len, MsgList_PriorityTypeDef priority);
MsgList_StatusTypeDef msgListGet(list_t list, uint8_t *itfNum, char *msg, uint8_t *len);
MsgList_StatusTypeDef msgListDelete(list_t list, MsgList_SpecifierTypeDef specifier);

#ifdef __cplusplus
}
#endif

#endif /* __MSG_H */
