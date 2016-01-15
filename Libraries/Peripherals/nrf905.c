/**
  ******************************************************************************
  * File Name          : nrf905.c
  * Author
  * Description        : This file handles nrf905 data flow
  *
  * How to use this library?
  *
  ******************************************************************************/

#include "stm32xxxx_hal.h"
#include "nrf905.h"
//#include "kit_general.h"
#include "msg.h"

#include <stdio.h>
#include <inttypes.h>
#include <stdlib.h>
#include <string.h>

// todo: toto patří do hlavičkového souboru
// todo: navíc by bylo fajn to definovat jako ifndef, aby se to dalo "přebít" v main.h
#define NRF905_BUFFER_SIZE	 128

SPI_HandleTypeDef 			SpiHandle;
NRF905_StatusTypeDef 		NRF905_status;

// dvojitý buffer - použit proto, že pokud se asynchronně přijmou data a v programu s nimi zároveň pracuju, přepisoval bych si je "pod prdelí"
// TODO: implementovat to :)
uint8_t						bufferSelector;
char 						receiveBuffer[2][NRF905_BUFFER_SIZE];

uint8_t NRF905_config[10] = {
	0x6C,
	0x0C,
	0x44,
	0x20, 0x20,
	0xCC, 0xCC, 0xCC, 0xCC,
	0x58
};

// todo: to tu nemá co dělat a když to někdo používá, měl by na to být zvlášť soubor s interface
extern list_t *wirelessIncommingList;
extern list_t *wirelessOutcommingList;

void NRF905_Init() {

	GPIO_InitTypeDef GPIO_InitStruct;

	__HAL_RCC_SPI1_CLK_ENABLE();

	__HAL_RCC_GPIOA_CLK_ENABLE();
	__HAL_RCC_GPIOB_CLK_ENABLE();
	__HAL_RCC_GPIOC_CLK_ENABLE();

	// CLOCK
	GPIO_InitStruct.Pin       = GPIO_PIN_5;
	GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
	GPIO_InitStruct.Pull      = GPIO_NOPULL;
	GPIO_InitStruct.Speed     = GPIO_SPEED_HIGH;
	GPIO_InitStruct.Alternate = GPIO_AF5_SPI1;
	HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

	// MISO
	GPIO_InitStruct.Pin = GPIO_PIN_6;
	GPIO_InitStruct.Alternate = GPIO_AF5_SPI1;
	HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

	// MOSI
	GPIO_InitStruct.Pin = GPIO_PIN_7;
	GPIO_InitStruct.Alternate = GPIO_AF5_SPI1;
	HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

	// SS as output
	GPIO_InitStruct.Pin = GPIO_PIN_4;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	GPIO_InitStruct.Speed = GPIO_SPEED_HIGH;
	HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);

	// DR jako input - normální režim
	/*
	GPIO_InitStruct.Pin = GPIO_PIN_4;
	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_HIGH;
	HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
	*/

	// DR jako interrupt
	GPIO_InitStruct.Pin = GPIO_PIN_4;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_HIGH;
	GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
	HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

	// Enable and set Button EXTI Interrupt to the lowest priority
	HAL_NVIC_SetPriority(EXTI4_IRQn, 0x0F, 0x00);
	HAL_NVIC_EnableIRQ(EXTI4_IRQn);

	// TODO: dodělat #define NRF905_USE_AM atd. pro nepotřebné piny
	// AM as input
	GPIO_InitStruct.Pin = GPIO_PIN_15;
	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_HIGH;
	HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

	// CD as input
	GPIO_InitStruct.Pin = GPIO_PIN_5;
	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
	GPIO_InitStruct.Pull = GPIO_NOPULL; // default NOPULL
	//GPIO_InitStruct.Pull = GPIO_PULLUP; // default NOPULL
	GPIO_InitStruct.Speed = GPIO_SPEED_HIGH;
	HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

	// PWR as output
	GPIO_InitStruct.Pin = GPIO_PIN_6;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	GPIO_InitStruct.Speed = GPIO_SPEED_HIGH;
	HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
	// Enable PWR
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_SET); // default HIGH

	// TRX_CE as output
	GPIO_InitStruct.Pin = GPIO_PIN_14;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	GPIO_InitStruct.Speed = GPIO_SPEED_HIGH;
	HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
	// TRX_CE in standby
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, GPIO_PIN_RESET); // default HIGH, tento jsem měnil

	// TX_EN as output
	GPIO_InitStruct.Pin = GPIO_PIN_7;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	GPIO_InitStruct.Speed = GPIO_SPEED_HIGH;
	HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
	// set radio in Rx mode
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, GPIO_PIN_RESET); // default low

	SpiHandle.Instance               	= SPI1;
	SpiHandle.Init.BaudRatePrescaler 	= SPI_BAUDRATEPRESCALER_32;
	SpiHandle.Init.Direction         	= SPI_DIRECTION_2LINES;
	SpiHandle.Init.CLKPhase          	= SPI_PHASE_1EDGE;
	SpiHandle.Init.CLKPolarity       	= SPI_POLARITY_LOW;  // default low
	SpiHandle.Init.CRCCalculation    	= SPI_CRCCALCULATION_DISABLE;
	SpiHandle.Init.CRCPolynomial     	= 7;
	SpiHandle.Init.DataSize          	= SPI_DATASIZE_8BIT;
	SpiHandle.Init.FirstBit          	= SPI_FIRSTBIT_MSB;
	SpiHandle.Init.NSS               	= SPI_NSS_SOFT; // default SPI_NSS_SOFT
	SpiHandle.Init.TIMode            	= SPI_TIMODE_DISABLE;
	SpiHandle.Init.Mode					= SPI_MODE_MASTER;

	// zabije se, pokud se neinicializuje SPI
	if(HAL_SPI_Init(&SpiHandle) != HAL_OK) {

		NRF905_Error_Handler();
	}

	NRF905_WriteConfiguration(NRF905_config);

	HAL_Delay(10); // TODO: asi by to měly být 3ms

}

