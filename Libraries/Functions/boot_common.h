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

#define BOOT_DEBUG

#define BOOT_PCKT_SIZE_DATA 		(28)
#define BOOT_PCKT_SIZE_ALL			(32)

#define BOOT_UART_TIME_OUT			(5000)	// Timeout v ms


#define BOOT_MSG_FLASH_ME			((uint8_t *)"FlashMe\n\r")
#define BOOT_MSG_ACK				((uint8_t *)"ACK\n\r")
#define BOOT_MSG_BAD_CRC			((uint8_t *)"NAK:CRC\n\r")
#define BOOT_MSG_UNKNOWN_PCKT		((uint8_t *)"NAK:UNKNOWN PACKET\n\r")
#define BOOT_MSG_PCKT_NUM_ERR		((uint8_t *)"NAK:INVALID PACKET NUMBER\n\r")
#define BOOT_MSG_TIMEOUT_LENGTH		((uint8_t *)"NAK:TIMEOUT:BINARY LENGTH NOT SEND\n\r")
#define BOOT_MSG_TIMEOUT_DATA		((uint8_t *)"NAK:TIMEOUT:BINARY DATA NOT SEND\n\r")
#define BOOT_MSG_FLASH_WRITE_FAIL	((uint8_t *)"NAK:FLASH WRITE\n\r")
#define BOOT_MSG_FLASH_ERASE_FAIL	((uint8_t *)"NAK:FLASH ERASE\n\r")
#define BOOT_MSG_BUFF_OVERRUN		((uint8_t *)"NAK:BUFFER OVERRUN\n\r")
#define BOOT_MSG_BIN_TOO_LARGE		((uint8_t *)"NAK:BIN TOO LARGE\n\r")


#define BOOT_PCK_ID_INFO			('i')
#define BOOT_PCK_ID_DATA			('d')


uint16_t CalcCrc(uint8_t* pucData, uint8_t ucLength);
uint8_t IsCrcOk(uint8_t* pucData, uint8_t ucLength, uint8_t ucCrcHigh, uint8_t ucCrcLow);
void DataCpy(uint8_t* pucDst, uint8_t* pucSrc, uint16_t iLength);
uint8_t StringEquals(uint8_t* pucOne, uint8_t* pucTwo, uint16_t ucLength);
uint32_t ScanInt(uint8_t * pcStr, uint8_t ucLen);




#endif /* APPLICATION_BOOT_COMMON_H_ */
