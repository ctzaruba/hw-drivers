/**
  ******************************************************************************
  * File Name          : nrf905_std.c
  * Author
  * Description        : This file handles nrf905 data flow
  *
  * How to use this library?
  *
  ******************************************************************************/

#include "nrf905_std.h"

// todo: toto patří do hlavičkového souboru
// todo: navíc by bylo fajn to definovat jako ifndef, aby se to dalo "přebít" v main.h
#define NRF905_BUFFER_SIZE	 128

//SPI_HandleTypeDef 			SpiHandle;
NRF905_StatusTypeDef 		NRF905_status;

// dvojitý buffer - použit proto, že pokud se asynchronně přijmou data a v programu s nimi zároveň pracuju, přepisoval bych si je "pod prdelí"
// TODO: implementovat to :)
uint8_t						bufferSelector;
char 						receiveBuffer[2][NRF905_BUFFER_SIZE];

struct NRF905_PinsStruct pinstruct;

__IO uint8_t wirelessRunning = 0;

uint8_t NRF905_config[10] = {
	0x6C,
	0x0C,
	0x44,
	0x20, 0x20,
	0xCC, 0xCC, 0xCC, 0xCC,
	0x58
};

/*********************************************************
 *
 *
 * INICIALIZACE PINŮ NRF905, CO JSOU PŘIPOJENÉ K SPI
 *
 *
 *********************************************************/
void NRF905_SPI_Init(void){

	GPIO_InitTypeDef GPIO_InitTypeDefStruct;
	SPI_InitTypeDef SPI_InitTypeDefStruct;

	// enable SPI clock
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_SPI1, ENABLE);

	// enable SPI port clock
	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_GPIOA , ENABLE);

	GPIO_PinAFConfig(GPIOA, GPIO_PinSource5, GPIO_AF_0);
	GPIO_PinAFConfig(GPIOA, GPIO_PinSource6, GPIO_AF_0);
	GPIO_PinAFConfig(GPIOA, GPIO_PinSource7, GPIO_AF_0);
	GPIO_PinAFConfig(GPIOA, GPIO_PinSource4, GPIO_AF_0); // todo: toto tu asi nemusí být

	// mosi, miso, sck
	GPIO_InitTypeDefStruct.GPIO_Pin = GPIO_Pin_5 | GPIO_Pin_6 | GPIO_Pin_7;
	GPIO_InitTypeDefStruct.GPIO_Mode = GPIO_Mode_AF;
	GPIO_InitTypeDefStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitTypeDefStruct.GPIO_OType = GPIO_OType_PP;
	GPIO_InitTypeDefStruct.GPIO_PuPd = GPIO_PuPd_DOWN;
	GPIO_Init(GPIOA, &GPIO_InitTypeDefStruct);

	// ss
	GPIO_InitTypeDefStruct.GPIO_Pin = GPIO_Pin_4;
	GPIO_InitTypeDefStruct.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_InitTypeDefStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitTypeDefStruct.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_InitTypeDefStruct.GPIO_OType = GPIO_OType_PP;
	GPIO_Init(GPIOA, &GPIO_InitTypeDefStruct);

	// ss high
	GPIO_SetBits(GPIOA, GPIO_Pin_4);

	SPI_I2S_DeInit(SPI1);
	SPI_InitTypeDefStruct.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_2;
	SPI_InitTypeDefStruct.SPI_Direction = SPI_Direction_2Lines_FullDuplex;

	SPI_InitTypeDefStruct.SPI_CPHA = SPI_CPHA_1Edge;
	SPI_InitTypeDefStruct.SPI_CPOL = SPI_CPOL_Low;
	SPI_InitTypeDefStruct.SPI_CRCPolynomial = 7;
	SPI_InitTypeDefStruct.SPI_DataSize = SPI_DataSize_8b;
	SPI_InitTypeDefStruct.SPI_FirstBit = SPI_FirstBit_MSB;
	SPI_InitTypeDefStruct.SPI_NSS = SPI_NSS_Soft;
	SPI_InitTypeDefStruct.SPI_Mode = SPI_Mode_Master;
	SPI_Init(SPI1, &SPI_InitTypeDefStruct);

	SPI_RxFIFOThresholdConfig(SPI1, SPI_RxFIFOThreshold_QF);

	SPI_Cmd(SPI1, ENABLE);

	SPI_SSOutputCmd(SPI1, ENABLE);
}

/*********************************************************
 *
 *
 * INICIALIZACE SAMOTNÉHO SPI PORTU
 *
 *
 *********************************************************/
