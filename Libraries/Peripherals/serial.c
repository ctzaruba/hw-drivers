/**
  ******************************************************************************
  * File Name          : serial.c
  * Author
  * Description        : This file handles USART
  *
  * How to use this library?
  *
  * 1) nastavit si do IDE cestu, kde je uložena
  *
  * 2) vyplnit soubor serial_config.h
  *
  * 3) v main specifikovat handler ke každé sběrnici, např.
  * 	UART_HandleTypeDef    	bus0;
  *		UART_HandleTypeDef    	bus1;
  *
  *	4) v interruptím souboru vytvořit obsluhu pro handler, např. jako
  *		void USART1_IRQHandler(void) {
  * 		HAL_UART_IRQHandler(&bus0);
  *		}
  *
  *		void USART3_IRQHandler(void) {
  *			HAL_UART_IRQHandler(&bus1);
  *		}
  *
  *	5) v interruptím souboru přidat následující řádky
  *
  *		void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart) {
  *			Serial_HandleOutcommingMessage(huart);
  *		}
  *
  *		void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart){
  *			Serial_HandleIncommingCharacter(huart);
  *		}
  *
  *		void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart){
  *			Serial_HandleMessagetError(huart);
  *		}
  *
  *	6) data posílám takto
  *		while(Serial_State(SERIAL1)!=SERIAL_OK);
  *		Serial_SendMessage(&bus1, "Ahoj\n");
  *
  *	7) data přijmu tak, že si někde ve vlastním kódě implementuju následující funkci, ta je automaticky volána knihovnou při příchozím znaku
  *
  *		void Serial_MessageReceived(uint8_t number){
  *			char* databuffer;
  *			Serial_GetMessage(number, &databuffer);
  *		}
  *
  ******************************************************************************/
    
#include "serial.h"

// sem se uloží příchozí znak z libovolné sériovky (z které přišel zjistím podle handleru, který mi předá interrupt)
// TODO: možná by to mohlo být pole znaků, pro každou sériovku zvlášť
uint8_t	serialCharacter = 0;

// Lookup table
/* serialLUT[0] ...  USART1
 *			.
 *			.
 * serialLUT[7] ...  USART8
 * serialLUT[8] ...  UART1
 * 			.
 * 			.
 * 			.
 * serialLUT[15] ...  UART8
 *
 * Použití:
 * pomocí makra SERIALNUM se specifikuje, kolik sériovek budu používat, např. dvě sériovky USART1 a USART3.
 * do příslušného prvku pole serialLUT uložím index sériovky, pod kterým pak budu sériovku používat
 * teda např. serialLUT[0] = 0; a serialLUT[2] = 1; specifikuje, že USART1 bude nultý a USART3 bude první.
 */
__IO uint8_t	serialLUT[16];

uint8_t serialPortsCounter = 0;

// zjistím, jestli sériovka zrovna něco posílá/přijímá, nebo ne
__IO FlagStatus	serialRxBusy[SERIALNUM];
__IO FlagStatus	serialTxBusy[SERIALNUM];

// zjistím, jestli sériovka zrovna běží
__IO uint8_t 	serialRunning[SERIALNUM];

// počítadlo konkrétního příchozího znaku konkrétní sériovky
// parametry jsou [číslo_bufferu][počet znaků, co v něm je]
uint8_t	serialRxCounter[SERIALNUM][2];

// inkrementuje se ve funkci Serial_ReceiveTransfer_Error v případě, že nastane nějaká hardwarová chyba na sběrnici
__IO uint32_t	serialErrorCounter[SERIALNUM];

// příchozí dvojité buffery
// tímto vyberu, jestli se u příslušné sériovky bude zapisovat do prvního, nebo druhého bufferu
uint8_t			serialRxBufferSelector[SERIALNUM];
// sem se ukládají všechna příchozí data [číslo_sériovky][2=dvojitý buffer][počet znaků, co se vleze do bufferu];
char 			serialRxBuffer[SERIALNUM][2][SERIALRXBUFFERSIZE];
// pole ukazatelů na příchozí buffer. Pokud chci např. zjistit, co přišlo z nulté sériovky, podívám se do serialRxBufferPtr[0] etc.
char			*serialRxBufferPtr[SERIALNUM];

// pole ukazatelů na velikost příchozích dat.
uint8_t			*serialRxLen[SERIALNUM];

// odchozí dvojité buffery
// TODO: implementovat!!!!!
// tímto vyberu, jestli se u příslušné sériovky bude odesílat z prvního, nebo druhého bufferu
uint8_t			serialTxBufferSelector[SERIALNUM];
// odsud se posílají všechna data [číslo_sériovky][2=dvojitý buffer][počet znaků, co se vleze do bufferu];
char 			serialTxBuffer[SERIALNUM][2][SERIALRXBUFFERSIZE];
// pole ukazatelů na odchozí buffer. Pokud chci např. něco odeslat z nulté sériovky, uložím to do do serialTxBufferPtr[0] etc.
char			*serialTxBufferPtr[SERIALNUM];

