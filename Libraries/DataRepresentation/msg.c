/**
  ******************************************************************************
  * File Name          : msg.h
  * Author
  * Description        : This file handles message storing
  *
  * How to use this library?
  *
  ******************************************************************************/

#include "msg.h"
//#include "lite_leds.h"

LIST(msgList);

uint32_t list_size = 0;

MsgList_StatusTypeDef msgListInit(){

	// TODO: přidat parametr, kterým by se dala nastavit maximální velikost listu
	list_init(msgList);

	return MSG_LIST_OK;
}

MsgList_StatusTypeDef msgListAdd(uint8_t itfNum, char* msg, uint32_t len){
	char 						*msgBufferPtr;
	struct node_msg_struct		*tmpMsgPtr;

	// alokuje v paměti místo pro uzel
	tmpMsgPtr= (struct node_msg_struct *)malloc(sizeof(struct node_msg_struct));
	// alokace uzlu se nepodařila
	if (tmpMsgPtr==NULL) 		return MSG_LIST_ERROR;

	// alokuje v paměti místo pro samotnou zprávu (+ terminační znak)
	// zprávu je nutné při vyprázdňování z paměti zase dealokovat!!!
	msgBufferPtr = malloc(len+1); // +1 pro terminační znak

	// alokace samotné zprávy se nepodařila
	if (msgBufferPtr==NULL) return MSG_LIST_ERROR;

	// zpráva se zkopíruje do nově alokovaného místa
	strcpy(msgBufferPtr, msg);

	// terminační znak, pokud se předchozí příkaz přepíše na strncpy
	// todo: nešlo by to přepsat nějak pěkně?
	*(__IO uint32_t *)(msgBufferPtr+len) = 0x00;

	tmpMsgPtr->msg 		= msgBufferPtr;
	tmpMsgPtr->itfNum	= itfNum;
	tmpMsgPtr->len		= len;

	// přidá na konec
	list_add(msgList, tmpMsgPtr);

	return MSG_LIST_OK;

}

// vyndá ze začátku
MsgList_StatusTypeDef msgListGet(uint8_t *itfNum, char *msg, uint32_t *len){

	struct node_msg_struct		*tmpMsg = 0;

	if(list_length(msgList)==0){
		return MSG_LIST_EMPTY;
	}

	// vyndá první prvek z listu
	tmpMsg = list_pop(msgList);

	*itfNum	= tmpMsg->itfNum;
	*len	= tmpMsg->len;

	// vytáhne data ven z funkce a přidá za ně terminační znak (podle manuálu k strncpy)
	strncpy(msg, tmpMsg->msg, tmpMsg->len);
	msg[tmpMsg->len] = 0x00;

	// dealokuje z paměti místo pro uzel i pro samotnou zprávu
	free(tmpMsg->msg);
	free(tmpMsg);

	return MSG_LIST_OK;
}

// vyndá ze začátku
MsgList_StatusTypeDef msgListGetFromItf(uint8_t itfNum, char *msg, uint32_t *len){

	struct node_msg_struct		*tmpMsg = 0;
	uint32_t counter = 0;

	// pokud je celý list prázdný, zrovna vrátí chybu
	if(list_length(msgList)==0){
		return MSG_LIST_EMPTY;
	}

	// proleze celý list a do tmpMsg nahraje první zprávu co najde a pochází ze stejného itfNum
	for(tmpMsg = list_head(msgList);
		tmpMsg!=NULL;
		tmpMsg = list_item_next(tmpMsg)){

		if(tmpMsg->itfNum == itfNum){
			counter++;
			break;
		}
	}

	// pokud v listu není prvek pro konkrétní interface, vrátí chybu
	if(counter==0) return MSG_LIST_EMPTY;

	// vyndá první prvek z listu
	//tmpMsg = list_pop(msgList);

	// smaže z listu
	list_remove(msgList, tmpMsg);

	//*itfNum	= tmpMsg->itfNum;
	*len	= tmpMsg->len;

	// vytáhne data ven z funkce a přidá za ně terminační znak (podle manuálu k strncpy)
	strncpy(msg, tmpMsg->msg, tmpMsg->len);
	msg[tmpMsg->len] = 0x00;

	// dealokuje z paměti místo pro uzel i pro samotnou zprávu
	free(tmpMsg->msg);
	free(tmpMsg);

	return MSG_LIST_OK;
}

// přečte ze začátku (nesmaže)
MsgList_StatusTypeDef msgListRead(uint8_t *itfNum, char *msg, uint32_t *len){

	struct node_msg_struct		*tmpMsg = 0;

	// pokud je list prázdný, vrátí chybu
	if(list_length(msgList)==0){
		return MSG_LIST_EMPTY;
	}

	// vyndá první prvek z listu
	//tmpMsg = list_pop(msgList);

	// přečte první prvek z listu
	tmpMsg = list_head(msgList);

	*itfNum	= tmpMsg->itfNum;
	*len	= tmpMsg->len;

	// vytáhne data ven z funkce a přidá za ně terminační znak (podle manuálu k strncpy)
	strncpy(msg, tmpMsg->msg, tmpMsg->len);
	msg[tmpMsg->len] = 0x00;

	// dealokuje z paměti místo pro uzel i pro samotnou zprávu
	//free(tmpMsg->msg);
	//free(tmpMsg);

	return MSG_LIST_OK;
}

// délka celého listu
uint32_t msgListLength(){
	return list_length(msgList);
}

// délka listu konkrétního interface
uint32_t msgListLengthItf(uint8_t itfNum){

	struct node_msg_struct		*tmpMsg;
	uint32_t counter = 0;

	// proleze celý list a inkrementuje počítadlo s každou zprávou pro konkrétní interface
	for(tmpMsg = list_head(msgList);
		tmpMsg!=NULL;
		tmpMsg = list_item_next(tmpMsg)){

		if(tmpMsg->itfNum == itfNum){
			counter++;
		}
	}

	return counter;
}

/*
MsgList_StatusTypeDef msgListDelete(MsgList_SpecifierTypeDef specifier){

	struct node_msg_struct		*tmpMsg = 0;

	if(list_length(msgList)==0){
		return MSG_LIST_EMPTY;
	}

	if(specifier==DELETE_FIRST){
		// zahodí první zprávu (při přidávání se pak přidá prvek nakonec)
		tmpMsg = list_pop(msgList);
	} else if(specifier==DELETE_LAST) {
		// zahodí poslední zprávu (při přidávání se pak přidá prvek na začátek)
		tmpMsg = list_chop(msgList);
	}

	// dealokuje z paměti místo pro uzel i pro samotnou zprávu
	free(tmpMsg->msg);
	free(tmpMsg);

	return MSG_LIST_OK;
}
*/
