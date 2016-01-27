/**
  ******************************************************************************
  * File Name          : wireless_query.h
  * Description        : 
  ******************************************************************************/

#ifndef __WIRELESS_QUERY_H
#define __WIRELESS_QUERY_H

#ifdef __cplusplus
 extern "C" {
#endif

#include "stm32xxxx_hal.h"

typedef enum
{
	WIRELESS_RESPONSE_OK		= 0x00,
	WIRELESS_RESPONSE_ERROR		= 0x01,
	WIRELESS_RESPONSE_TIMEOUT	= 0x02,
	WIRELESS_RESPONSE_BUSY	    = 0x03
} WirelessQueryTypeDef;

WirelessQueryTypeDef WirelessQuery(SPI_HandleTypeDef *hspi, char *query, uint32_t queryLen, char *response, uint32_t* responseLen, uint32_t req_timeout);

#ifdef __cplusplus
}
#endif

#endif /* __WIRELESS_QUERY */