void Serial_Pins_Init(GPIO_TypeDef* GPIO_PortRx, GPIO_TypeDef* GPIO_PortTx, uint16_t GPIO_PinRx, uint16_t GPIO_PinTx, uint8_t AfRx, uint8_t AfTx){

	GPIO_InitTypeDef GPIO_InitStruct;

	Clock_EnablePort(GPIO_PortRx);
	Clock_EnablePort(GPIO_PortTx);

	// Common settings for Rx and Tx
	GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
	GPIO_InitStruct.Speed = GPIO_SPEED_HIGH;
	GPIO_InitStruct.Pull = GPIO_PULLUP;

	// Rx
	GPIO_InitStruct.Pin = GPIO_PinRx;
	GPIO_InitStruct.Alternate = AfRx;
	HAL_GPIO_Init(GPIO_PortRx, &GPIO_InitStruct);

	// Tx
	GPIO_InitStruct.Pin = GPIO_PinTx;
	GPIO_InitStruct.Alternate = AfTx;
	HAL_GPIO_Init(GPIO_PortTx, &GPIO_InitStruct);

}

// uživatel si huart buď vyplní externě, nebo pokud nic nevyplní, tak se použijou defaultní hodnoty
// todo: dodělat to pro všechny ostatní hodnoty krom instance a baudrate
Serial_StatusTypeDef Serial_Port_Init(UART_HandleTypeDef *huart, USART_TypeDef *instance, uint32_t baudrate){

	if(instance != 0){
		huart->Instance = instance;
	}

	if(baudrate != 0){
		huart->Init.BaudRate = baudrate;
	}

	if(serialPortsCounter>=SERIALNUM){
		return SERIAL_ERROR;
	}

	Clock_EnableUsart(huart);

	huart->Instance = instance;
	huart->Init.BaudRate = baudrate;
	huart->Init.WordLength = UART_WORDLENGTH_8B;
	huart->Init.StopBits = UART_STOPBITS_1;
	huart->Init.Parity = UART_PARITY_NONE;
	huart->Init.Mode = UART_MODE_TX_RX;
	huart->Init.HwFlowCtl = UART_HWCONTROL_NONE;
	huart->Init.OverSampling = UART_OVERSAMPLING_16;

	serialRxBufferSelector[serialPortsCounter] = 0;

	Serial_SetPortNumber(huart, serialPortsCounter);
	serialPortsCounter++;

	HAL_UART_Init(huart);

	if(HAL_UART_Receive_IT(huart, &serialCharacter, 1) != HAL_OK) {
		Serial_GeneralError(huart, 0);
	}

	return SERIAL_OK;

}

void Serial_SetInterrupt(IRQn_Type IRQn, uint32_t PreemptPriority, uint32_t SubPriority){
	HAL_NVIC_SetPriority(IRQn, PreemptPriority, SubPriority); // default 15, 15
	HAL_NVIC_EnableIRQ(IRQn);
}

Serial_StatusTypeDef Serial_SetPortNumber(UART_HandleTypeDef *huart, uint8_t number){

	#ifdef USART1
		if(huart->Instance == USART1){
			serialLUT[0] = number;
		}
	#endif

	#ifdef USART2
		if(huart->Instance == USART2){
			serialLUT[1] = number;
		}
	#endif

	#ifdef USART3
		if(huart->Instance == USART3){
			serialLUT[2] = number;
		}
	#endif

	#ifdef USART4
		if(huart->Instance == USART4){
			serialLUT[3] = number;
		}
	#endif

	#ifdef USART5
		if(huart->Instance == USART5){
			serialLUT[4] = number;
		}
	#endif

	#ifdef USART6
		if(huart->Instance == USART6){
			serialLUT[5] = number;
		}
	#endif

	#ifdef USART7
		if(huart->Instance == USART7){
			serialLUT[6] = number;
		}
	#endif

	#ifdef USART8
		if(huart->Instance == USART8){
			serialLUT[7] = number;
		}
	#endif

	#ifdef UART1
		if(huart->Instance == UART1){
			serialLUT[8] = number;
		}
	#endif

	#ifdef UART2
		if(huart->Instance == UART2){
			serialLUT[9] = number;
		}
	#endif

	#ifdef UART3
		if(huart->Instance == UART3){
			serialLUT[10] = number;
		}
	#endif

	#ifdef UART4
		if(huart->Instance == UART4){
			serialLUT[11] = number;
		}
	#endif

	#ifdef UART5
		if(huart->Instance == UART5){
			serialLUT[12] = number;
		}
	#endif

	#ifdef UART6
		if(huart->Instance == UART6){
			serialLUT[13] = number;
		}
	#endif

	#ifdef UART7
		if(huart->Instance == UART7){
			serialLUT[14] = number;
		}
	#endif

	#ifdef UART8
		if(huart->Instance == UART8){
			serialLUT[15] = number;
		}
	#endif

	// to samé pro všechny USARTy a UARTy, vždy se jenom inkrementuje index v serialLUT[]

	return SERIAL_OK;

}