void NRF905_WriteConfiguration(uint8_t *NRF905_config){
	uint8_t zeroBuffer[100];
	NRF905_Cmd_TypeDef cmd 	= 	NRF905_WC;

	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET); // SS low
	HAL_SPI_TransmitReceive(&SpiHandle, &cmd, (uint8_t *)zeroBuffer, 1, 50);
	HAL_SPI_TransmitReceive(&SpiHandle, (uint8_t *)NRF905_config, (uint8_t *)zeroBuffer, 10, 1000);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);	// SS high
}

void NRF905_ReadConfiguration(uint8_t *NRF905_config){
	uint8_t zeroBuffer[100];
	NRF905_Cmd_TypeDef cmd	=	NRF905_RC;

	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET); // SS low
	HAL_SPI_TransmitReceive(&SpiHandle, &cmd, (uint8_t *)zeroBuffer, 1, 50);
	HAL_SPI_TransmitReceive(&SpiHandle, (uint8_t *)zeroBuffer, (uint8_t *)NRF905_config, 10, 1000);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET); // SS high
}

void NRF905_SetTx(void){

	if(NRF905_status!=NRF905_TX){

		NRF905_status = NRF905_TX;

		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, GPIO_PIN_SET);		// TXEN high
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, GPIO_PIN_RESET);	// TRX_CE low

		// delay for mode change(>=650us)
		HAL_Delay(1);
	}
}

void NRF905_SetRx(void)
{
	if(NRF905_status!=NRF905_RX){

		NRF905_status = NRF905_RX;

		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, GPIO_PIN_SET);	// TRX_CE high
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, GPIO_PIN_RESET);	// TXEN low

		// delay for mode change(>=650us)
		HAL_Delay(1);
	}
}

void NRF905_TxPacket(uint8_t *TxBuffer){
	uint8_t txAddress[4];
	uint8_t zeroBuffer[100];
	uint8_t cmd;

    txAddress[0] = NRF905_config[8];
    txAddress[1] = NRF905_config[7];
    txAddress[2] = NRF905_config[6];
    txAddress[3] = NRF905_config[5];

	// Write payload command and data
	cmd=NRF905_WTP;
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET); // SS low
	HAL_SPI_TransmitReceive(&SpiHandle, &cmd, (uint8_t*)zeroBuffer, 1, 50); // pošle příkaz
	HAL_SPI_TransmitReceive(&SpiHandle, (uint8_t*)TxBuffer, (uint8_t*)zeroBuffer, 32, 1000); // pošle data
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET); // SS high
	HAL_Delay(1); // TODO: asi to tu nemusí být, ale přijímač to bez toho asi nestihne přijmout

	// Write address command
	cmd=NRF905_WTA;
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET); // SS low
	HAL_SPI_TransmitReceive(&SpiHandle, &cmd, (uint8_t*)zeroBuffer, 1, 50);
	HAL_SPI_TransmitReceive(&SpiHandle, (uint8_t*)txAddress, (uint8_t*)zeroBuffer, 4, 1000);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET); // SS high

	// Set TRX_CE high, start Tx data transmission, CE pulse
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, GPIO_PIN_SET);	// TXEN high, přidáno
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, GPIO_PIN_SET);	// TRX_CE
	HAL_Delay(1); // TODO: stačí 10 mikrosekund puls (pg. 17, flowchart ShockBurst transmit of nRF905)
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, GPIO_PIN_RESET);	// TRX_CE
}

void NRF905_RxPacket(uint8_t *RxBuffer){

	uint8_t zeroBuffer[100];
	uint8_t cmd;

	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, GPIO_PIN_SET);	// TRX_CE low
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET); // SS low

    cmd=NRF905_RRP;
    HAL_SPI_TransmitReceive(&SpiHandle, &cmd, (uint8_t *)zeroBuffer, 1, 50);
    HAL_SPI_TransmitReceive(&SpiHandle, (uint8_t *)zeroBuffer, (uint8_t *)RxBuffer, 32, 1000);

	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);		// SS high
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, GPIO_PIN_SET);	// TRX_CE high
}

