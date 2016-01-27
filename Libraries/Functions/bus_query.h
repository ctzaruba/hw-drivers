/**
  ******************************************************************************
  * File Name          : bus_query.h
  * Description        : 
  ******************************************************************************/

#ifndef __BUS_QUERY_H
#define __BUS_QUERY_H

#ifdef __cplusplus
 extern "C" {
#endif

#include "stm32xxxx_hal.h"

 /*
#include <stdio.h>
#include <inttypes.h>
#include <stdlib.h>
#include <string.h>

#include <rs485.h>
#include <msg.h>
#include <parse_packet.h>
#include "list.h"
*/

typedef enum
{
	BUS_RESPONSE_OK       	  	= 0x00,
	BUS_RESPONSE_ERROR       	= 0x01,
	BUS_RESPONSE_TIMEOUT	    = 0x02,
	BUS_RESPONSE_BUSY			= 0x03
} BusQueryTypeDef;

BusQueryTypeDef BusQuery(UART_HandleTypeDef *huart, char *query, uint32_t queryLen, char *response, uint32_t responseLen, uint32_t req_timeout);

#ifdef __cplusplus
}
#endif

#endif /* __BUS_QUERY */