void NRF905_Pins_Init(){
	GPIO_InitTypeDef GPIO_InitStruct;

	// port clock, TODO: něco s tím udělat
	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_GPIOA, ENABLE);
	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_GPIOB, ENABLE);
	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_GPIOC, ENABLE);
	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_GPIOD, ENABLE);
	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_GPIOE, ENABLE);
	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_GPIOF, ENABLE);

	// enable syscfg clock
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_SYSCFG, ENABLE);
	//RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR, ENABLE); // toto jsem si tu vymyslel

	// DR jako interrupt
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_8;
	GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_NOPULL;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN;
	//GPIO_InitStruct.GPIO_OType = GPIO_OType_OD;
	GPIO_Init(GPIOA, &GPIO_InitStruct);


	// ss high
	//GPIO_SetBits(GPIOA, GPIO_Pin_4);

	// common settings pro ostatni
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_11 | GPIO_Pin_12 | GPIO_Pin_15; // PWR, CE, TXEN
	GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
	GPIO_Init(GPIOA, &GPIO_InitStruct);

	GPIO_WriteBit(GPIOA, GPIO_Pin_11, Bit_SET); // pwr
	GPIO_WriteBit(GPIOA, GPIO_Pin_12, Bit_RESET); // ce
	GPIO_WriteBit(GPIOA, GPIO_Pin_15, Bit_RESET); // txen

	/*
	 * Interrupt DR PA8
	 */
	EXTI_InitTypeDef EXTI_InitStruct;
	NVIC_InitTypeDef NVIC_InitStruct;

	// EXTI line
	SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOA, EXTI_PinSource8);

	// configure exti line
	EXTI_InitStruct.EXTI_Line = EXTI_Line8;
	EXTI_InitStruct.EXTI_Mode = EXTI_Mode_Interrupt;
	EXTI_InitStruct.EXTI_Trigger = EXTI_Trigger_Rising;
	EXTI_InitStruct.EXTI_LineCmd = ENABLE;
	EXTI_Init(&EXTI_InitStruct);

	// ADD IRQ vector to NVIC
	NVIC_InitStruct.NVIC_IRQChannel = EXTI4_15_IRQn;
	NVIC_InitStruct.NVIC_IRQChannelPriority = 0x00;
	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStruct);
}


/*********************************************************
 *
 *
 * INICIALIZACE SAMOTN0HO NRF905, v tomto místě už musí být inicializované SPI
 *
 *
 *********************************************************/

void NRF905_Init(SPI_TypeDef* SPIx) {

	wirelessRunning = 1;

	// z nějakého důvodu se to tam napoprvé nepodaří občas správně zapsat (posune se to o bit), proto je vhodné to tam sypat dvakrát
	// TODO: vyřešit to
	STD_Delay(3);
	NRF905_WriteConfiguration(SPIx, NRF905_config);
	STD_Delay(3);
	NRF905_WriteConfiguration(SPIx, NRF905_config);
	STD_Delay(3); // TODO: asi by to měly být 3ms
}

void NRF905_WriteConfiguration(SPI_TypeDef* SPIx, uint8_t *NRF905_config){
	uint8_t cmd = 0;
	uint8_t i = 0;

	// zapíše configuration poprvé
	cmd = NRF905_WC;
	GPIO_ResetBits(GPIOA, GPIO_Pin_4); // ss low
	//STD_Delay(1);
	SPI1_Send(cmd);
	for(i=0; i<10; i++){
		SPI1_Send(NRF905_config[i]);
	}
	//STD_Delay(2);
	GPIO_SetBits(GPIOA, GPIO_Pin_4); // ss high

	STD_Delay(1);
}

void NRF905_ReadConfiguration(SPI_TypeDef* SPIx, uint8_t *NRF905_config){
	uint8_t cmd = 0;
	uint8_t i = 0;

	cmd = NRF905_RC;
	GPIO_ResetBits(GPIOA, GPIO_Pin_4); // ss low
	//STD_Delay(10);
	SPI1_Send(cmd);
	for(i=0; i<10; i++){
		NRF905_config[i]= SPI1_Send(0);
	}
	GPIO_SetBits(GPIOA, GPIO_Pin_4); // ss high

	STD_Delay(1);
}

void NRF905_SetTx(SPI_TypeDef* SPIx){
	if(NRF905_status!=NRF905_TX){

		NRF905_status = NRF905_TX;
		GPIO_WriteBit(GPIOA, GPIO_Pin_15, Bit_SET); // txen high
		GPIO_WriteBit(GPIOA, GPIO_Pin_12, Bit_RESET); // trxce

		// delay for mode change(>=650us)
		STD_Delay(1);
	}
}

void NRF905_SetRx(SPI_TypeDef* SPIx) {
	if(NRF905_status!=NRF905_RX){

		NRF905_status = NRF905_RX;

		GPIO_WriteBit(GPIOA, GPIO_Pin_12, Bit_SET); // trxce high
		GPIO_WriteBit(GPIOA, GPIO_Pin_15, Bit_RESET); // txen low

		// delay for mode change(>=650us)
		STD_Delay(1);
	}
}

