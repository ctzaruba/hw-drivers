/**
  ******************************************************************************
  * File Name          : bus_query.c
  * Author
  * Description        : 
  *
  * How to use this library?
  *
  ******************************************************************************/

#include "bus_query.h"
#include "msg.h"
#include "main.h"

extern uint32_t time_ms;

BusQueryTypeDef BusQuery(UART_HandleTypeDef *huart, char *query, uint32_t queryLen, char *response, uint32_t responseLen, uint32_t req_timeout){

    // počká, dokud není sběrnice volná a nasype to do ní
    while(RS485_State(huart)!=RS485_OK) {
        // pokud čekání překročí nějaký timeout (definovaný v ms), funkce se ukončí
        if (time_ms >= req_timeout) {
            return BUS_RESPONSE_BUSY;
        }
    }

    RS485_SendMessage(huart, query, strlen(queryLen));

	// sem se uloží číslo sériovky, se kterou se právě pracuje
	uint8_t serialIndex 			= 0;
	Serial_GetPortNumber(huart, &serialIndex);

	if(serialIndex==0){

	    while (msgListGetFromItf(ITF_SERIAL0, DIR_IN, response, &responseLen) == MSG_LIST_EMPTY) {
	        if (time_ms >= req_timeout) {
	            return BUS_RESPONSE_TIMEOUT;
	        }
	    }

	} else if (serialIndex==1){

	    while (msgListGetFromItf(ITF_SERIAL1, DIR_IN, response, &responseLen) == MSG_LIST_EMPTY) {
	        if (time_ms >= req_timeout) {
	            return BUS_RESPONSE_TIMEOUT;
	        }
	    }

	}

	return BUS_RESPONSE_OK;
}

