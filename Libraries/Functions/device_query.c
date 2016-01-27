/**
  ******************************************************************************
  * File Name          : device_query.c
  * Author
  * Description        : 
  *
  * How to use this library?
  *
  ******************************************************************************/

#include "device_query.h"
#include "parse_packet.h"

extern uint32_t time_ms;

QueryTypeDef DeviceQuery(uint8_t itf, char *query, uint32_t address, uint32_t requestID, char *response, uint32_t* responseLen){

	char interfaceQuery[100];
	char interfaceResponse[100];
	uint32_t interfaceQueryLen = 0;
	uint32_t interfaceResponseLen = 0;

	// tato funkce si sama složí query dotaz, zeptá se interface na odpověď, rozparsuje a ověří si odpověď a vrátí konkrétní hodnoty

	// this variable must be incremented in systick
	time_ms = 0;

	// složí si dotaz
	sprintf(interfaceQuery, "%08X_%08X_%s\n", (unsigned int)address, (unsigned int)requestID, query);

	// zeptá se konkrétního rozhraní
	InterfaceQuery(itf, interfaceQuery, interfaceQueryLen, interfaceResponse, &interfaceResponseLen);

	// rozparsuje si odpověď
	if(ParsePacket(interfaceResponse, strlen(interfaceResponse), &address, &requestID, response, responseLen) == PACKET_OK){
		return RESPONSE_OK;
	}

	return RESPONSE_ERROR;

}

/*
tuhle funkci si uživatel vždy "přebije" a implementuje lokálně ve svém programu,
v závislosti na typu a počtu použitých rozhraní (interfaces)
*/
__weak uint8_t InterfaceQuery(uint8_t itf, char *query, uint32_t queryLen, char *response, uint32_t* responseLen){

	return 1;
}
