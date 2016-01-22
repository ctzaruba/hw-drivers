/**
  ******************************************************************************
  * File Name          : rs485.h
  * Description        : This file handles RS485
  ******************************************************************************/

#ifndef __RS485_H
#define __RS485_H

#include "stm32xxxx_hal.h"
#include "stm32xxxx_clock.h"
#include "config_rs485.h"
#include "serial.h"

#include <stdio.h>
#include <inttypes.h>
#include <stdlib.h>
#include <string.h>

#ifdef __cplusplus
 extern "C" {
#endif

#ifndef		BUSNUM
#warning	"Define BUSNUM in config_rs485.h, assuming to 1"
#define		BUSNUM			1
#endif

typedef enum
{
	RS485_OK		= 0x00,
	RS485_BUSY		= 0x01,
	RS485_ERROR		= 0x02
} RS485_StatusTypeDef;

void RS485_Pins_Init(UART_HandleTypeDef *huart, GPIO_TypeDef* GPIO_PortDir, uint16_t GPIO_PinDir);

// tyhle funkce jsou volány v interruptech při Rx, Tx, Error
void RS485_HandleIncommingMessage(UART_HandleTypeDef *huart);
void RS485_HandleOutcommingMessage(UART_HandleTypeDef *huart);
void RS485_HandleMessageError(UART_HandleTypeDef *huart);

// těmahle funkcema:
// - odešlu zprávu (po odeslání se zavolá Serial_MessageSent)
// - přečtu příchozí (příchozí zprávu mi signalizuje Serial_MessageReceived)
RS485_StatusTypeDef RS485_SendMessage(UART_HandleTypeDef *huart, char *msg, uint32_t len);
RS485_StatusTypeDef RS485_GetMessage(UART_HandleTypeDef *huart, char* msg, uint32_t len);

// zapnu/vypnu bufferování znaků sériovky (USARTy ale furt běží a vyvolávají interrupty)
void RS485_Start(UART_HandleTypeDef *huart);
void RS485_Stop(UART_HandleTypeDef *huart);

// zjistím, jestli se sériovka používá
RS485_StatusTypeDef RS485_State(UART_HandleTypeDef *huart);

// pokud se na konkrétní sériovce vyskytne chyba, můžu zjistit kolik jich tam bylo, popř. je např. vyresetovat
// že vůbec nějaká chyba vznikla zjistím v Serial_MessageError, kde se vnitřní counter automaticky inkrementuje
void RS485_GetErrorCounter(UART_HandleTypeDef *huart, uint32_t *cnt);
void RS485_SetErrorCounter(UART_HandleTypeDef *huart, uint32_t cnt);

// volají se v interruptech viz výše
// uživatel si je může "přebít" ve svém kódu
void RS485_MessageReceived(UART_HandleTypeDef *huart, char *msg, uint32_t len);
void RS485_MessageSent(UART_HandleTypeDef *huart);
void RS485_MessageError(UART_HandleTypeDef *huart);

// sem to skočí při všeobecné chybě, kterou nemám nijak ošetřenou
void RS485_GeneralError(UART_HandleTypeDef *huart, uint8_t code);

#ifdef __cplusplus
}
#endif

#endif /* __RS485 */
