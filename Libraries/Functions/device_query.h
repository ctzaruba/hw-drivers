/**
  ******************************************************************************
  * File Name          : device_query.h
  * Description        : 
  ******************************************************************************/

#ifndef __DEVICE_QUERY_H
#define __DEVICE_QUERY_H

#ifdef __cplusplus
 extern "C" {
#endif

#include "stm32xxxx_hal.h"

#include <stdio.h>
#include <inttypes.h>
#include <stdlib.h>
#include <string.h>

#include <rs485.h>
#include <msg.h>
#include <parse_packet.h>
#include "list.h"

typedef enum
{
	RESPONSE_OK        = 0x00, // přišla odpověď a packet je validní
	RESPONSE_ERROR     = 0x01, // přišla odpověď, ale packet je invalidní
	RESPONSE_TIMEOUT   = 0x02, // nepřišla odpověď
} QueryTypeDef;

QueryTypeDef DeviceQuery(uint8_t itf, char *query, uint32_t address, uint32_t requestID, char *response, uint32_t* responseLen);

// tahle funkce se přebije lokálně v každé aplikaci
uint8_t InterfaceQuery(uint8_t itf, char *query, uint32_t queryLen, char *response, uint32_t* responseLen);

#ifdef __cplusplus
}
#endif

#endif /* __DEVICE_QUERY */
