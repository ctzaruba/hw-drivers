/**
  ******************************************************************************
  * File Name          : wireless_query.h
  * Description        : 
  ******************************************************************************/

#ifndef __BUS_QUERY_H
#define __BUS_QUERY_H

#ifdef __cplusplus
 extern "C" {
#endif

typedef enum
{
	WIRELESS_RESPONSE_OK       	  	= 0x00,
	WIRELESS_RESPONSE_ERROR       	= 0x01,
	WIRELESS_RESPONSE_TIMEOUT	    = 0x02,
	WIRELESS_TIMEOUT     				= 0x03
} WirelessQueryTypeDef;

WirelessQueryTypeDef WirelessQuery(char *query, uint32_t address, uint32_t requestID, char *response, uint32_t req_timeout);

#ifdef __cplusplus
}
#endif

#endif /* __WIRELESS_QUERY */
