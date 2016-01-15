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

typedef enum
{
	RESPONSE_OK       	  	= 0x00,
	RESPONSE_ERROR       	= 0x01,
	RESPONSE_TIMEOUT	    = 0x02,
	BUS_TIMEOUT				= 0x03
} QueryTypeDef;

QueryTypeDef BusQuery(UART_HandleTypeDef *huart, char *query, uint32_t address, uint32_t requestID, char *response, uint32_t req_timeout);

#ifdef __cplusplus
}
#endif

#endif /* __BUS_QUERY */
