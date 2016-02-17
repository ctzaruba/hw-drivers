/**
  ******************************************************************************
  * File Name          : nrf905.h
  * Description        : This file handles RS485
  ******************************************************************************/

#ifndef __NRF905_H
#define __NRF905_H

#ifdef __cplusplus
 extern "C" {
#endif

typedef struct
{

}NRF905_HandleTypeDef;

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

void NRF905_HandlerDefaults(NRF905_HandleTypeDef *wirelessHandler);

void NRF905_Init(void);

void NRF905_WriteConfiguration(uint8_t *configuration);
void NRF905_ReadConfiguration(uint8_t *configuration);

/*
void NRF905_GetDefaultConfiguration(uint8_t *configuration);
void NRF905_SetDefaultConfiguration(uint8_t *configuration);
*/

void NRF905_GetChno(uint32_t *chno);
void NRF905_GetAutoRetran(uint8_t *autoRetran);
void NRF905_GetRxRedPwr(uint8_t *rxRedPwr);
void NRF905_GetPaPwr(uint8_t *paPwr);
void NRF905_GetHfreqPll(uint8_t *hfreqPll);
void NRF905_GetTxAfw(uint8_t *txAfw);
void NRF905_GetRxAfw(uint8_t *rxAfw);
void NRF905_GetRxPw(uint8_t *rxPw);
void NRF905_GetTxPw(uint8_t *txPw);
void NRF905_GetRxAddress(uint32_t *rxAddress);
void NRF905_GetCrcMode(uint8_t *crcMode);
void NRF905_GetCrcEn(uint8_t *crcEn);
void NRF905_GetXof(uint8_t *xof);
void NRF905_GetUpClkEn(uint8_t *upClkEn);
void NRF905_GetUpClkFreq(uint8_t *upClkFreq);

void NRF905_SetTx(void);
void NRF905_SetRx(void);

void NRF905_TxPacket(uint8_t *TxBuffer);
void NRF905_RxPacket(uint8_t *RxBuffer);

// zapne nebo vypne poslouchání bezdrátu
void NRF905_Start();
void NRF905_Stop();

void NRF905_DRCallback();
void NRF905_MessageReceived(char *msg, uint32_t len);

void NRF905_Error_Handler(void);

#ifdef __cplusplus
}
#endif

#endif /* __RS485 */
