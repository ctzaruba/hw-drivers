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
#include "msg.h"
#include "main.h"

//extern uint32_t time_ms;

BusQueryTypeDef BusQuery(UART_HandleTypeDef *huart, char *query, uint32_t queryLen, char *response, uint32_t responseLen, uint32_t req_timeout){

	int32_t startTime = 0;

	//time_ms = 0;
	MsgList_StatusTypeDef status = MSG_LIST_ERROR;
	uint8_t validData = 0;
	uint32_t prectenoLen = 0;
	char precteno[100];

	startTime = (int32_t)HAL_GetTick();

    // počká, dokud není sběrnice volná a nasype to do ní
    while(RS485_State(huart)!=RS485_OK) {
        // pokud čekání překročí nějaký timeout (definovaný v ms), funkce se ukončí
        if (abs((int32_t)HAL_GetTick() - startTime) >= req_timeout) {
            return BUS_RESPONSE_BUSY;
        }
    }

    RS485_SendMessage(huart, query, queryLen);
    while(RS485_State(huart)!=RS485_OK);

	// sem se uloží číslo sériovky, se kterou se právě pracuje
	uint8_t serialIndex 			= 0;
	Serial_GetPortNumber(huart, &serialIndex);

	if(serialIndex==0){

		startTime = (int32_t)HAL_GetTick();
		while(1){

			// dokud má příchozí list nějakou délku, tak se vyčítá
			// je to proto, že když přijde víc odpovědí (i když by nemělo), veme se ta poslední
			if(msgListLengthItf(ITF_BUS1, DIR_IN)){

				status = msgListGetFromItf(ITF_BUS1, DIR_IN, precteno, &prectenoLen);
				if(status ==  MSG_LIST_OK){
					// pokud se aspoň jednou data načetly, tak jsou validní
					validData = 1;
				}

			// až už délku nemá, while cyklus se ukončí a v responsebuffer a responseLen
			// zůstanou poslední načtené data
			// jsou dvě možnosti, buď data nejsou žádné, nebo jsou platné, to se rozlišuje níže
			} else {
				if(validData){
					strcpy(response, precteno);
					response[prectenoLen] = 0x00;
					responseLen = prectenoLen;
					return BUS_RESPONSE_OK;
				}
			}

	        // pokud čekání na odpověď překročí nějaký timeout (definovaný v ms), funkce se ukončí
	        if (abs((int32_t)HAL_GetTick() - startTime) >= req_timeout) {
	            return BUS_RESPONSE_BUSY;
	        }
		}

	} else if (serialIndex==1){

		startTime = (int32_t)HAL_GetTick();
		while(1){

			// dokud má příchozí list nějakou délku, tak se vyčítá
			// je to proto, že když přijde víc odpovědí (i když by nemělo), veme se ta poslední
			if(msgListLengthItf(ITF_BUS2, DIR_IN)){

				status = msgListGetFromItf(ITF_BUS2, DIR_IN, precteno, &prectenoLen);
				if(status ==  MSG_LIST_OK){
					// pokud se aspoň jednou data načetly, tak jsou validní
					validData = 1;
				}

			// až už délku nemá, while cyklus se ukončí a v responsebuffer a responseLen
			// zůstanou poslední načtené data
			// jsou dvě možnosti, buď data nejsou žádné, nebo jsou platné, to se rozlišuje níže
			} else {
				if(validData){
					strcpy(response, precteno);
					response[prectenoLen] = 0x00;
					responseLen = prectenoLen;
					return BUS_RESPONSE_OK;
				}
			}

	        // pokud čekání na odpověď překročí nějaký timeout (definovaný v ms), funkce se ukončí
	        if (abs((int32_t)HAL_GetTick() - startTime) >= req_timeout) {
	            return BUS_RESPONSE_BUSY;
	        }
		}

	}

	return BUS_RESPONSE_ERROR;
}

