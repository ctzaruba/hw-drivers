/**
  ******************************************************************************
  * File Name          : nrf905.c
  * Author             : Ing. Martin Borýsek
  * Description        : This file handles nrf905 data flow
  *
  * How to use this library?
  *
  ******************************************************************************/

#include "nrf905.h"

// todo: dodělat dvojitý příchozí buffer
// todo: zkontrolovat nastavení a přečtení všech položek konfigurace
// todo: zprávně rozchodit 1/4 bytovou adresu a délku dat, aby si driver poradil s jinýma položkama než 4 a 32

NRF905_StatusTypeDef 		NRF905_status;

// struktura všech pinů nrf905, které si driver drží v paměti
struct NRF905_PinsStruct pinstruct;

// driver reportuje/nereportuje příchozí packety
// TODO: nějak zlepšit a zahrnout sem i odchozí packety
__IO uint8_t wirelessRunning = 0;

// adresa čipu pro příjem
// todo: správně implementovat
uint32_t address = 0x00000000;

/*********************************************************
 *
 *
 * INICIALIZACE PINŮ NRF905, CO JSOU PŘIPOJENÉ K SPI
 *
 *
 *********************************************************/

/**
  * @brief
  * @param
  * @param
  * @param
  * @retval None
  */
void SPI_Pin_InitMOSI(GPIO_TypeDef* GPIO_PortMOSI, uint16_t GPIO_PinMOSI, uint8_t AfMOSI){
	GPIO_InitTypeDef GPIO_InitStruct;

	Clock_EnablePort(GPIO_PortMOSI);

	GPIO_InitStruct.Pin			= GPIO_PinMOSI;
	GPIO_InitStruct.Mode      	= GPIO_MODE_AF_PP;
	GPIO_InitStruct.Pull      	= GPIO_NOPULL;
	GPIO_InitStruct.Speed     	= GPIO_SPEED_HIGH;
	GPIO_InitStruct.Alternate 	= AfMOSI;
	HAL_GPIO_Init(GPIO_PortMOSI, &GPIO_InitStruct);
}

/**
  * @brief
  * @param
  * @param
  * @param
  * @retval None
  */
void SPI_Pin_InitMISO(GPIO_TypeDef* GPIO_PortMISO, uint16_t GPIO_PinMISO, uint8_t AfMISO){
	GPIO_InitTypeDef GPIO_InitStruct;

	Clock_EnablePort(GPIO_PortMISO);

	GPIO_InitStruct.Pin			= GPIO_PinMISO;
	GPIO_InitStruct.Mode      	= GPIO_MODE_AF_PP;
	GPIO_InitStruct.Pull      	= GPIO_NOPULL;
	GPIO_InitStruct.Speed     	= GPIO_SPEED_HIGH;
	GPIO_InitStruct.Alternate 	= AfMISO;
	HAL_GPIO_Init(GPIO_PortMISO, &GPIO_InitStruct);
}

/**
  * @brief
  * @param
  * @param
  * @param
  * @retval None
  */
void SPI_Pin_InitSCK(GPIO_TypeDef* GPIO_PortSCK, uint16_t GPIO_PinSCK, uint8_t AfSCK){
	GPIO_InitTypeDef GPIO_InitStruct;

	Clock_EnablePort(GPIO_PortSCK);

	GPIO_InitStruct.Pin       = GPIO_PinSCK;
	GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
	GPIO_InitStruct.Pull      = GPIO_NOPULL;
	GPIO_InitStruct.Speed     = GPIO_SPEED_HIGH;
	GPIO_InitStruct.Alternate = AfSCK;
	HAL_GPIO_Init(GPIO_PortSCK, &GPIO_InitStruct);
}

/**
  * @brief
  * @param
  * @param
  * @retval None
  */
void SPI_Pin_InitSS(GPIO_TypeDef* GPIO_PortSS, uint16_t GPIO_PinSS){
	GPIO_InitTypeDef GPIO_InitStruct;

	Clock_EnablePort(GPIO_PortSS);

	// s pinem SS budu ještě pracovat na jiných místech knihovny
	pinstruct.portSS	= GPIO_PortSS;
	pinstruct.pinSS 	= GPIO_PinSS;

	GPIO_InitStruct.Pin = pinstruct.pinSS;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	GPIO_InitStruct.Speed = GPIO_SPEED_HIGH;
	HAL_GPIO_Init(pinstruct.portSS, &GPIO_InitStruct);

	HAL_GPIO_WritePin(pinstruct.portSS, pinstruct.pinSS, GPIO_PIN_SET);
}

/*********************************************************
 *
 *
 * INICIALIZACE SAMOTNÉHO SPI PORTU
 *
 *
 *********************************************************/

/**
  * @brief
  * @param
  * @retval None
  */
void SPI_Port_Init(SPI_HandleTypeDef *hspi){

	Clock_EnableSPI(hspi);

	if(hspi->Init.BaudRatePrescaler == 0){
		hspi->Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_2;
	}
	hspi->Init.Direction         	= SPI_DIRECTION_2LINES;
	hspi->Init.CLKPhase          	= SPI_PHASE_1EDGE;
	hspi->Init.CLKPolarity       	= SPI_POLARITY_LOW;  // default low
	hspi->Init.CRCCalculation    	= SPI_CRCCALCULATION_DISABLE;
	hspi->Init.CRCPolynomial     	= 7;
	hspi->Init.DataSize          	= SPI_DATASIZE_8BIT;
	hspi->Init.FirstBit          	= SPI_FIRSTBIT_MSB;
	hspi->Init.NSS               	= SPI_NSS_SOFT; // default SPI_NSS_SOFT
	hspi->Init.TIMode            	= SPI_TIMODE_DISABLE;
	hspi->Init.Mode					= SPI_MODE_MASTER;

	// zabije se, pokud se neinicializuje SPI
	if(HAL_SPI_Init(hspi) != HAL_OK) {

		NRF905_Error_Handler();
	}
}

