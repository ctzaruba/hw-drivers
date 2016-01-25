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

extern uint32_t time_ms;

QueryTypeDef DeviceQuery(uint8_t itf, char *query, uint32_t address, uint32_t requestID, char *response, uint32_t req_timeout){

	char interfaceQuery[100];
	char interfaceResponse[100];
	uint32_t interfaceQueryLen = 0;
	uint32_t interfaceResponseLen = 0;

	// tato funkce si sama složí query dotaz, zeptá se interface na odpověď, rozparsuje a ověří si odpověď a vrátí konkrétní hodnoty

	// this variable must be incremented in systick
	time_ms = 0;

	// TODO: víc výpočetně optimalizovat skládání požadavku
	// TODO: taky dodělat nějaké ověření požadavku (jestli string není moc dlouhý a tak)
	// poskládá požadavek a pošle do sběrnice
	sprintf(interfaceQuery, "%08X_%08X_%s\n", (unsigned int)address, (unsigned int)requestID, query);

	// TODO: tady by se taky mělo počítat nějaké CRC

	InterfaceQuery(itf, interfaceQuery, interfaceQueryLen, interfaceResponse, interfaceResponseLen);

}

/*
tuhle funkci si uživatel vždy "přebije" a implementuje lokálně ve svém programu,
v závislosti na typu a počtu použitých rozhraní (interfaces)
*/
__weak InterfaceQuery(uint8_t itf, char *query, uint32_t queryLen, char *response, uint32_t responseLen){

}