Serial_StatusTypeDef Serial_GetPortNumber(UART_HandleTypeDef *huart, uint8_t *number){

	#ifdef USART1
		if(huart->Instance == USART1){
			*number = serialLUT[0];
		}
	#endif

	#ifdef USART2
		if(huart->Instance == USART2){
			*number = serialLUT[1];
		}
	#endif

	#ifdef USART3
		if(huart->Instance == USART3){
			*number = serialLUT[2];
		}
	#endif

	#ifdef USART4
		if(huart->Instance == USART4){
			*number = serialLUT[3];
		}
	#endif

	#ifdef USART5
		if(huart->Instance == USART5){
			*number = serialLUT[4];
		}
	#endif

	#ifdef USART6
		if(huart->Instance == USART6){
			*number = serialLUT[5];
		}
	#endif

	#ifdef USART7
		if(huart->Instance == USART7){
			*number = serialLUT[6];
		}
	#endif

	#ifdef USART8
		if(huart->Instance == USART8){
			*number = serialLUT[7];
		}
	#endif

	#ifdef UART1
		if(huart->Instance == UART1){
			*number = serialLUT[8];
		}
	#endif

	#ifdef UART2
		if(huart->Instance == UART2){
			*number = serialLUT[9];
		}
	#endif

	#ifdef UART3
		if(huart->Instance == UART3){
			*number = serialLUT[10];
		}
	#endif

	#ifdef UART4
		if(huart->Instance == UART4){
			*number = serialLUT[11];
		}
	#endif

	#ifdef UART5
		if(huart->Instance == UART5){
			*number = serialLUT[12];
		}
	#endif

	#ifdef UART6
		if(huart->Instance == UART6){
			*number = serialLUT[13];
		}
	#endif

	#ifdef UART7
		if(huart->Instance == UART7){
			*number = serialLUT[14];
		}
	#endif

	#ifdef UART8
		if(huart->Instance == UART8){
			*number = serialLUT[15];
		}
	#endif

	// to samé pro všechny USARTy a UARTy, vždy se jenom inkrementuje index v serialLUT[]

	return SERIAL_OK;
}

void Serial_HandleIncommingCharacter(UART_HandleTypeDef *huart){

	// sem se uloží číslo sériovky, se kterou se právě pracuje
	uint8_t serialIndex 			= 0;
	Serial_GetPortNumber(huart, &serialIndex);

	// tento pointer ukazuje na konkrétní buňku pole serialRxBufferSelector,
	// která odpovídá aktuální sériovce; buňka může nabývat hodnoty 1 nebo 2
	uint8_t serialRxBuffSlct = 0;

	// počítadlo aktuálního bufferu, se kterým se nyní pracuje
	uint8_t serialRxActCnt = 0;

	// vytáhne si aktuální číslo bufferu (0/1) co patří konkrétní sériovce, do které se teď zapisuje
	serialRxBuffSlct = serialRxBufferSelector[serialIndex];

	// vytáhne si aktuální počítadlo aktuálního bufferu na konkrétní sériovce, se kterým se teď pracuje
	serialRxActCnt = serialRxCounter[serialIndex][serialRxBuffSlct];

		if(serialRunning[serialIndex]){
			// TODO: tady to nastavím na SET, ale nikde to nezruším
			serialRxBusy[serialIndex] = SET;

			if(serialRxActCnt>=SERIALRXBUFFERSIZE){
				// buffer overflow, TODO: vyřešit nějak jinak, než zavoláním chyby
				Serial_GeneralError(huart, 0);
			}

			// přišel znak nového řádku
			if(serialCharacter==0x0A){

				// na konec RxBufferu se přidá ještě terminační znak
				serialRxBuffer[serialIndex][serialRxBuffSlct][serialRxActCnt] = '\0';

				// ukazatel na aktuální příchozí buffer (aby se zvenku neřešilo, jaký buffer je zrovna použit)
				serialRxBufferPtr[serialIndex] = serialRxBuffer[serialIndex][serialRxBuffSlct];

				// změnil se buffer selector, odteď zapisuju do nového bufferu
				serialRxBuffSlct=!serialRxBuffSlct;

				// hodnotu aktualizuje v serialIndexu
				serialRxBufferSelector[serialIndex] = serialRxBuffSlct;

				// vynuluje counter u zprávy, se kterou se nyní bude pracovat
				serialRxCounter[serialIndex][serialRxBuffSlct] = 0;

				// todo: přidat length do třetího parametru
				Serial_MessageReceived(huart, serialRxBufferPtr[serialIndex], serialRxActCnt);

			//TODO: něco udělat s CR
			} else if (serialCharacter==0x0D) {
				// ignore 0x0d == CR
			} else {
				serialRxBuffer[serialIndex][serialRxBuffSlct][serialRxActCnt]=serialCharacter;
				serialRxCounter[serialIndex][serialRxBuffSlct]++;
			}

		}

		// set to interrupt receive mode and wait for next character
		if(HAL_UART_Receive_IT(huart, &serialCharacter, 1) != HAL_OK) {
			Serial_GeneralError(huart, 0);
		}
}