/*********************************************************
 *
 *
 * INICIALIZACE PINŮ NRF905, CO NEJSOU PŘIPOJENÉ K SPI
 *
 *
 *********************************************************/

/**
  * @brief
  * @param
  * @param
  * @retval None
  */
void NRF905_Pin_InitDR(GPIO_TypeDef* GPIO_PortDR, uint16_t GPIO_PinDR){
	GPIO_InitTypeDef GPIO_InitStruct;

	// uloží si piny do vnitřní struktury, aby se s nima dalo později pracovat
	pinstruct.pinDR		= GPIO_PinDR;
	pinstruct.portDR	= GPIO_PortDR;

	// zapne clock pro port
	if(pinstruct.portDR!=0){
		Clock_EnablePort(pinstruct.portDR);
	}

	// DR jako interrupt
	GPIO_InitStruct.Pin		= pinstruct.pinDR;
	GPIO_InitStruct.Pull	= GPIO_NOPULL;
	GPIO_InitStruct.Speed	= GPIO_SPEED_HIGH;
	GPIO_InitStruct.Mode	= GPIO_MODE_IT_RISING; // TODO: s tím by se dalo pohrát
	HAL_GPIO_Init(pinstruct.portDR, &GPIO_InitStruct);

}

/**
  * @brief
  * @param
  * @param
  * @retval None
  */
void NRF905_Pin_InitAM(GPIO_TypeDef* GPIO_PortAM, uint16_t GPIO_PinAM){
	GPIO_InitTypeDef GPIO_InitStruct;

	// uloží si piny do vnitřní struktury, aby se s nima dalo později pracovat
	pinstruct.pinAM		= GPIO_PinAM;
	pinstruct.portAM	= GPIO_PortAM;

	// zapne clock pro port
	if(pinstruct.portAM!=0){
		Clock_EnablePort(pinstruct.portAM);
	}

	// AM as input
	GPIO_InitStruct.Pin = pinstruct.pinAM;
	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_HIGH;
	HAL_GPIO_Init(pinstruct.portAM, &GPIO_InitStruct);

}

/**
  * @brief
  * @param
  * @param
  * @retval None
  */
void NRF905_Pin_InitCD(GPIO_TypeDef* GPIO_PortCD, uint16_t GPIO_PinCD){
	GPIO_InitTypeDef GPIO_InitStruct;

	// uloží si piny do vnitřní struktury, aby se s nima dalo později pracovat
	pinstruct.pinCD		= GPIO_PinCD;
	pinstruct.portTXEN	= GPIO_PortCD;

	// zapne clock pro port
	if(pinstruct.portCD!=0){
		Clock_EnablePort(pinstruct.portCD);
	}

	// CD as input
	GPIO_InitStruct.Pin = pinstruct.pinCD;
	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_HIGH;
	HAL_GPIO_Init(pinstruct.portCD, &GPIO_InitStruct);

}

/**
  * @brief
  * @param
  * @param
  * @retval None
  */
void NRF905_Pin_InitPWR(GPIO_TypeDef* GPIO_PortPWR, uint16_t GPIO_PinPWR){
	GPIO_InitTypeDef GPIO_InitStruct;

	// uloží si piny do vnitřní struktury, aby se s nima dalo později pracovat
	pinstruct.pinPWR	= GPIO_PinPWR;
	pinstruct.portPWR	= GPIO_PortPWR;

	// zapne clock pro port
	if(pinstruct.portPWR!=0){
		Clock_EnablePort(pinstruct.portPWR);
	}

	// PWR as output
	GPIO_InitStruct.Pin = pinstruct.pinPWR;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_PULLDOWN;
	GPIO_InitStruct.Speed = GPIO_SPEED_HIGH;
	HAL_GPIO_Init(pinstruct.portPWR, &GPIO_InitStruct);

}

/**
  * @brief
  * @param
  * @param
  * @retval None
  */
void NRF905_Pin_InitTRXCE(GPIO_TypeDef* GPIO_PortTRXCE, uint16_t GPIO_PinTRXCE){
	GPIO_InitTypeDef GPIO_InitStruct;

	// uloží si piny do vnitřní struktury, aby se s nima dalo později pracovat
	pinstruct.pinTRXCE	= GPIO_PinTRXCE;
	pinstruct.portTRXCE	= GPIO_PortTRXCE;

	// zapne clock pro port
	if(pinstruct.portTRXCE!=0){
		Clock_EnablePort(pinstruct.portTRXCE);
	}

	// TRX_CE as output
	GPIO_InitStruct.Pin = pinstruct.pinTRXCE;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_PULLDOWN;
	GPIO_InitStruct.Speed = GPIO_SPEED_HIGH;
	HAL_GPIO_Init(pinstruct.portTRXCE, &GPIO_InitStruct);

}

/**
  * @brief
  * @param
  * @param
  * @retval None
  */
void NRF905_Pin_InitTXEN(GPIO_TypeDef* GPIO_PortTXEN, uint16_t GPIO_PinTXEN){
	GPIO_InitTypeDef GPIO_InitStruct;

	// uloží si piny do vnitřní struktury, aby se s nima dalo později pracovat
	pinstruct.pinTXEN	= GPIO_PinTXEN;
	pinstruct.portTXEN	= GPIO_PortTXEN;

	// zapne clock pro port
	if(pinstruct.portTXEN!=0){
		Clock_EnablePort(pinstruct.portTXEN);
	}

	// TX_EN as output
	GPIO_InitStruct.Pin = pinstruct.pinTXEN;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_PULLDOWN;
	GPIO_InitStruct.Speed = GPIO_SPEED_HIGH;
	HAL_GPIO_Init(pinstruct.portTXEN, &GPIO_InitStruct);

}

