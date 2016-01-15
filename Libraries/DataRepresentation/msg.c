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


MsgList_StatusTypeDef msgListAdd(list_t list, uint8_t itfNum, char* msg, uint8_t len, MsgList_PriorityTypeDef priority){

	char 						*msgBufferPtr;
	struct node_msg_struct		*tmpMsgPtr;
	//uint8_t 					msgLen = 0;
	//uint8_t 					i = 0;
	uint8_t				 		list_full;

	// pokud velikost spojového seznamu přeteče, tak se jeden prvek oddělá (první nebo poslední v závislosti na prioritě)
	// funkce pokračuje dál a místo oddělaného prvku přidá nový
	if(list_length(list)>=MSG_LIST_MAX_LENGTH){

		if(priority==PRIORITY_HIGH){
			// pokud je vysoká priorita, nový prvek se přidá na začátek, tudíž se musí smazat poslední prvek
			msgListDelete(list, DELETE_LAST);
		} else if (priority == PRIORITY_NORMAL){
			// pokud je normální priorita, nový prvek se přidá na konec, tudíž se musí smazat první prvek
			msgListDelete(list, DELETE_FIRST);
		}

		list_full = 1;
	}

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

	// todo: nešlo by to přepsat nějak pěkně?
	*(__IO uint32_t *)(msgBufferPtr+len) = 0x00; // termination character

	tmpMsgPtr->msg 	= msgBufferPtr;
	tmpMsgPtr->itfNum	= itfNum;
	tmpMsgPtr->len		= len;

	if(priority == PRIORITY_HIGH){
		// přidá na začátek
		list_push(list, tmpMsgPtr);
	} else {
		// přidá na konec
		list_add(list, tmpMsgPtr);
	}

	if(list_full){
		return MSG_LIST_FULL;
	} else {
		return MSG_LIST_OK;
	}

}

// vyndá ze začátku
MsgList_StatusTypeDef msgListGet(list_t list, uint8_t *itfNum, char *msg, uint8_t *len){

	struct node_msg_struct		*tmpMsg = 0;
	//uint8_t 					msgLen	= 0;
	//uint8_t						i=0;

	if(list_length(list)==0){
		return MSG_LIST_EMPTY;
	}

	// vyndá první prvek z listu
	tmpMsg = list_pop(list);

	*itfNum	= tmpMsg->itfNum;
	*len	= tmpMsg->len;

	// vytáhne data ven z funkce a přidá za ně terminační nulu (případně CRLF)
	strncpy(msg, tmpMsg->msg, tmpMsg->len);

	// pro jistotu nakonec strčí terminační znak
	msg[tmpMsg->len] = 0x00;

	// dealokuje z paměti místo pro uzel i pro samotnou zprávu
	free(tmpMsg->msg);
	free(tmpMsg);

	return MSG_LIST_OK;
}

MsgList_StatusTypeDef msgListDelete(list_t list, MsgList_SpecifierTypeDef specifier){

	struct node_msg_struct		*tmpMsg = 0;
	//uint8_t 					msgLen	= 0;
	//uint8_t						i=0;

	if(list_length(list)==0){
		return MSG_LIST_EMPTY;
	}

	if(specifier==DELETE_FIRST){
		// zahodí první zprávu (při přidávání se pak přidá prvek nakonec)
		tmpMsg = list_pop(list);
	} else if(specifier==DELETE_LAST) {
		// zahodí poslední zprávu (při přidávání se pak přidá prvek na začátek)
		tmpMsg = list_chop(list);
	}

	// dealokuje z paměti místo pro uzel i pro samotnou zprávu
	free(tmpMsg->msg);
	free(tmpMsg);

	return MSG_LIST_OK;
}
