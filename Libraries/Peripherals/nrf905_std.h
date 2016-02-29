/**
  ******************************************************************************
  * File Name          : nrf905_std.h
  * Description        : This file handles NRF905 with STDPERIPH libraries
  ******************************************************************************/

#ifndef __NRF905_STD_H
#define __NRF905_STD_H

#ifdef __cplusplus
 extern "C" {
#endif

#include "stm32f0xx.h"

typedef enum
{
	NRF905_SLEEP	= 0x00,
	NRF905_TX		= 0x01,
	NRF905_RX		= 0x02
} NRF905_StatusTypeDef;

typedef enum
{
	NRF905_WC		= 0x00,
	NRF905_RC		= 0x10,
	NRF905_WTP		= 0x20,
	NRF905_RTP		= 0x21,
	NRF905_WTA		= 0x22,
	NRF905_RTA		= 0x23,
	NRF905_RRP		= 0x24
}NRF905_Cmd_TypeDef;

// struktura pro uchování pinů v paměti
// TODO: nebude to fungovat pro více handlerů různých SPI, předělat do pole
struct NRF905_PinsStruct {
	uint16_t	pinSS;
	uint16_t	pinDR;
	uint16_t	pinAM;
	uint16_t	pinCD;
	uint16_t	pinPWR;
	uint16_t	pinTRXCE;
	uint16_t	pinTXEN;
	GPIO_TypeDef *portSS;
	GPIO_TypeDef *portDR;
	GPIO_TypeDef *portAM;
	GPIO_TypeDef *portCD;
	GPIO_TypeDef *portPWR;
	GPIO_TypeDef *portTRXCE;
	GPIO_TypeDef *portTXEN;
};

void NRF905_SPI_Init(void);
void NRF905_Pins_Init();
void NRF905_Init(SPI_TypeDef* SPIx);

void NRF905_WriteConfiguration(SPI_TypeDef* SPIx, uint8_t *NRF905_config);
void NRF905_ReadConfiguration(SPI_TypeDef* SPIx, uint8_t *NRF905_config);

void NRF905_SetTx(SPI_TypeDef* SPIx);
void NRF905_SetRx(SPI_TypeDef* SPIx);

void NRF905_TxPacket(SPI_TypeDef* SPIx, uint8_t *TxBuffer, uint32_t len);
void NRF905_RxPacket(SPI_TypeDef* SPIx, uint8_t *RxBuffer, uint32_t *len);

void NRF905_Config_GetChno(SPI_TypeDef* SPIx, uint32_t *chno);
void NRF905_Config_GetAutoRetran(SPI_TypeDef* SPIx, uint8_t *autoRetran);
void NRF905_Config_GetRxRedPwr(SPI_TypeDef* SPIx, uint8_t *rxRedPwr);
void NRF905_Config_GetPaPwr(SPI_TypeDef* SPIx, uint8_t *paPwr);
void NRF905_Config_GetHfreqPll(SPI_TypeDef* SPIx, uint8_t *hfreqPll);
void NRF905_Config_GetTxAfw(SPI_TypeDef* SPIx, uint8_t *txAfw);
void NRF905_Config_GetRxAfw(SPI_TypeDef* SPIx, uint8_t *rxAfw);
void NRF905_Config_GetRxPw(SPI_TypeDef* SPIx, uint8_t *rxPw);
void NRF905_Config_GetTxPw(SPI_TypeDef* SPIx, uint8_t *txPw);
void NRF905_Config_GetRxAddress(SPI_TypeDef* SPIx, uint32_t *rxAddress);
void NRF905_Config_GetCrcMode(SPI_TypeDef* SPIx, uint8_t *crcMode);
void NRF905_Config_GetCrcEn(SPI_TypeDef* SPIx, uint8_t *crcEn);
void NRF905_Config_GetXof(SPI_TypeDef* SPIx, uint8_t *xof);
void NRF905_Config_GetUpClkEn(SPI_TypeDef* SPIx, uint8_t *upClkEn);

void NRF905_Config_GetUpClkFreq(SPI_TypeDef* SPIx, uint8_t *upClkFreq);
void NRF905_Start();
void NRF905_Stop();
uint8_t SPI1_Send(uint8_t data);
void NRF905_DRCallback(SPI_TypeDef* SPIx);
void NRF905_MessageReceived(SPI_TypeDef* SPIx, char *msg, uint32_t len);
void NRF905_Error_Handler(void);

#ifdef __cplusplus
}
#endif

#endif /* __NRF905_STD_H */
