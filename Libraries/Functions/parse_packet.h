/**
  ******************************************************************************
  * File Name          : parse_packet.h
  * Description        : 
  ******************************************************************************/

#ifndef __PARSE_PACKET_H
#define __PARSE_PACKET_H

#ifdef __cplusplus
 extern "C" {
#endif

#include "stm32xxxx_hal.h"

#include <stdio.h>
#include <inttypes.h>
#include <stdlib.h>
#include <string.h>

typedef enum
{
	PACKET_OK       	  	= 0x00,
	PACKET_ADDR_ERROR    	= 0x01,
	PACKET_CRC_ERROR	    = 0x02,
	PACKET_INVALID_MSG	  = 0x03
} ProtocolTypeDef;

ProtocolTypeDef ParsePacket(char *msg, uint32_t msgLen, uint32_t *address, uint32_t *requestID, char *command, uint32_t* commandLen);

#ifdef __cplusplus
}
#endif

#endif /* __PARSE_PACKET */
