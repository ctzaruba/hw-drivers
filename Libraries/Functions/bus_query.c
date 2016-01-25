/**
  ******************************************************************************
  * File Name          : bus_query.c
  * Author
  * Description        : 
  *
  * How to use this library?
  *
  ******************************************************************************/

#include "bus_query.h"

extern uint32_t time_ms;

BusQueryTypeDef BusQuery(UART_HandleTypeDef *huart, char *query, uint32_t address, uint32_t requestID, char *response, uint32_t req_timeout){


	return BUS_RESPONSE_OK;
}