/*********************************************************
 *
 *
 * INICIALIZACE SAMOTN0HO NRF905, v tomto místě už musí být inicializované SPI
 *
 *
 *********************************************************/

/**
  * @brief
  * @param
  * @retval None
  */
void NRF905_Init(SPI_HandleTypeDef *hspi) {

	uint32_t len = 0;
	uint8_t buffer[32];

	NRF905_status = NRF905_SLEEP;

	HAL_GPIO_WritePin(pinstruct.portSS, pinstruct.pinSS, GPIO_PIN_SET);
	HAL_GPIO_WritePin(pinstruct.portPWR, pinstruct.pinPWR, GPIO_PIN_SET);
	HAL_GPIO_WritePin(pinstruct.portTRXCE, pinstruct.pinTRXCE, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(pinstruct.portTXEN, pinstruct.pinTXEN, GPIO_PIN_RESET);
	HAL_Delay(1);

	wirelessRunning = 1;

	HAL_Delay(3);
	// vždy po inicializaci se musí zapsat aspoň nějaká konfigurace,
	// protože po ztrátě napájení se konfigurace z čipu SMAŽE
	NRF905_WriteDefaultConfiguration(hspi);
	HAL_Delay(3);

	NRF905_SetRx(hspi);
	// vyčistí čip, pokud v sobě má nějaké nevyclockané data
	// TODO: možná to není potřeba, ale nic se tím nezkazí
	NRF905_RxPacket(hspi, buffer, &len);

}

/**
  * @brief
  * @param
  * @param
  * @retval None
  */
void NRF905_WriteConfiguration(SPI_HandleTypeDef *hspi, uint8_t *NRF905_config){
	uint8_t zeroBuffer[10];
	NRF905_Cmd_TypeDef cmd 	= 	NRF905_WC;

	HAL_GPIO_WritePin(pinstruct.portSS, pinstruct.pinSS, GPIO_PIN_RESET); // SS low
	HAL_SPI_TransmitReceive(hspi, &cmd, (uint8_t *)zeroBuffer, 1, 50);
	HAL_SPI_TransmitReceive(hspi, (uint8_t *)NRF905_config, (uint8_t *)zeroBuffer, 10, 100);
	HAL_GPIO_WritePin(pinstruct.portSS, pinstruct.pinSS, GPIO_PIN_SET);	// SS high
}

/**
  * @brief
  * @param
  * @param
  * @retval None
  */
void NRF905_ReadConfiguration(SPI_HandleTypeDef *hspi, uint8_t *NRF905_config){
	uint8_t zeroBuffer[10];
	NRF905_Cmd_TypeDef cmd	=	NRF905_RC;

	HAL_GPIO_WritePin(pinstruct.portSS, pinstruct.pinSS, GPIO_PIN_RESET); // SS low
	HAL_SPI_TransmitReceive(hspi, &cmd, (uint8_t *)zeroBuffer, 1, 50);
	HAL_SPI_TransmitReceive(hspi, (uint8_t *)zeroBuffer, (uint8_t *)NRF905_config, 10, 100);
	HAL_GPIO_WritePin(pinstruct.portSS, pinstruct.pinSS, GPIO_PIN_SET); // SS high
}

/**
  * @brief
  * @param
  * @retval None
  */
void NRF905_WriteDefaultConfiguration(SPI_HandleTypeDef *hspi){

	uint8_t NRF905_DefaultConfig[10] = {
		0x6C,					// channel
		0x0C,					// paPwr +10 dBm
		0x44,					// TxAfw+RxAfw = 4
		0x20, 0x20,				// TxPw + RxPw = 32
		0xE7, 0xE7, 0xE7, 0xE7,	// address
		0x58					// 8bit CRC, CRC EN, 16MHz XTAL, no external signal, output freq 500 kHz
	};

	uint8_t zeroBuffer[10];
	NRF905_Cmd_TypeDef cmd	=	NRF905_WC;

	HAL_GPIO_WritePin(pinstruct.portSS, pinstruct.pinSS, GPIO_PIN_RESET); // SS low
	HAL_SPI_TransmitReceive(hspi, &cmd, (uint8_t *)zeroBuffer, 1, 50);
	HAL_SPI_TransmitReceive(hspi, (uint8_t *)NRF905_DefaultConfig, (uint8_t *)zeroBuffer, 10, 100);
	HAL_GPIO_WritePin(pinstruct.portSS, pinstruct.pinSS, GPIO_PIN_SET);	// SS high
}

/**
  * @brief
  * @param
  * @retval None
  */
void NRF905_SetTx(SPI_HandleTypeDef *hspi){

	if(NRF905_status!=NRF905_TX){

		NRF905_status = NRF905_TX;

		HAL_GPIO_WritePin(pinstruct.portTRXCE, pinstruct.pinTRXCE, GPIO_PIN_RESET);	// TRX_CE low
		HAL_GPIO_WritePin(pinstruct.portTXEN, pinstruct.pinTXEN, GPIO_PIN_SET);		// TXEN high

		// delay for mode change(>=650us)
		HAL_Delay(1);
	}
}

/**
  * @brief
  * @param
  * @retval None
  */
void NRF905_SetRx(SPI_HandleTypeDef *hspi)
{
	if(NRF905_status!=NRF905_RX){

		NRF905_status = NRF905_RX;

		HAL_GPIO_WritePin(pinstruct.portTXEN, pinstruct.pinTXEN, GPIO_PIN_RESET);	// TXEN low
		HAL_GPIO_WritePin(pinstruct.portTRXCE, pinstruct.pinTRXCE, GPIO_PIN_SET);	// TRX_CE high

		// delay for mode change(>=650us)
		HAL_Delay(1);
	}
}

/**
  * @brief
  * @param
  * @param
  * @param
  * @retval None
  */
void NRF905_TxPacket(SPI_HandleTypeDef *hspi, uint8_t *TxBuffer, uint32_t len){
	uint8_t txAddress[4];
	uint8_t zeroBuffer1[32] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
	uint8_t zeroBuffer2[32] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
	uint8_t cmd;

    txAddress[0] = 0xE7;
    txAddress[1] = 0xE7;
    txAddress[2] = 0xE7;
    txAddress[3] = 0xE7;

	// Write payload command and data
	cmd=NRF905_WTP;
	HAL_GPIO_WritePin(pinstruct.portSS, pinstruct.pinSS, GPIO_PIN_RESET); // SS low
	HAL_SPI_TransmitReceive(hspi, &cmd, (uint8_t*)zeroBuffer2, 1, 50); // pošle příkaz
	// TODO: když do posledního řádku napíšu místo 32 "len", tak se to zesere a odesílá to kraviny
	HAL_SPI_TransmitReceive(hspi, (uint8_t*)TxBuffer, (uint8_t*)zeroBuffer2, len, 1000); // pošle data
	HAL_SPI_TransmitReceive(hspi, (uint8_t*)zeroBuffer1, (uint8_t*)zeroBuffer2, (32-len), 1000); // pošle data
	HAL_GPIO_WritePin(pinstruct.portSS, pinstruct.pinSS, GPIO_PIN_SET); // SS high
	HAL_Delay(1); // TODO: asi to tu nemusí být, ale přijímač to bez toho asi nestihne přijmout

	// Write address command
	cmd=NRF905_WTA;
	HAL_GPIO_WritePin(pinstruct.portSS, pinstruct.pinSS, GPIO_PIN_RESET); // SS low
	HAL_SPI_TransmitReceive(hspi, &cmd, (uint8_t*)zeroBuffer2, 1, 50);
	HAL_SPI_TransmitReceive(hspi, (uint8_t*)txAddress, (uint8_t*)zeroBuffer2, 4, 100);
	HAL_GPIO_WritePin(pinstruct.portSS, pinstruct.pinSS, GPIO_PIN_SET); // SS high

	// Set TRX_CE high, start Tx data transmission, CE pulse
	//HAL_GPIO_WritePin(pinstruct.portTXEN, pinstruct.pinTXEN, GPIO_PIN_SET);	// TXEN high
	HAL_GPIO_WritePin(pinstruct.portTRXCE, pinstruct.pinTRXCE, GPIO_PIN_SET);	// TRX_CE
	HAL_Delay(1); // TODO: stačí 10 mikrosekund puls (pg. 17, flowchart ShockBurst transmit of nRF905)
	HAL_GPIO_WritePin(pinstruct.portTRXCE, pinstruct.pinTRXCE, GPIO_PIN_RESET);	// TRX_CE
}

/**
  * @brief
  * @param
  * @param
  * @param
  * @retval None
  */
void NRF905_RxPacket(SPI_HandleTypeDef *hspi, uint8_t *RxBuffer, uint32_t *len){

	uint8_t zeroBuffer[40];
	uint8_t cmd;
	uint8_t i = 0;

	uint32_t msglen = 0;

	HAL_GPIO_WritePin(pinstruct.portTRXCE, pinstruct.pinTRXCE, GPIO_PIN_RESET);	// TRX_CE low
	HAL_GPIO_WritePin(pinstruct.portSS, pinstruct.pinSS, GPIO_PIN_RESET); // SS low

    cmd=NRF905_RRP;
    HAL_SPI_TransmitReceive(hspi, &cmd, (uint8_t *)zeroBuffer, 1, 50);

    // vyclockava data ven, dokud pin DataReady nespadne do nuly, maximalne vsak 32 znaku
    for(i=0; i<32; i++){
    	HAL_SPI_TransmitReceive(hspi, (uint8_t *)zeroBuffer, &RxBuffer[i], 1, 100);
    	msglen++;
    	if(HAL_GPIO_ReadPin(pinstruct.portDR, pinstruct.pinDR) ==  GPIO_PIN_RESET){
    		break;
    	}
    }

    *len = msglen;

	HAL_GPIO_WritePin(pinstruct.portSS, pinstruct.pinSS, GPIO_PIN_SET);		// SS high
    HAL_GPIO_WritePin(pinstruct.portTRXCE, pinstruct.pinTRXCE, GPIO_PIN_SET);	// TRX_CE high
}

/**
  * @brief
  * @param
  * @param
  * @retval None
  */
void NRF905_Config_GetChNo(SPI_HandleTypeDef *hspi, uint16_t *chno){
	uint8_t NRF905_TempConfig[10];
	uint8_t tmp = 0;

	// precte celou konfiguraci fyzicky z chipu
	NRF905_ReadConfiguration(hspi, NRF905_TempConfig);

    tmp |= NRF905_TempConfig[0] + ((NRF905_TempConfig[1] & 0x01) << 8);	// 8b + 1b z chan num

    *chno = tmp;
}

/**
  * @brief
  * @param chno = hodnota 9b dlouha, zadny offset (cislo napr 0b10001100)
  * @param
  * @retval None
  */
void NRF905_Config_SetChNo(SPI_HandleTypeDef *hspi, uint16_t chno){
	uint8_t NRF905_TempConfig[10];

	// precte konfiguraci fyzicky z chipu
	NRF905_ReadConfiguration(hspi, NRF905_TempConfig);

	NRF905_TempConfig[0] = chno & 0xFF;		// Pouze spodnich 8b
	NRF905_TempConfig[1] &= 0xFE;			// 9. bit vynuluju
	NRF905_TempConfig[1] |= (chno >> 8) & 0x01; // 9. bit nastavim podle parametru

	// zapise konfiguraci fyzicky do chipu
	NRF905_WriteConfiguration(hspi, NRF905_TempConfig);

}

/**
  * @brief
  * @param
  * @param
  * @retval None
  */
void NRF905_Config_GetFreqBand(SPI_HandleTypeDef *hspi, uint8_t *band){
	uint8_t NRF905_TempConfig[10];
	uint8_t tmp = 0;

	// precte konfiguraci fyzicky z cipu
	NRF905_ReadConfiguration(hspi, NRF905_TempConfig);

    tmp = NRF905_TempConfig[1] & (0b10 >> 1);

    *band = tmp;
}

/**
  * @brief b1
  * @param band = hodnota 0b1/0b0
  * @param
  * @retval None
  */
void NRF905_Config_SetFreqBand(SPI_HandleTypeDef *hspi, uint8_t band){
	uint8_t NRF905_TempConfig[10];
	uint8_t tmp = 0;

	// precte konfiguraci fyzicky z cipu
	NRF905_ReadConfiguration(hspi, NRF905_TempConfig);

	band &= (0b10 >> 1);					// Vezmu jen informaci 0/1
	NRF905_TempConfig[1] &= (~0b10);		// b1 v registru vynuluju
	NRF905_TempConfig[1] |= (band << 1); 	// b1 bit nastavim podle parametru

    // zapise konfiguraci fyzicky do chipu
    NRF905_WriteConfiguration(hspi, NRF905_TempConfig);
}

/**
  * @brief bit b5
  * @param
  * @param
  * @retval None
  */
void NRF905_Config_GetAutoRetran(SPI_HandleTypeDef *hspi, uint8_t *autoRetran){
	uint8_t NRF905_TempConfig[10];
	uint32_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	NRF905_ReadConfiguration(hspi, NRF905_TempConfig);

	tmp = NRF905_TempConfig[1] & 0x20;
    tmp >>= 5;
    *autoRetran = tmp;
}

/**
  * @brief bit b5
  * @param autoRetran = hodnota 0b1/0b0
  * @param
  * @retval None
  */
void NRF905_Config_SetAutoRetran(SPI_HandleTypeDef *hspi, uint8_t autoRetran){
	uint8_t NRF905_TempConfig[10];
	uint8_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	NRF905_ReadConfiguration(hspi, NRF905_TempConfig);

	autoRetran &= (0x20 >> 5);					// Vezmu jen informaci 0/1
	NRF905_TempConfig[1] &= (~0x20);			// b5 v registru vynuluju
	NRF905_TempConfig[1] |= (autoRetran << 5); 	// b5 bit nastavim podle parametru


	// zapise konfiguraci fyzicky do chipu
	NRF905_WriteConfiguration(hspi, NRF905_TempConfig);
}

/**
  * @brief
  * @param
  * @param
  * @retval None
  */
void NRF905_Config_GetRxRedPwr(SPI_HandleTypeDef *hspi, uint8_t *rxRedPwr){
	uint8_t NRF905_TempConfig[10];
	uint32_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	NRF905_ReadConfiguration(hspi, NRF905_TempConfig);

    tmp = NRF905_TempConfig[1] & 0x10;
    tmp >>= 4;

	*rxRedPwr = tmp;
}

/**
  * @brief b4
  * @param rxRedPwr = hodnota 0b1/0b0
  * @param
  * @retval None
  */
void NRF905_Config_SetRxRedPwr(SPI_HandleTypeDef *hspi, uint8_t rxRedPwr){
	uint8_t NRF905_TempConfig[10];
	uint8_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	NRF905_ReadConfiguration(hspi, NRF905_TempConfig);

	rxRedPwr &= (0x10 >> 4);				// Vezmu jen informaci 0/1
	NRF905_TempConfig[1] &= (~0x10);		// b5 v registru vynuluju
	NRF905_TempConfig[1] |= (rxRedPwr << 4);// b5 bit nastavim podle parametru

	// zapise konfiguraci fyzicky do chipu
	NRF905_WriteConfiguration(hspi, NRF905_TempConfig);
}

/**
  * @brief
  * @param
  * @param
  * @retval None
  */
void NRF905_Config_GetPaPwr(SPI_HandleTypeDef *hspi, uint8_t *paPwr){
	uint8_t NRF905_TempConfig[10];
	uint32_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	NRF905_ReadConfiguration(hspi, NRF905_TempConfig);

    tmp = NRF905_TempConfig[1] & 0x0C;
    tmp >>= 2;

    *paPwr = tmp;
}

/**
  * @brief
  * @param rxRedPwr = hodnota 2b dlouha, tj. od 0b00 do 0b11
  * @param
  * @retval None
  */
void NRF905_Config_SetPaPwr(SPI_HandleTypeDef *hspi, uint8_t paPwr){
	uint8_t NRF905_TempConfig[10];
	uint8_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	NRF905_ReadConfiguration(hspi, NRF905_TempConfig);

	paPwr &= (0x0C >> 2);					// Vezmu jen informaci 0/1
	NRF905_TempConfig[1] &= (~0x0C);		// b2 a b3 v registru vynuluju
	NRF905_TempConfig[1] |= (paPwr << 2); 	// b2 a b3 nastavim podle parametru

	// zapise konfiguraci fyzicky do chipu
	NRF905_WriteConfiguration(hspi, NRF905_TempConfig);
}

/**
  * @brief
  * @param
  * @param
  * @retval None
  */
void NRF905_Config_GetHfreqPll(SPI_HandleTypeDef *hspi, uint8_t *hfreqPll){
	uint8_t NRF905_TempConfig[10];
	uint32_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	NRF905_ReadConfiguration(hspi, NRF905_TempConfig);

	// vytahne prislusny bit a zarovna ho vpravo
    tmp = NRF905_TempConfig[1] & 0x02;
    tmp >>= 1;

	*hfreqPll = tmp;
}

/**
  * @brief b1
  * @param rxRedPwr = hodnota 1b dlouha, tj. 0b1 nebo 0b1
  * @param
  * @retval None
  */
void NRF905_Config_SetHfreqPll(SPI_HandleTypeDef *hspi, uint8_t hfreqPll){
	uint8_t NRF905_TempConfig[10];
	uint8_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	NRF905_ReadConfiguration(hspi, NRF905_TempConfig);

	hfreqPll &= (0x02 >> 1);					// Vezmu jen informaci 0/1
	NRF905_TempConfig[1] &= (~0x02);			// b1 v registru vynuluju
	NRF905_TempConfig[1] |= (hfreqPll << 1); 	// b1 bit nastavim podle parametru

	// zapise konfiguraci fyzicky do chipu
	NRF905_WriteConfiguration(hspi, NRF905_TempConfig);
}

/**
  * @brief
  * @param
  * @param
  * @retval None
  */
void NRF905_Config_GetTxAfw(SPI_HandleTypeDef *hspi, uint8_t *txAfw){
	uint8_t NRF905_TempConfig[10];
	uint32_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	NRF905_ReadConfiguration(hspi, NRF905_TempConfig);

	// vytahne prislusne bity a zarovna je vpravo
    tmp = (NRF905_TempConfig[2] & 0x70);
    tmp >>= 4;

    *txAfw = tmp;
}

/**
  * @brief
  * @param txAfw = hodnota 3b dlouha, tj. od 0b000 do 0b111
  * @param
  * @retval None
  */
void NRF905_Config_SetTxAfw(SPI_HandleTypeDef *hspi, uint8_t txAfw){
	uint8_t NRF905_TempConfig[10];
	uint8_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	NRF905_ReadConfiguration(hspi, NRF905_TempConfig);

	txAfw &= (0x70 >> 4);					// Vezmu jen informaci na spodnich trech bitech
	NRF905_TempConfig[2] &= (~0x70);		// b6:b4 v registru vynuluju
	NRF905_TempConfig[2] |= (txAfw << 4); 	// b6:b4  bit nastavim podle parametru

	// zapise konfiguraci fyzicky do chipu
	NRF905_WriteConfiguration(hspi, NRF905_TempConfig);
}

/**
  * @brief
  * @param
  * @param
  * @retval None
  */
void NRF905_Config_GetRxAfw(SPI_HandleTypeDef *hspi, uint8_t *rxAfw){
	uint8_t NRF905_TempConfig[10];
	uint32_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	NRF905_ReadConfiguration(hspi, NRF905_TempConfig);

    tmp = (NRF905_TempConfig[2] & 0x07);

    *rxAfw = tmp;
}

/**
  * @brief
  * @param rxAfw = hodnota 3b dlouha, tj. od 0b000 do 0b111
  * @param
  * @retval None
  */
void NRF905_Config_SetRxAfw(SPI_HandleTypeDef *hspi, uint8_t rxAfw){
	uint8_t NRF905_TempConfig[10];
	uint8_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	NRF905_ReadConfiguration(hspi, NRF905_TempConfig);

	rxAfw &= (0x07 >> 0);					// Vezmu jen informaci na spodnich trech bitech
	NRF905_TempConfig[2] &= (~0x07);		// b2:b0 v registru vynuluju
	NRF905_TempConfig[2] |= (rxAfw << 0); 	// b2:b0  bit nastavim podle parametru

	// zapise konfiguraci fyzicky do chipu
	NRF905_WriteConfiguration(hspi, NRF905_TempConfig);

}

/**
  * @brief
  * @param
  * @param
  * @retval None
  */
void NRF905_Config_GetRxPw(SPI_HandleTypeDef *hspi, uint8_t *rxPw){
	uint8_t NRF905_TempConfig[10];
	uint32_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	NRF905_ReadConfiguration(hspi, NRF905_TempConfig);

    tmp = (NRF905_TempConfig[3] & 0x3F);

	*rxPw = tmp;
}

/**
  * @brief
  * @param rxPw = hodnota 6b dlouha, tj. od 0b00000 do 0b111111
  * @param
  * @retval None
  */
void NRF905_Config_SetRxPw(SPI_HandleTypeDef *hspi, uint8_t rxPw){
	uint8_t NRF905_TempConfig[10];
	uint8_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	NRF905_ReadConfiguration(hspi, NRF905_TempConfig);

	rxPw &= (0x3F >> 0);					// Vezmu jen informaci na spodnich trech bitech
	NRF905_TempConfig[3] &= (~0x3F);		// b5:b0 v registru vynuluju
	NRF905_TempConfig[3] |= (rxPw << 0); 	// b5:b0  bit nastavim podle parametru

	// zapise konfiguraci fyzicky do chipu
	NRF905_WriteConfiguration(hspi, NRF905_TempConfig);

}

/**
  * @brief
  * @param
  * @param
  * @retval None
  */
void NRF905_Config_GetTxPw(SPI_HandleTypeDef *hspi, uint8_t *txPw){
	uint8_t NRF905_TempConfig[10];
	uint32_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	NRF905_ReadConfiguration(hspi, NRF905_TempConfig);

    tmp = (NRF905_TempConfig[4] & 0x3F);

    *txPw = tmp;
}

/**
  * @brief
  * @param txPw = hodnota 6b dlouha, tj. od 0b00000 do 0b111111
  * @param
  * @retval None
  */
void NRF905_Config_SetTxPw(SPI_HandleTypeDef *hspi, uint8_t txPw){
	uint8_t NRF905_TempConfig[10];
	uint8_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	NRF905_ReadConfiguration(hspi, NRF905_TempConfig);

	txPw &= (0x3F >> 0);					// Vezmu jen informaci na spodnich trech bitech
	NRF905_TempConfig[4] &= (~0x3F);		// b5:b0 v registru vynuluju
	NRF905_TempConfig[4] |= (txPw << 0); 	// b5:b0  bit nastavim podle parametru

	// zapise konfiguraci fyzicky do chipu
	NRF905_WriteConfiguration(hspi, NRF905_TempConfig);
}

/**
  * @brief
  * @param
  * @param
  * @retval None
  */
void NRF905_Config_GetRxAddress(SPI_HandleTypeDef *hspi, uint32_t *rxAddress){
	uint8_t NRF905_TempConfig[10];
	uint32_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	NRF905_ReadConfiguration(hspi, NRF905_TempConfig);

    tmp = NRF905_TempConfig[8];
    tmp <<= 8 ;
    tmp |= NRF905_TempConfig[7];
    tmp <<= 8 ;
    tmp |= NRF905_TempConfig[6];
    tmp <<= 8 ;
    tmp |= NRF905_TempConfig[5];

    *rxAddress = tmp;
}

/**
  * @brief
  * @param
  * @param
  * @retval None
  */
void NRF905_Config_SetRxAddress(SPI_HandleTypeDef *hspi, uint32_t rxAddress){
	uint8_t NRF905_TempConfig[10];
	uint8_t tmp = 0;

	// uloží si do pomocné proměnné adresu pro příjem, aby se s ní dalo pracovat jinde
	address = rxAddress;

	// precte konfiguraci fyzicky z chipu
	NRF905_ReadConfiguration(hspi, NRF905_TempConfig);

	tmp = (uint8_t) (rxAddress>>24);
    NRF905_TempConfig[8] = tmp&0xFF;

	tmp = (uint8_t) (rxAddress>>16);
    NRF905_TempConfig[7] = tmp&0xFF;

	tmp = (uint8_t) (rxAddress>>8);
    NRF905_TempConfig[6] = tmp&0xFF;

    NRF905_TempConfig[5] = (uint8_t)(tmp&0xFF);

	// zapise konfiguraci fyzicky do chipu
	NRF905_WriteConfiguration(hspi, NRF905_TempConfig);

}

/**
  * @brief
  * @param
  * @param
  * @retval None
  */
void NRF905_Config_GetCrcMode(SPI_HandleTypeDef *hspi, uint8_t *crcMode){
	uint8_t NRF905_TempConfig[10];
	uint32_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	NRF905_ReadConfiguration(hspi, NRF905_TempConfig);

    tmp = NRF905_TempConfig[9] & 0x80;
    tmp >>= 7;

    *crcMode = tmp;
}

/**
  * @brief
  * @param crcMode = hodnota 1b dlouha, tj. 0b0 nebo 0b1
  * @param
  * @retval None
  */
void NRF905_Config_SetCrcMode(SPI_HandleTypeDef *hspi, uint8_t crcMode){
	uint8_t NRF905_TempConfig[10];
	uint8_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	NRF905_ReadConfiguration(hspi, NRF905_TempConfig);

	crcMode &= (0x80 >> 7);					// Vezmu jen informaci na spodnich trech bitech
	NRF905_TempConfig[9] &= (~0x80);		// b7 v registru vynuluju
	NRF905_TempConfig[9] |= (crcMode << 7); // b7  bit nastavim podle parametru

	// zapise konfiguraci fyzicky do chipu
	NRF905_WriteConfiguration(hspi, NRF905_TempConfig);

}

/**
  * @brief
  * @param
  * @param
  * @retval None
  */
void NRF905_Config_GetCrcEn(SPI_HandleTypeDef *hspi, uint8_t *crcEn){
	uint8_t NRF905_TempConfig[10];
	uint32_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	NRF905_ReadConfiguration(hspi, NRF905_TempConfig);

    tmp = NRF905_TempConfig[9] & 0x40;
    tmp >>= 6;

    *crcEn = tmp;
}

/**
  * @brief
  * @param crcEn = hodnota 1b dlouha, tj. 0b0 nebo 0b1
  * @param
  * @retval None
  */
void NRF905_Config_SetCrcEn(SPI_HandleTypeDef *hspi, uint8_t crcEn){
	uint8_t NRF905_TempConfig[10];
	uint8_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	NRF905_ReadConfiguration(hspi, NRF905_TempConfig);

	crcEn &= (0x40 >> 6);					// Vezmu jen informaci na spodnich trech bitech
	NRF905_TempConfig[9] &= (~0x40);		// b6 v registru vynuluju
	NRF905_TempConfig[9] |= (crcEn << 6); 	// b6  bit nastavim podle parametru

	// zapise konfiguraci fyzicky do chipu
	NRF905_WriteConfiguration(hspi, NRF905_TempConfig);

}

/**
  * @brief
  * @param
  * @param
  * @retval None
  */
void NRF905_Config_GetXof(SPI_HandleTypeDef *hspi, uint8_t *xof){
	uint8_t NRF905_TempConfig[10];
	uint32_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	NRF905_ReadConfiguration(hspi, NRF905_TempConfig);

    tmp = NRF905_TempConfig[9] & 0x38;
    tmp >>= 3;

    *xof = tmp;
}

/**
  * @brief
  * @param xof = hodnota 3b dlouha, tj. od 0b000 do 0b111
  * @param
  * @retval None
  */
void NRF905_Config_SetXof(SPI_HandleTypeDef *hspi, uint8_t xof){
	uint8_t NRF905_TempConfig[10];
	uint8_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	NRF905_ReadConfiguration(hspi, NRF905_TempConfig);

	xof &= (0x38 >> 3);					// Vezmu jen informaci na spodnich trech bitech
	NRF905_TempConfig[9] &= (~0x38);		// b5:b3 v registru vynuluju
	NRF905_TempConfig[9] |= (xof << 3); 	// b5:b3  bit nastavim podle parametru

	// zapise konfiguraci fyzicky do chipu
	NRF905_WriteConfiguration(hspi, NRF905_TempConfig);

}

/**
  * @brief
  * @param
  * @param
  * @retval None
  */
void NRF905_Config_GetUpClkEn(SPI_HandleTypeDef *hspi, uint8_t *upClkEn){
	uint8_t NRF905_TempConfig[10];
	uint32_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	NRF905_ReadConfiguration(hspi, NRF905_TempConfig);

    tmp = NRF905_TempConfig[9] & 0x04;
    tmp >>= 2;

    *upClkEn = tmp;
}

/**
  * @brief
  * @param upClkEn = hodnota 1b dlouha, tj. 0b0 nebo 0b1
  * @param
  * @retval None
  */
void NRF905_Config_SetUpClkEn(SPI_HandleTypeDef *hspi, uint8_t upClkEn){
	uint8_t NRF905_TempConfig[10];
	uint8_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	NRF905_ReadConfiguration(hspi, NRF905_TempConfig);

	upClkEn &= (0x4 >> 2);					// Vezmu jen informaci na spodnich trech bitech
	NRF905_TempConfig[9] &= (~0x04);		// b2 registru vynuluju
	NRF905_TempConfig[9] |= (upClkEn << 2); // b2 bit nastavim podle parametru

	// zapise konfiguraci fyzicky do chipu
	NRF905_WriteConfiguration(hspi, NRF905_TempConfig);

}

/**
  * @brief
  * @param
  * @param
  * @retval None
  */
void NRF905_Config_GetUpClkFreq(SPI_HandleTypeDef *hspi, uint8_t *upClkFreq){
	uint8_t NRF905_TempConfig[10];
	uint32_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	NRF905_ReadConfiguration(hspi, NRF905_TempConfig);

    tmp = NRF905_TempConfig[9] & 0x03;

    *upClkFreq = tmp;
}

/**
  * @brief
  * @param upClkFreq = hodnota 2b dlouha, tj. od 0b00 do 0b11
  * @param
  * @retval None
  */
void NRF905_Config_SetUpClkFreq(SPI_HandleTypeDef *hspi, uint8_t upClkFreq){
	uint8_t NRF905_TempConfig[10];
	uint8_t tmp = 0;

	// precte konfiguraci fyzicky z chipu
	NRF905_ReadConfiguration(hspi, NRF905_TempConfig);

	upClkFreq &= (0x3 >> 0);					// Vezmu jen informaci na spodnich trech bitech
	NRF905_TempConfig[9] &= (~0x03);			// b1:b0 v registru vynuluju
	NRF905_TempConfig[9] |= (upClkFreq << 0); 	// b1:b0  bit nastavim podle parametru

	// zapise konfiguraci fyzicky do chipu
	NRF905_WriteConfiguration(hspi, NRF905_TempConfig);

}

/**
  * @brief
  * @param
  * @param
  * @param
  * @retval None
  */
void NRF905_SetDRInterrupt(IRQn_Type IRQn, uint32_t PreemptPriority, uint32_t SubPriority){
	HAL_NVIC_SetPriority(IRQn, PreemptPriority, SubPriority);
	HAL_NVIC_EnableIRQ(IRQn);
}

/**
  * @brief
  * @retval None
  */
void NRF905_Start(){
	HAL_GPIO_WritePin(pinstruct.portPWR, pinstruct.pinPWR, GPIO_PIN_SET);
	wirelessRunning = 1;
}

/**
  * @brief
  * @retval None
  */
void NRF905_Stop(){
	HAL_GPIO_WritePin(pinstruct.portPWR, pinstruct.pinPWR, GPIO_PIN_RESET);
	wirelessRunning = 0;
}

void NRF905_Reset(SPI_HandleTypeDef *hspi, uint8_t delay){
	HAL_GPIO_WritePin(pinstruct.portPWR, pinstruct.pinPWR, GPIO_PIN_RESET);
	HAL_Delay(delay);
	HAL_GPIO_WritePin(pinstruct.portPWR, pinstruct.pinPWR, GPIO_PIN_SET);
}

/**
  * @brief This function is called in EXTI line interrupt to handle Data Ready pin
  * @param
  * @retval None
  */
void NRF905_DRCallback(SPI_HandleTypeDef *hspi){
	uint32_t len = 0;
	char data[100];


	// todo: asi by se mohl poladit interrupt (zapnout nástupná a sestupná hrana)
	// todo: asi by se tu mohl ověřovat pin
	//if(HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_3) ==  GPIO_PIN_SET){

		//BSP_LED_Toggle(RED1);


		// DR callback vyskočí na high jednak při příjmu nového validního packetu, ale taky při odeslání packetu asi na 530 mikrosekund
		if(NRF905_status==NRF905_RX){

			NRF905_RxPacket(hspi, (uint8_t*)data, &len);

			// TODO: dodělat ověření validity packetu
			// TODO: možná by tu mohl být dvojitý buffer
			if(wirelessRunning){
				NRF905_MessageReceived(hspi, data, len);
			}

		}

	//}

}

/**
  * @brief
  * @param
  * @param
  * @param
  * @retval None
  */
__weak void NRF905_MessageReceived(SPI_HandleTypeDef *hspi, char *msg, uint32_t len){

}

/**
  * @brief  This function is executed in case of error occurrence on NRF905 module.
  * @param  None
  * @retval None
  */
__weak void NRF905_Error_Handler(void){

}
