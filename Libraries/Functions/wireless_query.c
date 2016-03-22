/**
  ******************************************************************************
  * File Name          : wireless_query.c
  * Author
  * Description        : 
  *
  * How to use this library?
  *
  ******************************************************************************/

#include "wireless_query.h"
#include "nrf905.h"
#include "msg.h"
#include "main.h"

//extern uint32_t time_ms;

WirelessQueryTypeDef WirelessQuery(SPI_HandleTypeDef *hspi, char *query, uint32_t queryLen, char *response, uint32_t* responseLen, uint32_t req_timeout){

	MsgList_StatusTypeDef status = MSG_LIST_ERROR;
	int32_t startTime = 0;
	uint8_t validData = 0;
	uint32_t prectenoLen = 0;
	char precteno[100];

	startTime = (int32_t)HAL_GetTick();

	// todo: tu bude podmínka, že pokud je wireless už v tx, tak se do něho znovu nepřepne
	NRF905_SetTx(hspi);
	NRF905_TxPacket(hspi, (uint8_t*)query, strlen(query));
	NRF905_SetRx(hspi);

	startTime = (int32_t)HAL_GetTick();
	while(1){

		// dokud má příchozí list nějakou délku, tak se vyčítá
		// je to proto, že když přijde víc odpovědí (i když by nemělo), veme se ta poslední
		if(msgListLengthItf(ITF_WRLS0, DIR_IN)){

			status = msgListGetFromItf(ITF_WRLS0, DIR_IN, precteno, &prectenoLen);
			if(status ==  MSG_LIST_OK){
				// pokud se aspoň jednou data načetly, tak jsou validní
				validData = 1;
			}

		// až už délku nemá, while cyklus se ukončí a v responsebuffer a responseLen
		// zůstanou poslední načtené data
		// jsou dvě možnosti, buď data nejsou žádné, nebo jsou platné, to se rozlišuje níže
		} else {
			if(validData){
				strcpy(response, precteno);
				response[prectenoLen] = 0x00;
				responseLen = prectenoLen;
				return WIRELESS_RESPONSE_OK;
			}
		}

        // pokud čekání na odpověď překročí nějaký timeout (definovaný v ms), funkce se ukončí
        if (abs((int32_t)HAL_GetTick() - startTime) >= req_timeout) {
            return WIRELESS_RESPONSE_BUSY;
        }
	}

	/*
	while (msgListGetFromItf(ITF_WRLS0, DIR_IN, response, responseLen) == MSG_LIST_EMPTY) {
		if (abs((int32_t)HAL_GetTick() - startTime) >= req_timeout) {
			return WIRELESS_RESPONSE_TIMEOUT;
		}
	}
	*/

	return WIRELESS_RESPONSE_ERROR;

}

