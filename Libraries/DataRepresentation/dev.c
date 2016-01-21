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

LIST(deviceList);

void devListInit(void){
	list_init(deviceList);
}

DevList_StatusTypeDef devListAddDev(struct node_dev_struct	device){
	struct node_dev_struct		*tmpDev;

	// zkontroluje, jestli už náhodou v seznamu takové zařízení není
	for(tmpDev = list_head(deviceList);
		tmpDev!=NULL;
		tmpDev = list_item_next(tmpDev)){

		if(tmpDev->address == device.address){
			return DEV_LIST_EXIST;
		}
	}

	// alokuje v paměti místo pro uzel
	tmpDev= (struct node_dev_struct *)malloc(sizeof(struct node_dev_struct));
	// pokud se nepodaří alokovat místo, funkce vrátí chybu
	if(tmpDev == NULL) return DEV_LIST_ERROR;

	// zkopíruje data ze struktury v parametru do nově alokovaného místa
	memcpy(tmpDev, &device, sizeof(struct node_dev_struct));

	// přidá do spojového seznamu
	list_add(deviceList, tmpDev);

	return DEV_LIST_OK;
}

DevList_StatusTypeDef devListGetDev(struct node_dev_struct	*device, uint32_t cnt){

	struct node_dev_struct		*tmpDev;
	uint8_t i;

	tmpDev = list_head(deviceList);

	for(i=0; i<cnt; i++) {
		tmpDev = list_item_next(tmpDev);
	}

	memcpy(device, tmpDev, sizeof(struct node_dev_struct));

	return DEV_LIST_OK;
}

uint8_t devListLength(){

	return list_length(deviceList);

}
