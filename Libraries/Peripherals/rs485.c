/**
  ******************************************************************************
  * File Name          : rs485.c
  * Author
  * Description        : This file handles RS485
  *
  * How to use this library?
  *
  ******************************************************************************/
    
#include "rs485.h"

// pole pointerů na příchozí a odchozí buffery se zprávama
// zbytek je už vyřešeno v nižší vrstvě serial.c
// todo: asi by se to mělo implementovat
char			*rs485RxBufferPtr[SERIALNUM];
char			*rs485RxBufferPtr[SERIALNUM];

GPIO_TypeDef	*serialDirPort[SERIALNUM];
uint16_t 		serialDirPin[SERIALNUM];

void RS485_Pins_Init(UART_HandleTypeDef *huart, GPIO_TypeDef* GPIO_PortDir, uint16_t GPIO_PinDir){
	GPIO_InitTypeDef GPIO_InitStruct;

	uint8_t busIndex;
	Serial_GetPortNumber(huart, &busIndex);

	serialDirPort[busIndex]	= GPIO_PortDir;
	serialDirPin[busIndex]	= GPIO_PinDir;

	Clock_EnablePort(GPIO_PortDir);

	// inicializuje DIR pin a nastaví do nuly (příjem)
	GPIO_InitStruct.Pin = GPIO_PinDir;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	GPIO_InitStruct.Speed = GPIO_SPEED_HIGH;
	HAL_GPIO_Init(GPIO_PortDir, &GPIO_InitStruct);

	HAL_GPIO_WritePin(GPIO_PortDir, GPIO_PinDir, GPIO_PIN_RESET);

}

/*
void RS485_HandleIncommingMessage(UART_HandleTypeDef *huart){

	//Serial_GetMessage();
	//RS485_MessageReceived(huart);

}
*/

// v interruptím souboru se zavolá v  HAL_UART_TxCpltCallback funkce Serial_HandleOutcommingMessage a v té se zavolá následující
void RS485_HandleOutcommingMessage(UART_HandleTypeDef *huart){

	uint8_t busIndex;
	Serial_GetPortNumber(huart, &busIndex);

	HAL_GPIO_WritePin(serialDirPort[busIndex], serialDirPin[busIndex], GPIO_PIN_RESET);

	RS485_MessageSent(huart);
}

void RS485_HandleMessageError(UART_HandleTypeDef *huart){

	//serialState==SERIAL_BUSY
	uint8_t busIndex = 0;
	Serial_GetPortNumber(huart, &busIndex);
	HAL_GPIO_WritePin(serialDirPort[busIndex], serialDirPin[busIndex], GPIO_PIN_RESET);

}

RS485_StatusTypeDef RS485_SendMessage(UART_HandleTypeDef *huart, char *msg, uint32_t len){

	Serial_StatusTypeDef serialState = 0;
	uint8_t busIndex = 0;

	Serial_GetPortNumber(huart, &busIndex);

	HAL_GPIO_WritePin(serialDirPort[busIndex], serialDirPin[busIndex], GPIO_PIN_SET);

	serialState = Serial_State(huart);

	if(serialState==SERIAL_BUSY){

		return RS485_BUSY;

	} else if(serialState==SERIAL_ERROR){

		return RS485_ERROR;

	} else if(serialState==SERIAL_OK){

		Serial_SendMessage(huart, msg, len);

		return RS485_OK;
	}

	return RS485_ERROR;
}

RS485_StatusTypeDef RS485_GetMessage(UART_HandleTypeDef *huart, char* msg, uint32_t len){


	return RS485_OK;
}

void RS485_Start(UART_HandleTypeDef *huart){
	Serial_Start(huart);
}

void RS485_Stop(UART_HandleTypeDef *huart){
	Serial_Stop(huart);
}

RS485_StatusTypeDef RS485_State(UART_HandleTypeDef *huart){
	Serial_StatusTypeDef serialState;

	serialState = Serial_State(huart);

	if(serialState == SERIAL_ERROR){
		return RS485_ERROR;
	} else if (serialState == SERIAL_BUSY){
		return RS485_BUSY;
	} else if (serialState == SERIAL_OK){
		return RS485_OK;
	}

	return RS485_ERROR;
}

void RS485_GetErrorCounter(UART_HandleTypeDef *huart, uint32_t *cnt){
	// TODO: dodělat
}

void RS485_SetErrorCounter(UART_HandleTypeDef *huart, uint32_t cnt){
	// TODO: dodělat
}

/**
  * @brief  This function is executed when new packet was received via RS485.
  * @param  None
  * @retval None
  */
__weak void RS485_MessageReceived(UART_HandleTypeDef *huart, char *msg, uint32_t len){

}

/**
  * @brief  This function is executed when packet was sent via RS485.
  * @param  None
  * @retval None
  */
__weak void RS485_MessageSent(UART_HandleTypeDef *huart){

}

/**
  * @brief  This function is executed when an error occurs on RS485.
  * @param  None
  * @retval None
  */
__weak void RS485_MessageError(UART_HandleTypeDef *huart){

}

void RS485_GeneralError(UART_HandleTypeDef *huart, uint8_t code){

}