void NRF905_TxPacket(SPI_TypeDef* SPIx, uint8_t *TxBuffer, uint32_t len){
	uint8_t txAddress[4];
	uint8_t cmd = 0;
	uint8_t i = 0;

    txAddress[0] = NRF905_config[8];
    txAddress[1] = NRF905_config[7];
    txAddress[2] = NRF905_config[6];
    txAddress[3] = NRF905_config[5];

	// Write payload command and data
	cmd = NRF905_WTP;
	GPIO_ResetBits(GPIOA, GPIO_Pin_4); // ss low
	SPI1_Send(cmd);
	for(i=0; i<32; i++){
		SPI1_Send(TxBuffer[i]);
	}
	GPIO_SetBits(GPIOA, GPIO_Pin_4); // ss high
	STD_Delay(1); // TODO: asi to tu nemusí být, ale přijímač to bez toho asi nestihne přijmout

	// Write address command
	cmd = NRF905_WTA;

	GPIO_ResetBits(GPIOA, GPIO_Pin_4); // ss low
	SPI1_Send(cmd);
	for(i=0; i<4; i++){
		SPI1_Send(txAddress[i]);
	}
	GPIO_SetBits(GPIOA, GPIO_Pin_4); // ss high


	// Set TRX_CE high, start Tx data transmission, CE pulse
	GPIO_WriteBit(GPIOA, GPIO_Pin_15, Bit_SET); // txen set
	GPIO_WriteBit(GPIOA, GPIO_Pin_12, Bit_SET); // ce set
	STD_Delay(1); // TODO: stačí 10 mikrosekund puls (pg. 17, flowchart ShockBurst transmit of nRF905)
	GPIO_WriteBit(GPIOA, GPIO_Pin_12, Bit_RESET); // ce reset

}

void NRF905_RxPacket(SPI_TypeDef* SPIx, uint8_t *RxBuffer, uint32_t *len){
	uint8_t cmd = 0;
	uint32_t msglen = 0;
	uint8_t i = 0;

	GPIO_WriteBit(GPIOA, GPIO_Pin_12, Bit_SET); // trxce set
	GPIO_WriteBit(GPIOA, GPIO_Pin_4, Bit_RESET); // ss reset

	// zapíše command ke čtení
    cmd=NRF905_RRP;
	SPI1_Send(cmd);

	// prečte 32b dat
	for(i=0; i<10; i++){
		RxBuffer[i]= SPI1_Send(0);
	}

	// zjistí délku přijatého bufferu bez strlen
	for (uint8_t* p = RxBuffer; *p; ++p) msglen++;
    //msglen = strlen((char *)RxBuffer);
    *len = msglen;

    GPIO_WriteBit(GPIOA, GPIO_Pin_4, Bit_SET); // ss set
    GPIO_WriteBit(GPIOA, GPIO_Pin_12, Bit_SET); // trxce set
}

void NRF905_Config_GetChno(SPI_TypeDef* SPIx, uint32_t *chno){
	uint32_t tmp = 0;

    tmp = NRF905_config[1]&0x01;
    tmp <<= 8 ;
    tmp |= NRF905_config[0];

    *chno = tmp;
}

void NRF905_Config_GetAutoRetran(SPI_TypeDef* SPIx, uint8_t *autoRetran){
	uint32_t tmp = 0;

	tmp = NRF905_config[1]&0x20;
    tmp >>= 5;
    *autoRetran = tmp;
}

void NRF905_Config_GetRxRedPwr(SPI_TypeDef* SPIx, uint8_t *rxRedPwr){
	uint32_t tmp = 0;

    tmp = NRF905_config[1]&0x10;
    tmp >>= 4;

	*rxRedPwr = tmp;
}

void NRF905_Config_GetPaPwr(SPI_TypeDef* SPIx, uint8_t *paPwr){
	uint32_t tmp = 0;

    tmp = NRF905_config[1]&0x0C;
    tmp >>= 2;

    *paPwr = tmp;
}

void NRF905_Config_GetHfreqPll(SPI_TypeDef* SPIx, uint8_t *hfreqPll){
	uint32_t tmp = 0;

    tmp = NRF905_config[1]&0x02;
    tmp >>= 1;

	*hfreqPll = tmp;
}

void NRF905_Config_GetTxAfw(SPI_TypeDef* SPIx, uint8_t *txAfw){
	uint32_t tmp = 0;

    tmp = (NRF905_config[2]&0x70);
    tmp >>= 4;

    *txAfw = tmp;
}

