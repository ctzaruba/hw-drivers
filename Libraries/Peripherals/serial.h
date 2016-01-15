/**
  ******************************************************************************
  * File Name          : serial.h
  * Description        : This file handles USART
  ******************************************************************************/

#ifndef __SERIAL_H
#define __SERIAL_H

#include "stm32xxxx_hal.h"
#include "stm32xxxx_clock.h"
#include <stdio.h>
#include <string.h>

/*
 * Tady si uživatel specifikuje nastavení jednotlivých U(S)ARTů, velikost bufferů etc.
 */
#include "config_serial.h"

/*
 * kontrola, jestli si uživatel skutečně specifikoval nejdůležitější věci viz výš
 */
#ifdef __cplusplus
 extern "C" {
#endif

#ifndef 	SERIALNUM
#warning	"Define SERIALNUM in serialconf.h, assuming to 1"
#define		SERIALNUM 	1
#endif

#ifndef 	SERIALRXBUFFERSIZE
#warning	"Define SERIALRXBUFFERSIZE in serialconf.h, assuming to 64"
#define		SERIALRXBUFFERSIZE 	64
#endif

#ifndef 	SERIALTXBUFFERSIZE
#warning	"Define SERIALTXBUFFERSIZE in serialconf.h, assuming to 64"
#define		SERIALTXBUFFERSIZE 	64
#endif

typedef enum
{
	SERIAL_OK		= 0x00,
 	SERIAL_BUSY		= 0x01,
	SERIAL_ERROR	= 0x02
} Serial_StatusTypeDef;

// inicializace sériovky
void Serial_Pins_Init(GPIO_TypeDef* GPIO_PortRx, GPIO_TypeDef* GPIO_PortTx, uint16_t GPIO_PinRx, uint16_t GPIO_PinTx, uint8_t AfRx, uint8_t AfTx);
Serial_StatusTypeDef Serial_Port_Init(UART_HandleTypeDef *huart, USART_TypeDef *instance, uint32_t baudrate);
void Serial_SetInterrupt(IRQn_Type IRQn, uint32_t PreemptPriority, uint32_t SubPriority);

// nastavím každému handleru zástupné číslo 0 až (počet handlerů-1)
// - abych handlery nemusel všude v kódu tahat
// - aby se mi lépe zapisovalo na nejaký index určitého pole
Serial_StatusTypeDef Serial_SetPortNumber(UART_HandleTypeDef *huart, uint8_t number);
Serial_StatusTypeDef Serial_GetPortNumber(UART_HandleTypeDef *huart, uint8_t *number);

// tyhle funkce jsou volány v interruptech při Rx, Tx, Error
void Serial_HandleIncommingCharacter(UART_HandleTypeDef *huart);
void Serial_HandleOutcommingMessage(UART_HandleTypeDef *huart);
void Serial_HandleMessageError(UART_HandleTypeDef *huart);

// těmahle funkcema:
// - odešlu zprávu (po odeslání se zavolá Serial_MessageSent)
// - přečtu příchozí (příchozí zprávu mi signalizuje Serial_MessageReceived)
Serial_StatusTypeDef Serial_SendMessage(UART_HandleTypeDef *huart, char *msg, uint8_t len);
Serial_StatusTypeDef Serial_GetMessage(UART_HandleTypeDef *huart, char** msg, uint8_t *len);

// zapnu/vypnu bufferování znaků sériovky (USARTy ale furt běží a vyvolávají interrupty)
void Serial_Start(UART_HandleTypeDef *huart);
void Serial_Stop(UART_HandleTypeDef *huart);

// zjistím, jestli se sériovka používá
Serial_StatusTypeDef Serial_State(UART_HandleTypeDef *huart);

// pokud se na konkrétní sériovce vyskytne chyba, můžu zjistit kolik jich tam bylo, popř. je např. vyresetovat
// že vůbec nějaká chyba vznikla zjistím v Serial_MessageError, kde se vnitřní counter automaticky inkrementuje
void Serial_GetErrorCounter(UART_HandleTypeDef *huart, uint32_t *cnt);
void Serial_SetErrorCounter(UART_HandleTypeDef *huart, uint32_t cnt);

// volají se v interruptech viz výše
// uživatel si je může "přebít" ve svém kódu
void Serial_MessageReceived(UART_HandleTypeDef *huart, char *msg, uint8_t len);
void Serial_MessageSent(UART_HandleTypeDef *huart);
void Serial_MessageError(UART_HandleTypeDef *huart);

// sem to skočí při všeobecné chybě, kterou nemám nijak ošetřenou
void Serial_GeneralError(UART_HandleTypeDef *huart, uint8_t code);

#ifdef __cplusplus
}
#endif

#endif /* __SERIAL */
