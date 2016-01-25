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

extern uint32_t time_ms;

WirelessQueryTypeDef WirelessQuery(SPI_HandleTypeDef *hspi, char *query, uint32_t queryLen, char *response, uint32_t responseLen, uint32_t req_timeout){

	/*
	// todo: tu bude podmínka, že pokud je wireless už v tx, tak se do něho znovu nepřepne
	NRF905_SetTx();
	NRF905_TxPacket((uint8_t*)buffer);
	NRF905_SetRx();

	time_ms = 0;
*/

	return WIRELESS_RESPONSE_OK;

}

