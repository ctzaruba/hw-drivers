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
   uint8_t direction; // směr rozhraní (IN, OUT)..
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
#define MSG_LIST_MAX_LENGTH		128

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

/*
typedef enum
{
	ADD_CRLF		= 0x00,
	REMOVE_CRLF		= 0x01,
	KEEP_CRLF		= 0x02
} MsgList_EndingTypeDef;
*/

/*
typedef enum
{
	PRIORITY_NORMAL		= 0x00, // zprávy se budou přidávat na KONEC seznamu
	PRIORITY_HIGH		= 0x01	// zprávy se budou přidávat na ZAČÁTEK seznamu
} MsgList_PriorityTypeDef;
*/

/*
typedef enum
{
	DELETE_FIRST		= 0x00,
	DELETE_LAST			= 0x01
} MsgList_SpecifierTypeDef;
*/

typedef enum
{
	DIR_IN	= 0x00,
	DIR_OUT	= 0x01
} MsgList_DirectionTypeDef;

// inicializace
MsgList_StatusTypeDef msgListInit();

// přidá nový prvek do msglistu
MsgList_StatusTypeDef msgListAdd(uint8_t itfNum, MsgList_DirectionTypeDef dir, char *msg, uint32_t len);

// přečte první prvek v msglistu (NESMAŽE HO)
MsgList_StatusTypeDef msgListRead(uint8_t *itfNum, MsgList_DirectionTypeDef dir, char *msg, uint32_t *len);

// vyjme první prvek z msglistu (SMAŽE HO)
MsgList_StatusTypeDef msgListGet(uint8_t *itfNum, MsgList_DirectionTypeDef dir, char *msg, uint32_t *len);

// prohledá msglist a přečte první prvek na konkrétním itfnum (NESMAŽE HO)
MsgList_StatusTypeDef msgListReadFromItf(uint8_t itfNum, uint8_t MsgList_DirectionTypeDef, char *msg, uint32_t *len);

// prohledá msglist a vyjme první prvek z konkrétního itfnum (SMAŽE HO)
MsgList_StatusTypeDef msgListGetFromItf(uint8_t itfNum, uint8_t MsgList_DirectionTypeDef, char *msg, uint32_t *len);

// délka celého listu
uint32_t msgListLength(uint8_t dir);

// délka listu konkrétního interface
uint32_t msgListLengthItf(uint8_t itfNum, uint8_t dir);

// zatím netřeba
//MsgList_StatusTypeDef msgListDelete(MsgList_SpecifierTypeDef specifier);

#ifdef __cplusplus
}
#endif

#endif /* __MSG_H */
