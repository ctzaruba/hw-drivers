/**
  ******************************************************************************
  * File Name          : parse_packet.c
  * Author
  * Description        : 
  *
  * How to use this library?
  *
  ******************************************************************************/

//#include "msg.h" // TODO: oddělat potom
#include "parse_packet.h"

ProtocolTypeDef ParsePacket(
		char *msg,
		uint32_t msgLen,
		uint32_t *address,
		uint32_t *requestID,
		char *command,
		uint32_t* commandLen
){
	char buffer[100];

	//uint8_t msgLen=0;
	uint8_t i=0;

	if(msg[8]!='_')		return PACKET_INVALID_MSG;
	if(msg[17]!='_')	return PACKET_INVALID_MSG;

	// takes first 8 characters, which should be address
	strncpy(buffer, msg, 8);
	buffer[8] = 0x00; // bez toho se to může sesypat, viz manuál k strncpy
	*address = strtoul(buffer, 0, 16);

	// retrieves requestID from msg
	strncpy(buffer, (msg+9), 8);
	buffer[8] = 0x00; // bez toho se to může sesypat, viz manuál k strncpy
	*requestID = strtoul(buffer, 0, 16);

	// vypočítá délku zprávy a usekne CR a/nebo LF nakonci
	//msgLen = strlen(msg);

	// todo: není třeba prohledávat v cyklu, ale podívám se jenom na poslední a předposlední znak, jestli nejsou CR/LF
	for(i=18; i<msgLen; i++){

		if((msg[i]==0x0A) || (msg[i]==0x0D) || (msg[i]==0x00)) {
			msgLen=i;
			break;

		} else {
			command[i-18] = msg[i];
		}

	}

	*commandLen = msgLen-18;
	command[msgLen-18]=0x00;

	return PACKET_OK;
}