void NRF905_GetChno(uint32_t *chno){
	uint32_t tmp = 0;

    tmp = NRF905_config[1]&0x01;
    tmp <<= 8 ;
    tmp |= NRF905_config[0];

    *chno = tmp;
}

void NRF905_GetAutoRetran(uint8_t *autoRetran){
	uint32_t tmp = 0;

	tmp = NRF905_config[1]&0x20;
    tmp >>= 5;
    *autoRetran = tmp;
}

void NRF905_GetRxRedPwr(uint8_t *rxRedPwr){
	uint32_t tmp = 0;

    tmp = NRF905_config[1]&0x10;
    tmp >>= 4;

	*rxRedPwr = tmp;
}

void NRF905_GetPaPwr(uint8_t *paPwr){
	uint32_t tmp = 0;

    tmp = NRF905_config[1]&0x0C;
    tmp >>= 2;

    *paPwr = tmp;
}

void NRF905_GetHfreqPll(uint8_t *hfreqPll){
	uint32_t tmp = 0;

    tmp = NRF905_config[1]&0x02;
    tmp >>= 1;

	*hfreqPll = tmp;
}

void NRF905_GetTxAfw(uint8_t *txAfw){
	uint32_t tmp = 0;

    tmp = (NRF905_config[2]&0x70);
    tmp >>= 4;

    *txAfw = tmp;
}

void NRF905_GetRxAfw(uint8_t *rxAfw){
	uint32_t tmp = 0;

    tmp = (NRF905_config[2]&0x07);

    *rxAfw = tmp;
}

void NRF905_GetRxPw(uint8_t *rxPw){
	uint32_t tmp = 0;

    tmp = (NRF905_config[3]&0x3F);

	*rxPw = tmp;
}

void NRF905_GetTxPw(uint8_t *txPw){
	uint32_t tmp = 0;

    tmp = (NRF905_config[4]&0x3F);

    *txPw = tmp;
}

void NRF905_GetRxAddress(uint32_t *rxAddress){
	uint32_t tmp = 0;

    tmp = NRF905_config[8];
    tmp <<= 8 ;
    tmp |= NRF905_config[7];
    tmp <<= 8 ;
    tmp |= NRF905_config[6];
    tmp <<= 8 ;
    tmp |= NRF905_config[5];

    *rxAddress = tmp;
}

void NRF905_GetCrcMode(uint8_t *crcMode){
	uint32_t tmp = 0;

    tmp = NRF905_config[9]&0x80;
    tmp >>= 7;

    *crcMode = tmp;
}

void NRF905_GetCrcEn(uint8_t *crcEn){
	uint32_t tmp = 0;

    tmp = NRF905_config[9]&0x40;
    tmp >>= 6;

    *crcEn = tmp;
}

void NRF905_GetXof(uint8_t *xof){
	uint32_t tmp = 0;

    tmp = NRF905_config[9]&0x38;
    tmp >>= 3;

    *xof = tmp;
}

void NRF905_GetUpClkEn(uint8_t *upClkEn){
	uint32_t tmp = 0;

    tmp = NRF905_config[9]&0x04;
    tmp >>= 2;

    *upClkEn = tmp;
}

void NRF905_GetUpClkFreq(uint8_t *upClkFreq){
	uint32_t tmp = 0;

    tmp = NRF905_config[9]&0x03;

    *upClkFreq = tmp;
}

/**
  * @brief This function is called in EXTI line interrupt to handle Data Ready pin
  * @param GPIO_Pin: Specifies the pins connected EXTI line
  * @retval None
  */
void NRF905_DRCallback(){

	char data[100]; // TODO: dodat define velikosti a zkontrolovat, aby to sedělo i s msglistem

	if(__HAL_GPIO_EXTI_GET_IT(GPIO_PIN_4) != RESET)	{
		__HAL_GPIO_EXTI_CLEAR_IT(GPIO_PIN_4);

		if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_4) ==  GPIO_PIN_SET){

			// DR callback vyskočí na high jednak při příjmu nového validního packetu, ale taky při odeslání packetu asi na 530 mikrosekund
			if(NRF905_status==NRF905_RX){

				NRF905_RxPacket((uint8_t*)data);

				// TODO: dodělat ověření validity packetu
				// TODO: možná by tu mohl být dvojitý buffer

				msgListAdd(wirelessIncommingList, 0, (char*)data, strlen(data), PRIORITY_NORMAL);
			}
		}
	}
}

void TM_DelayMicros(uint32_t micros) {
	/* Multiply micros with multipler */
	/* Substract 10 */
	micros = (micros * 6) - 10;
	/* 4 cycles for one loop */
	while (micros--);
}

/**
  * @brief  This function is executed in case of error occurrence on NRF905 module.
  * @param  None
  * @retval None
  */
__weak void NRF905_Error_Handler(void){

}
