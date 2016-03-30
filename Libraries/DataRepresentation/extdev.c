/**
  ******************************************************************************
  * File Name          : dev.h
  * Author
  * Description        : This file handles message storing
  *
  * How to use this library?
  *
  ******************************************************************************/


#include "extdev.h"

LIST(extDevList);

void External_DevListInit(void){
	list_init(extDevList);
}

ExtDevList_TypeDef External_DevListAddDev(struct node_extdev_struct	device){
	struct node_extdev_struct		*tmpDev;

	// zkontroluje, jestli už náhodou v seznamu takové zařízení není
	for(tmpDev = list_head(extDevList);
		tmpDev!=NULL;
		tmpDev = list_item_next(tmpDev)){

		if(tmpDev->address == device.address){
			return EXTDEV_LIST_EXIST;
		}
	}
	// zkontroluje, jestli už náhodou v seznamu takové zařízení není
	if(device.address== EXTDEV_LIST_EXIST){
		return EXTDEV_LIST_EXIST;
	}


	// alokuje v paměti místo pro uzel
	tmpDev= (struct node_extdev_struct *)malloc(sizeof(struct node_extdev_struct));
	// pokud se nepodaří alokovat místo, funkce vrátí chybu
	if(tmpDev == NULL) return EXTDEV_LIST_ERROR;

	// zkopíruje data ze struktury v parametru do nově alokovaného místa
	memcpy(tmpDev, &device, sizeof(struct node_extdev_struct));

	// přidá do spojového seznamu
	list_add(extDevList, tmpDev);

	return EXTDEV_LIST_OK;
}


// Zkontroluje, jestli zarizeni s danou adresou v seznamu je, nebo neni
// Parametrem je cislo.
ExtDevList_TypeDef External_DevListIsInListInt(uint32_t ulAddress){
	struct node_extdev_struct		*tmpDev;

	// zkontroluje, jestli už v seznamu takové zařízení není
	for(tmpDev = list_head(extDevList);
		tmpDev!=NULL;
		tmpDev = list_item_next(tmpDev)){

		if(tmpDev->address == ulAddress){
			return EXTDEV_LIST_EXIST;
		}
	}
	return EXTDEV_LIST_MISSING;
}



// Zkontroluje, jestli zarizeni s danou adresou v seznamu je, nebo neni
// parametrem je string.
ExtDevList_TypeDef External_DevListIsInList(uint8_t* pucAddress){
	uint32_t ulAdd;

	if(pucAddress == NULL){
		return EXTDEV_LIST_MISSING;
	}
	// Nactu adresu jako cislo
	sscanf(pucAddress, "%d", &ulAdd);
	return External_DevListIsInListInt(ulAdd);
}



ExtDevList_TypeDef	External_DevListChangeDev(struct node_extdev_struct *device, uint32_t cnt){
	struct node_extdev_struct		*tmpDev;
	uint32_t tmpCnt = 0;

	// zkontroluje, jestli už náhodou v seznamu takové zařízení není
	for(tmpDev = list_head(extDevList);
		tmpDev!=NULL;
		tmpDev = list_item_next(tmpDev)){

		if(tmpCnt == cnt){
			memcpy(tmpDev, device, sizeof(struct node_extdev_struct));
			return EXTDEV_LIST_OK;
		}

		tmpCnt++;

	}

	return EXTDEV_LIST_ERROR;
}

ExtDevList_TypeDef External_DevListGetDev(struct node_extdev_struct	*device, uint32_t cnt){

	struct node_extdev_struct		*tmpDev;
	uint8_t i;

	tmpDev = list_head(extDevList);

	for(i=0; i<cnt; i++) {
		tmpDev = list_item_next(tmpDev);
	}

	memcpy(device, tmpDev, sizeof(struct node_extdev_struct));

	return EXTDEV_LIST_OK;
}

uint32_t External_DevListLength(){

	return list_length(extDevList);

}