void NRF905_Config_GetRxAfw(SPI_TypeDef* SPIx, uint8_t *rxAfw){
	uint32_t tmp = 0;

    tmp = (NRF905_config[2]&0x07);

    *rxAfw = tmp;
}

void NRF905_Config_GetRxPw(SPI_TypeDef* SPIx, uint8_t *rxPw){
	uint32_t tmp = 0;

    tmp = (NRF905_config[3]&0x3F);

	*rxPw = tmp;
}

void NRF905_Config_GetTxPw(SPI_TypeDef* SPIx, uint8_t *txPw){
	uint32_t tmp = 0;

    tmp = (NRF905_config[4]&0x3F);

    *txPw = tmp;
}

void NRF905_Config_GetRxAddress(SPI_TypeDef* SPIx, uint32_t *rxAddress){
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

void NRF905_Config_GetCrcMode(SPI_TypeDef* SPIx, uint8_t *crcMode){
	uint32_t tmp = 0;

    tmp = NRF905_config[9]&0x80;
    tmp >>= 7;

    *crcMode = tmp;
}

void NRF905_Config_GetCrcEn(SPI_TypeDef* SPIx, uint8_t *crcEn){
	uint32_t tmp = 0;

    tmp = NRF905_config[9]&0x40;
    tmp >>= 6;

    *crcEn = tmp;
}

void NRF905_Config_GetXof(SPI_TypeDef* SPIx, uint8_t *xof){
	uint32_t tmp = 0;

    tmp = NRF905_config[9]&0x38;
    tmp >>= 3;

    *xof = tmp;
}

void NRF905_Config_GetUpClkEn(SPI_TypeDef* SPIx, uint8_t *upClkEn){
	uint32_t tmp = 0;

    tmp = NRF905_config[9]&0x04;
    tmp >>= 2;

    *upClkEn = tmp;
}

void NRF905_Config_GetUpClkFreq(SPI_TypeDef* SPIx, uint8_t *upClkFreq){
	uint32_t tmp = 0;

    tmp = NRF905_config[9]&0x03;

    *upClkFreq = tmp;
}

/*
void NRF905_SetDRInterrupt(IRQn_Type IRQn, uint8_t ExtiPortSource, uint8_t ExtiPinSource, uint32_t ExtiLine, uint32_t Priority){

	EXTI_InitTypeDef EXTI_InitStruct;
	NVIC_InitTypeDef NVIC_InitStruct;

	SYSCFG_EXTILineConfig(ExtiPortSource, ExtiPinSource);

	EXTI_InitStruct.EXTI_Line = ExtiLine;
	EXTI_InitStruct.EXTI_LineCmd = ENABLE;
	EXTI_InitStruct.EXTI_Mode = EXTI_Mode_Interrupt;
	EXTI_InitStruct.EXTI_Trigger = EXTI_Trigger_Rising;
	EXTI_Init(&EXTI_InitStruct);

	NVIC_InitStruct.NVIC_IRQChannel = IRQn;
	NVIC_InitStruct.NVIC_IRQChannelPriority = Priority;
	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStruct);
}
*/

void NRF905_Start(){
	wirelessRunning = 1;
}

void NRF905_Stop(){
	wirelessRunning = 0;
}

uint8_t SPI1_Send(uint8_t data){
	while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) == RESET);
	SPI_SendData8(SPI1, data);
	while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_RXNE) == RESET);
	return SPI_ReceiveData8(SPI1);
}

/**
  * @brief This function is called in EXTI line interrupt to handle Data Ready pin
  * @param GPIO_Pin: Specifies the pins connected EXTI line
  * @retval None
  */
void NRF905_DRCallback(SPI_TypeDef* SPIx){
	uint32_t len = 0;
	char data[100];


	// todo: asi by se mohl poladit interrupt (zapnout nástupná a sestupná hrana)
	// todo: asi by se tu mohl ověřovat pin
	//if(HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_3) ==  GPIO_PIN_SET){

		//BSP_LED_Toggle(RED1);


		// DR callback vyskočí na high jednak při příjmu nového validního packetu, ale taky při odeslání packetu asi na 530 mikrosekund
		if(NRF905_status==NRF905_RX){

			NRF905_RxPacket(SPIx, (uint8_t*)data, &len);

			// TODO: dodělat ověření validity packetu
			// TODO: možná by tu mohl být dvojitý buffer
			if(wirelessRunning){
				NRF905_MessageReceived(SPIx, data, len);
			}

		}

	//}

}

__weak void NRF905_MessageReceived(SPI_TypeDef* SPIx, char *msg, uint32_t len){

}

/**
  * @brief  This function is executed in case of error occurrence on NRF905 module.
  * @param  None
  * @retval None
  */
__weak void NRF905_Error_Handler(void){

}
