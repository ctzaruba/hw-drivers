/*
 * serial_boot.h
 *
 *  Created on: 27. 1. 2016
 *      Author: Viktor
 */

#ifndef APPLICATION_BOOT_COMMON_H_
#define APPLICATION_BOOT_COMMON_H_

#include "main.h"

#define	BOOT_MASTER
#ifndef BOOT_MASTER
	#define BOOT_SLAVE
#endif



#define BOOT_PCKT_SIZE_DATA 		(28)
#define BOOT_PCKT_SIZE_ALL			(32)

#define BOOT_UART_TIME_OUT			(5000)	// Timeout v ms

#define BOOT_REPEAT_THRESHOLD		((uint8_t)5)	// Kolikrat budu opakovat pokus o prenos



#define	BS_ACK					(90)
#define	BS_FLASH_ME				(100)
#define	BS_INFO_PCKT			(110)
#define	BS_DATA_PCKT			(1000)



#ifdef BOOT_DBG_MSG
	#define BOOT_MSG_FLASH_ME			((uint8_t *)"iFlashMe\n")
	#define BOOT_MSG_ACK				((uint8_t *)"iACK\n")
	#define BOOT_MSG_BAD_CRC			((uint8_t *)"iNAK:CRC\n")
	#define BOOT_MSG_UNKNOWN_PCKT		((uint8_t *)"NAK:UNKN PCKT\n")
	#define BOOT_MSG_PCKT_NUM_ERR		((uint8_t *)"NAK:BAD PCKT NUM\n")
	#define BOOT_MSG_TIMEOUT_LENGTH		((uint8_t *)"NAK:TO:BIN LEN\n")
	#define BOOT_MSG_TIMEOUT_DATA		((uint8_t *)"NAK:TO:BIN DATA\n")
	#define BOOT_MSG_FLASH_WRITE_FAIL	((uint8_t *)"NAK:FLASH WR\n")
	#define BOOT_MSG_FLASH_ERASE_FAIL	((uint8_t *)"NAK:FLASH ER\n")
	#define BOOT_MSG_BUFF_OVERRUN		((uint8_t *)"NAK:BUFF\n")
	#define BOOT_MSG_BIN_TOO_LARGE		((uint8_t *)"NAK:BIN TOO LARGE\n")
	#define BOOT_MSG_BOOT_DONE			((uint8_t *)"BootDone\n")
#else
	#define BOOT_MSG_FLASH_ME			((uint8_t *)"iFlashMe\n")
	#define BOOT_MSG_ACK				((uint8_t *)"iACK\n")
	#define BOOT_MSG_NAK				((uint8_t *)"iNAK\n")
	#define BOOT_MSG_BAD_CRC			BOOT_MSG_NAK
	#define BOOT_MSG_UNKNOWN_PCKT		BOOT_MSG_NAK
	#define BOOT_MSG_PCKT_NUM_ERR		BOOT_MSG_NAK
	#define BOOT_MSG_TIMEOUT_LENGTH		BOOT_MSG_NAK
	#define BOOT_MSG_TIMEOUT_DATA		BOOT_MSG_NAK
	#define BOOT_MSG_FLASH_WRITE_FAIL	BOOT_MSG_NAK
	#define BOOT_MSG_FLASH_ERASE_FAIL	BOOT_MSG_NAK
	#define BOOT_MSG_BUFF_OVERRUN		BOOT_MSG_NAK
	#define BOOT_MSG_BIN_TOO_LARGE		BOOT_MSG_NAK
	#define BOOT_MSG_BOOT_DONE			((uint8_t *)"iBootDone\n")
#endif

#define BOOT_PCK_ID_INFO			('i')
#define BOOT_PCK_ID_DATA			('d')


uint16_t CalcCrc(uint8_t* pucData, uint16_t ucLength);
uint8_t IsCrcOk(uint8_t* pucData, uint16_t ucLength, uint8_t ucCrcHigh, uint8_t ucCrcLow);
void DataCpy(uint8_t* pucDst, uint8_t* pucSrc, uint16_t iLength);
uint8_t StringEquals(uint8_t* pucOne, uint8_t* pucTwo, uint16_t ucLength);
uint32_t ScanInt(uint8_t * pcStr, uint8_t ucLen);
uint32_t PacketsCnt(uint32_t ulSize);




#endif /* APPLICATION_BOOT_COMMON_H_ */
