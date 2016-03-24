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

#include "stm32xxxx_hal.h"
#include "stm32xxxx_clock.h"
#include "string.h"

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

// inicializace pinů připojených k SPI, provést jako první
void SPI_Pin_InitMOSI(GPIO_TypeDef* GPIO_PortMOSI, uint16_t GPIO_PinMOSI, uint8_t AfMOSI);
void SPI_Pin_InitMISO(GPIO_TypeDef* GPIO_PortMISO, uint16_t GPIO_PinMISO, uint8_t AfMISO);
void SPI_Pin_InitSCK(GPIO_TypeDef* GPIO_PortSCK, uint16_t GPIO_PinSCK, uint8_t AfSCK);
void SPI_Pin_InitSS(GPIO_TypeDef* GPIO_PortSS, uint16_t GPIO_PinSS);

// inicializace samotného SPI, provést jako druhé
void SPI_Port_Init(SPI_HandleTypeDef *hspi);

// inicializace jednotlivých pinů NRF905, provést jako třetí
void NRF905_Pin_InitDR(GPIO_TypeDef* GPIO_PortDR, uint16_t GPIO_PinDR);
void NRF905_Pin_InitAM(GPIO_TypeDef* GPIO_PortAM, uint16_t GPIO_PinAM);
void NRF905_Pin_InitCD(GPIO_TypeDef* GPIO_PortCD, uint16_t GPIO_PinCD);
void NRF905_Pin_InitPWR(GPIO_TypeDef* GPIO_PortPWR, uint16_t GPIO_PinPWR);
void NRF905_Pin_InitTRXCE(GPIO_TypeDef* GPIO_PortTRXCE, uint16_t GPIO_PinTRXCE);
void NRF905_Pin_InitTXEN(GPIO_TypeDef* GPIO_PortTXEN, uint16_t GPIO_PinTXEN);

// inicializace samotného NRF905, provést jako poslední,
// v této chvíli už musí být nastavené a inicializované všechny piny a SPI
void NRF905_Init(SPI_HandleTypeDef *hspi);

// konfigurace NRF905
void NRF905_WriteConfiguration(SPI_HandleTypeDef *hspi, uint8_t *configuration);
void NRF905_ReadConfiguration(SPI_HandleTypeDef *hspi, uint8_t *configuration);
void NRF905_WriteDefaultConfiguration(SPI_HandleTypeDef *hspi);

// vytažení některých parametrů
void NRF905_Config_GetChNo(SPI_HandleTypeDef *hspi, uint8_t *chno);
void NRF905_Config_SetChNo(SPI_HandleTypeDef *hspi, uint8_t chno);

void NRF905_Config_GetFreqBand(SPI_HandleTypeDef *hspi, uint8_t *band);
void NRF905_Config_SetFreqBand(SPI_HandleTypeDef *hspi, uint8_t band);

void NRF905_Config_GetAutoRetran(SPI_HandleTypeDef *hspi, uint8_t *autoRetran);
void NRF905_Config_SetAutoRetran(SPI_HandleTypeDef *hspi, uint8_t autoRetran);

void NRF905_Config_GetRxRedPwr(SPI_HandleTypeDef *hspi, uint8_t *rxRedPwr);
void NRF905_Config_SetRxRedPwr(SPI_HandleTypeDef *hspi, uint8_t rxRedPwr);

void NRF905_Config_GetPaPwr(SPI_HandleTypeDef *hspi, uint8_t *paPwr);
void NRF905_Config_SetPaPwr(SPI_HandleTypeDef *hspi, uint8_t paPwr);

void NRF905_Config_GetHfreqPll(SPI_HandleTypeDef *hspi, uint8_t *hfreqPll);
void NRF905_Config_SetHfreqPll(SPI_HandleTypeDef *hspi, uint8_t hfreqPll);

void NRF905_Config_GetTxAfw(SPI_HandleTypeDef *hspi, uint8_t *txAfw);
void NRF905_Config_SetTxAfw(SPI_HandleTypeDef *hspi, uint8_t txAfw);

void NRF905_Config_GetRxAfw(SPI_HandleTypeDef *hspi, uint8_t *rxAfw);
void NRF905_Config_SetRxAfw(SPI_HandleTypeDef *hspi, uint8_t rxAfw);

void NRF905_Config_GetRxPw(SPI_HandleTypeDef *hspi, uint8_t *rxPw);
void NRF905_Config_SetRxPw(SPI_HandleTypeDef *hspi, uint8_t rxPw);

void NRF905_Config_GetTxPw(SPI_HandleTypeDef *hspi, uint8_t *txPw);
void NRF905_Config_SetTxPw(SPI_HandleTypeDef *hspi, uint8_t txPw);

void NRF905_Config_GetRxAddress(SPI_HandleTypeDef *hspi, uint32_t *rxAddress);
void NRF905_Config_SetRxAddress(SPI_HandleTypeDef *hspi, uint32_t rxAddress);

void NRF905_Config_GetCrcMode(SPI_HandleTypeDef *hspi, uint8_t *crcMode);
void NRF905_Config_SetCrcMode(SPI_HandleTypeDef *hspi, uint8_t crcMode);

void NRF905_Config_GetCrcEn(SPI_HandleTypeDef *hspi, uint8_t *crcEn);
void NRF905_Config_SetCrcEn(SPI_HandleTypeDef *hspi, uint8_t crcEn);

void NRF905_Config_GetXof(SPI_HandleTypeDef *hspi, uint8_t *xof);
void NRF905_Config_SetXof(SPI_HandleTypeDef *hspi, uint8_t xof);

void NRF905_Config_GetUpClkEn(SPI_HandleTypeDef *hspi, uint8_t *upClkEn);
void NRF905_Config_SetUpClkEn(SPI_HandleTypeDef *hspi, uint8_t upClkEn);

void NRF905_Config_GetUpClkFreq(SPI_HandleTypeDef *hspi, uint8_t *upClkFreq);
void NRF905_Config_SetUpClkFreq(SPI_HandleTypeDef *hspi, uint8_t upClkFreq);

// přepnutí do režimu TX nebo RX
void NRF905_SetTx(SPI_HandleTypeDef *hspi);
void NRF905_SetRx(SPI_HandleTypeDef *hspi);

// odeslání/přečtení packetu
void NRF905_TxPacket(SPI_HandleTypeDef *hspi, uint8_t *TxBuffer, uint32_t len);
void NRF905_RxPacket(SPI_HandleTypeDef *hspi, uint8_t *RxBuffer, uint32_t *len);

// zapne nebo vypne poslouchání bezdrátu (zahazuje nebo nezahazuje přijatá data, vysílač (zatím) pořád běží)
void NRF905_Start();
void NRF905_Stop();

void NRF905_SetDRInterrupt(IRQn_Type IRQn, uint32_t PreemptPriority, uint32_t SubPriority);

void NRF905_DRCallback();
void NRF905_MessageReceived(SPI_HandleTypeDef *hspi, char *msg, uint32_t len);

void NRF905_Error_Handler(void);

#ifdef __cplusplus
}
#endif

#endif /* __RS485 */
