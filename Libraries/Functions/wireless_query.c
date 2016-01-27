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

extern uint32_t time_ms;

WirelessQueryTypeDef WirelessQuery(SPI_HandleTypeDef *hspi, char *query, uint32_t queryLen, char *response, uint32_t* responseLen, uint32_t req_timeout){

	// todo: tu bude podmínka, že pokud je wireless už v tx, tak se do něho znovu nepřepne
	NRF905_SetTx();
	NRF905_TxPacket((uint8_t*)query);
	NRF905_SetRx();

	time_ms = 0;

	while (msgListGetFromItf(ITF_WRLS0, DIR_IN, response, responseLen) == MSG_LIST_EMPTY) {
		if (time_ms >= req_timeout) {
			return WIRELESS_RESPONSE_TIMEOUT;
		}
	}

	return WIRELESS_RESPONSE_OK;

}