void Serial_HandleOutcommingMessage(UART_HandleTypeDef *huart){

	uint8_t serialIndex = 0;

	Serial_GetPortNumber(huart, &serialIndex);
	serialTxBusy[serialIndex] = RESET;

	Serial_MessageSent(huart);
}

// je volán v interruptím souboru pod HAL_UART_ErrorCallback
void Serial_HandleMessageError(UART_HandleTypeDef *huart){

	uint8_t serialIndex = 0;
	Serial_GetPortNumber(huart, &serialIndex);

	if(serialErrorCounter[serialIndex]<UINT32_MAX){
		serialErrorCounter[serialIndex]++;
	}

	// TODO: toto by se mělo nějak ohlídat, jestli je to dobře
	serialTxBusy[serialIndex] = RESET;

	// při výskytu chyby se zařízení nezabije, ale přepne se zase do příjmu nového znaku
	HAL_UART_Receive_IT(huart, &serialCharacter, 1);

	Serial_MessageError(huart);
}

Serial_StatusTypeDef Serial_SendMessage(UART_HandleTypeDef *huart, char *msg, uint8_t len){

	uint8_t serialIndex = 0;
	Serial_GetPortNumber(huart, &serialIndex);

	if(serialTxBusy[serialIndex]!=SET){
		serialTxBusy[serialIndex] = SET;

		HAL_UART_Transmit_IT(huart, (uint8_t*)msg, len);

		return SERIAL_OK;

	} else {
		return SERIAL_BUSY;
	}
}

Serial_StatusTypeDef Serial_GetMessage(UART_HandleTypeDef *huart, char **msg, uint8_t *len){

	uint8_t serialIndex = 0;
	Serial_GetPortNumber(huart, &serialIndex);

	*msg = serialRxBufferPtr[serialIndex];

	return SERIAL_OK;
}

void Serial_Start(UART_HandleTypeDef *huart){

	uint8_t serialIndex = 0;
	Serial_GetPortNumber(huart, &serialIndex);

	serialRunning[serialIndex] = 1;
}

void Serial_Stop(UART_HandleTypeDef *huart){

	uint8_t serialIndex = 0;
	Serial_GetPortNumber(huart, &serialIndex);

	serialRunning[serialIndex] = 0;
}

Serial_StatusTypeDef Serial_State(UART_HandleTypeDef *huart){

	uint8_t serialIndex = 0;
	Serial_GetPortNumber(huart, &serialIndex);

	// TODO: ale co Rx?!
	if(serialTxBusy[serialIndex]==SET) {
		return SERIAL_BUSY;
	} else {
		return SERIAL_OK;
	}

	return SERIAL_OK;
}

void Serial_GetErrorCounter(UART_HandleTypeDef *huart, uint32_t *cnt){

	uint8_t serialIndex = 0;
	Serial_GetPortNumber(huart, &serialIndex);

	*cnt = serialErrorCounter[serialIndex];
}

void Serial_SetErrorCounter(UART_HandleTypeDef *huart, uint32_t cnt){

	uint8_t serialIndex = 0;
	Serial_GetPortNumber(huart, &serialIndex);

	serialErrorCounter[serialIndex] = cnt;
}

/**
  * @brief  This function is executed when new packet was received via U(S)ART.
  * @param  None
  * @retval None
  */
__weak void Serial_MessageReceived(UART_HandleTypeDef *huart, char *msg, uint8_t len){

}

/**
  * @brief  This function is executed when packet was sent via U(S)ART.
  * @param  None
  * @retval None
  */
__weak void Serial_MessageSent(UART_HandleTypeDef *huart){

}

/**
  * @brief  This function is executed when an message error occurs on U(S)ART.
  * @param  None
  * @retval None
  */
__weak void Serial_MessageError(UART_HandleTypeDef *huart){

}

/**
  * @brief  This function is executed in case of general error occurrence on U(S)ART module.
  * @param  None
  * @retval None
  */

__weak void Serial_GeneralError(UART_HandleTypeDef *huart, uint8_t code){

}
