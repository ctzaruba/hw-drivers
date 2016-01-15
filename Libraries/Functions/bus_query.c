/**
  ******************************************************************************
  * File Name          : bus_query.c
  * Author
  * Description        : 
  *
  * How to use this library?
  *
  ******************************************************************************/

#include "stm32l1xx_hal.h"
#include "bus_query.h"

#include <stdio.h>
#include <inttypes.h>
#include <stdlib.h>
#include <string.h>

#include <rs485.h>
#include <msg.h>
#include <parse_packet.h>
#include "list.h"

extern uint32_t time_ms;

extern list_t serialIncommingList;
/*
extern list_t serialOutcommingList;
extern list_t usbIncommingList;
extern list_t usbOutcommingList;
*/

QueryTypeDef BusQuery(UART_HandleTypeDef *huart, char *query, uint32_t address, uint32_t requestID, char *response, uint32_t req_timeout){

	//uint8_t timeout = 0;
	char buffer[100]; // TODO: změnit veliksot bufferu, nejlépe přes #define
	//uint8_t tmpLen = 0;

	// this variable must be incremented in systick
	time_ms = 0;

	// počká, dokud není sběrnice volná a nasype to do ní
	while(RS485_State(huart)!=RS485_OK) {
		// pokud čekání překročí nějaký timeout (definovaný v ms), funkce se ukončí
		if (time_ms >= req_timeout) {
			return BUS_TIMEOUT;
		}
	}

	// TODO: víc výpočetně optimalizovat skládání požadavku
	// TODO: taky dodělat nějaké ověření požadavku (jestli string není moc dlouhý a tak)
	// poskládá požadavek a pošle do sběrnice
	sprintf(buffer, "%08X_%08X_%s\n", (unsigned int)address, (unsigned int)requestID, query);

	// TODO: tady by se taky mělo počítat nějaké CRC

	RS485_SendMessage(huart, buffer, strlen(buffer));

	time_ms = 0;
	// čeká se na odpověď a pokud do nějaké doby nepřijde, tak funkce vrátí RESPONSE TIMEOUT
	while (msgListGet(serialIncommingList, buffer, REMOVE_CRLF) == MSG_LIST_EMPTY) {
		if (time_ms >= req_timeout) {
			return RESPONSE_TIMEOUT;
		}
	}

	uint32_t addrRcvd = 0;
	uint32_t responseID = 0;
	char command[100];

	// odpověď je OK (requestID odpovídá zaslanému a adresa taktéž)
	if(ParsePacket(buffer, &addrRcvd, &responseID, (char*)command)==PACKET_OK){

		if((address==addrRcvd)&&(requestID==responseID)){
			strcpy(response, command);
		} else {
			return RESPONSE_ERROR;
		}

	// odpověď nění OK
	} else {
		return RESPONSE_ERROR;
	}


	return RESPONSE_OK;
}

