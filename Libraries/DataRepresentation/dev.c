/**
  ******************************************************************************
  * File Name          : dev.h
  * Author
  * Description        : This file handles message storing
  *
  * How to use this library?
  *
  ******************************************************************************/


#include "dev.h"


//extern RS485_HandleTypeDef sbernice;

LIST(deviceList);

void devListInit(void){
	// inicializace spojov�ch seznam� pro p��choz� a odchoz� zpr�vy z USB a s�riovky
	list_init(deviceList);
}

DevList_StatusTypeDef devListAdd(uint32_t address){
	struct node_dev_struct		*tmpDev;

	// alokuje v pam�ti m�sto pro uzel
	tmpDev= (struct node_dev_struct *)malloc(sizeof(struct node_dev_struct));

	tmpDev->address 	= address;
	tmpDev->state 		= 0;
	tmpDev->type 		= 0;
	tmpDev->status		= DEVICE_OK;
	tmpDev->timeoutCnt	= 0;

	list_add(deviceList, tmpDev);

	return DEV_LIST_OK;
}

DevList_StatusTypeDef devListGetConnection(uint32_t address, uint32_t *connection){

	struct node_dev_struct		*tmpDev;

	for(tmpDev = list_head(deviceList);
		tmpDev != NULL;
		tmpDev = list_item_next(tmpDev)) {

		if(tmpDev->address == address){
			*connection = tmpDev->connection;
		}

	}

	return DEV_LIST_OK;
}

DevList_StatusTypeDef devListSetConnection(uint32_t address, uint32_t connection){

	struct node_dev_struct		*tmpDev;

	for(tmpDev = list_head(deviceList);
		tmpDev != NULL;
		tmpDev = list_item_next(tmpDev)) {

		if(tmpDev->address == address){
			tmpDev->connection = connection;
		}
	}

	return DEV_LIST_OK;
}

DevList_StatusTypeDef devListGetConfig(uint32_t address, uint32_t *config){

	struct node_dev_struct		*tmpDev;

	for(tmpDev = list_head(deviceList);
		tmpDev != NULL;
		tmpDev = list_item_next(tmpDev)) {

		if(tmpDev->address == address){
			*config = tmpDev->config;
		}

	}

	return DEV_LIST_OK;
}

DevList_StatusTypeDef devListSetConfig(uint32_t address, uint32_t config){

	struct node_dev_struct		*tmpDev;

	for(tmpDev = list_head(deviceList);
		tmpDev != NULL;
		tmpDev = list_item_next(tmpDev)) {

		if(tmpDev->address == address){
			tmpDev->config = config;
		}

	}

	return DEV_LIST_OK;
}

DevList_StatusTypeDef devListGetState(uint32_t address, uint32_t *state){

	struct node_dev_struct		*tmpDev;

	for(tmpDev = list_head(deviceList);
		tmpDev != NULL;
		tmpDev = list_item_next(tmpDev)) {

		if(tmpDev->address == address){
			*state = tmpDev->state;
		}

	}

	return DEV_LIST_OK;
}

DevList_StatusTypeDef devListSetState(uint32_t address, uint32_t state){

	struct node_dev_struct		*tmpDev;

	for(tmpDev = list_head(deviceList);
		tmpDev != NULL;
		tmpDev = list_item_next(tmpDev)) {

		if(tmpDev->address == address){
			tmpDev->state = state;
		}

	}

	return DEV_LIST_OK;
}

DevList_StatusTypeDef devListGetType(uint32_t address, uint32_t *type){

	struct node_dev_struct		*tmpDev;

	for(tmpDev = list_head(deviceList);
		tmpDev != NULL;
		tmpDev = list_item_next(tmpDev)) {

		if(tmpDev->address == address){
			*type = tmpDev->type;
		}

	}

	return DEV_LIST_OK;
}

DevList_StatusTypeDef devListSetType(uint32_t address, uint32_t type){

	struct node_dev_struct		*tmpDev;

	for(tmpDev = list_head(deviceList);
		tmpDev != NULL;
		tmpDev = list_item_next(tmpDev)) {

		if(tmpDev->address == address){
			tmpDev->type = type;
		}

	}

	return DEV_LIST_OK;
}

DevList_StatusTypeDef devListGetStatus(uint32_t address, Device_StatusTypeDef *status){

	struct node_dev_struct		*tmpDev;

	for(tmpDev = list_head(deviceList);
		tmpDev != NULL;
		tmpDev = list_item_next(tmpDev)) {

		if(tmpDev->address == address){
			*status = tmpDev->status;
		}

	}

	return DEV_LIST_OK;
}

DevList_StatusTypeDef devListSetStatus(uint32_t address, Device_StatusTypeDef status){

	struct node_dev_struct		*tmpDev;

	for(tmpDev = list_head(deviceList);
		tmpDev != NULL;
		tmpDev = list_item_next(tmpDev)) {

		if(tmpDev->address == address){
			tmpDev->status = status;
		}

	}

	return DEV_LIST_OK;
}

/*
DevList_StatusTypeDef devListGetTimeoutCnt(uint32_t address, uint32_t *timeoutCnt);
DevList_StatusTypeDef devListIncrementTimeoutCnt(uint32_t address);
DevList_StatusTypeDef devListSetTimeoutCnt(uint32_t address, uint32_t timeoutCnt);
*/

DevList_StatusTypeDef devListGetTimeoutCnt(uint32_t address, uint32_t *timeoutCnt){

	struct node_dev_struct		*tmpDev;

	for(tmpDev = list_head(deviceList);
		tmpDev != NULL;
		tmpDev = list_item_next(tmpDev)) {

		if(tmpDev->address == address){
			*timeoutCnt = tmpDev->timeoutCnt;
		}

	}

	return DEV_LIST_OK;
}

DevList_StatusTypeDef devListIncrementTimeoutCnt(uint32_t address){

	struct node_dev_struct		*tmpDev;

	for(tmpDev = list_head(deviceList);
		tmpDev != NULL;
		tmpDev = list_item_next(tmpDev)) {

		if(tmpDev->address == address){
			tmpDev->timeoutCnt++;
		}

	}

	return DEV_LIST_OK;
}

DevList_StatusTypeDef devListSetTimeoutCnt(uint32_t address, uint32_t timeoutCnt){

	struct node_dev_struct		*tmpDev;

	for(tmpDev = list_head(deviceList);
		tmpDev != NULL;
		tmpDev = list_item_next(tmpDev)) {

		if(tmpDev->address == address){
			tmpDev->timeoutCnt = timeoutCnt;
		}

	}

	return DEV_LIST_OK;
}


DevList_StatusTypeDef devListGetDev(uint8_t cnt, uint32_t *address){

	struct node_dev_struct		*tmpDev;
	uint8_t i;

	tmpDev = list_head(deviceList);

	for(i=0; i<cnt; i++) {
		tmpDev = list_item_next(tmpDev);
	}

	*address = tmpDev->address;

	return DEV_LIST_OK;
}

uint8_t devListLength(){

	return list_length(deviceList);

}
