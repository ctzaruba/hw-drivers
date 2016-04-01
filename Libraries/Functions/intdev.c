/**
  ******************************************************************************
  * File Name          : intdev.c
  * Author             : Ing. Martin Borýsek
  * Description        : This library helps to work with files 
  *
  * How to use this library?
  *
  ******************************************************************************/

#include "intdev.h"

FIL FileDevList, FileDevListTemp;

// prototypy internich funkci
unsigned char Internal_DevListIsDevInList(char * pcDevAddr);
unsigned char AreStringsEqual(char * pcOne, char * pcTwo, unsigned int iLength);
inline unsigned char IsLineComment(char * pcLine);

// Inicializace Device listu.
// pokud soubor devicelist neexistuje, je vytvoren a vlozi se do nej hlavicka
// pokud soubor existuje, zkontroluje se hlavicka
IntDevList_TypeDef Internal_DevListInit(void){
	char pcBuff[64];
	char ucRes = FR_OK;

	char usbbuffer[64];

	// otevre nebo vytvori soubor
	ucRes = FS_OpenFile(&FileDevList, FILE_NAME_LIST_DEV);
	if(ucRes != FR_OK){
		return INTDEV_LIST_ERROR;
	}

	// zkontroluju, jestli je soubor prazdny
	if(FS_EoF(&FileDevList)){

		ucRes = FS_WriteTextToFile(&FileDevList, FILE_HEADER_LIST_DEV);
		if(ucRes != FR_OK){
			return INTDEV_LIST_ERROR;
		}

		// soubor ulozi
		ucRes = FS_SaveFile(&FileDevList);
		if(ucRes != FR_OK){
			return INTDEV_LIST_ERROR;
		}

		// soubor je vytvoren, skoci se zase na zacatek
		ucRes = FS_SeekToStart(&FileDevList);
		if(ucRes != FR_OK){
			return INTDEV_LIST_ERROR;
		}
	}

	// precte se prvni radek
	ucRes = FS_ReadNextLine(&FileDevList, pcBuff, 32);

	// zjisti se, jestli je hlavicka OK
	if(AreStringsEqual(FILE_HEADER_LIST_DEV, pcBuff, strlen(FILE_HEADER_LIST_DEV)) != 1){
		return INTDEV_LIST_ERROR;
	}

	return INTDEV_LIST_OK;
}

// Prida zarizeni do listu.
// Return 0 - zarizeni uspesne pridano.
// Return 1 - zarizeni s danou adresou tam uz je.
// Return 2 - problem s FS.
IntDevList_TypeDef Internal_DevListAddDev(struct node_intdev_struct device){

	char pcDevAddr[16];	// sem se ulozi adresa zarizeni prevedena do ASCII
	char ucRes = 0;

	sprintf(pcDevAddr, "%08X\n", device.address);

	// Je tam uz takove zarizeni?
	if(Internal_DevListIsDevInList(pcDevAddr)){
		return INTDEV_LIST_EXIST;

	// takove zarizeni jeste neni v listu
	} else {
		// pridam ho tam
		ucRes = FS_AppendTextToFile(&FileDevList, pcDevAddr);
		if(ucRes){
			// Pridani se nepovedlo kvuli FS.
			return INTDEV_LIST_ERROR;
		} else {
			return INTDEV_LIST_OK;
		}
	}

	return INTDEV_LIST_ERROR;
}

// TODO: implementovat!!!
IntDevList_TypeDef	Internal_DevListChangeDev(struct node_intdev_struct device){

	return INTDEV_LIST_ERROR;

}

IntDevList_TypeDef Internal_DevListGetDev(struct node_intdev_struct *device, uint32_t cnt){
	char pcLine[64];	// jeden radek cteneho souboru
	char pcBuff[16];	// pomocny buffer
	//struct node_intdev_struct		*tmpDev;
	uint32_t tmpAddr32 = 0;

	char ucRes = 0;
	uint32_t intCnt = 0;

	ucRes = FS_SeekToStart(&FileDevList);
	if (ucRes != FR_OK){
		return INTDEV_LIST_ERROR; // Problem s FS.
	}

	// projedu postupne cely txt soubor
	while(FS_EoF(&FileDevList) == 0){
		FS_ReadNextLine(&FileDevList, pcLine, 64);

		// Je radek komentarem? Pokud ano, prepisu ho bez zmeny.
		if(IsLineComment(pcLine)){
			continue;
		}

		// nacetl jsem pozadovany radek v ASCII
		if(cnt == intCnt){

			// zkopiruju adresu z pozadovaneho radku do pomocneho bufferu
			// prevedu ASCII radek na uint32_t
			strncpy(pcBuff, pcLine, 8);
			pcBuff[8] = 0x00; // terminacni znak
			tmpAddr32 = strtoul(pcBuff, 0, 16);

			// todo: asi by to šlo i bez memcpy
			//memcpy(device->address, tmpAddr32, 4);
			device->address = tmpAddr32;
			return INTDEV_LIST_OK;
		}

		intCnt++;
	}

	return INTDEV_LIST_MISSING;
}

// Odebere zarizeni z listu.
IntDevList_TypeDef Internal_DevListRemoveDev(struct node_intdev_struct device){
	char pcLine[64];	// jeden radek cteneho souboru
	char pcDevAddr[16];	// sem se ulozi adresa zarizeni prevedena do ASCII
	char ucRes = 0, ucCntr = 0;

	// funkce funguje tak, TODO:

	sprintf(pcDevAddr, "%08X\n", device.address);

	// najdede na zacatek DeviceListu
	ucRes = FS_SeekToStart(&FileDevList);
	if (ucRes != FR_OK){
		return INTDEV_LIST_ERROR; // Problem s FS.
	}

	// vytvori tmp soubor, kam se budou kopirovat nesmazane radky
	ucRes = FS_CreateFile(&FileDevListTemp, FILE_NAME_LIST_DEV_TEMP);
	if (ucRes != FR_OK){
		return INTDEV_LIST_ERROR; // Problem s FS.
	}

	// projedu postupne cely txt soubor
	while(FS_EoF(&FileDevList) == 0){
		FS_ReadNextLine(&FileDevList, pcLine, 64);
		//msgListAdd(usbOutcommingList, 0, pcDevAddrLoc, strlen(pcDevAddrLoc), PRIORITY_NORMAL);

		// Je radek komentarem? Pokud ano, zkopiruju ho bez zmeny.
		if(IsLineComment(pcLine)){
			FS_AppendTextToFile(&FileDevListTemp, pcLine);
			continue;
		}

		// Pokud jsou adresy rozdilne, neni to ta, kterou jsem chtel smazat a zapisu ji do noveho souboru.
		if(AreStringsEqual(pcDevAddr, pcLine, ADDRESS_LENGTH) != 1){
			FS_AppendTextToFile(&FileDevListTemp, pcLine);
		}else{
			ucCntr++;	// Adresa smazana
		}
	}

	ucRes = FS_CloseFile(&FileDevList);	// Zavru originalni soubor
	if (ucRes != FR_OK){
		return INTDEV_LIST_ERROR; // Problem s FS.
	}

	ucRes = FS_RemoveFile(FILE_NAME_LIST_DEV);	// Odstaranim orig. soubor
	if (ucRes != FR_OK){
		return INTDEV_LIST_ERROR; // Problem s FS.
	}

	ucRes = FS_CloseFile(&FileDevListTemp); // Zavru i docasny soubor
	if (ucRes != FR_OK){
		return INTDEV_LIST_ERROR; // Problem s FS.
	}

	ucRes = FS_RenameFile(FILE_NAME_LIST_DEV_TEMP, FILE_NAME_LIST_DEV); // prejmenuju docasny na originalni
	if (ucRes != FR_OK){
		return INTDEV_LIST_ERROR; // Problem s FS.
	}

	ucRes = FS_OpenFile(&FileDevList, FILE_NAME_LIST_DEV);	// Originalni zpatky otviram pro dalsi praci s nim
	if (ucRes != FR_OK){
		return INTDEV_LIST_ERROR; // Problem s FS.
	}

	// Smazal jsem aspon jednu adresu?
	if (ucCntr != 0){
		return INTDEV_LIST_OK;
	} else{
		return INTDEV_LIST_MISSING;
	}
}

// vypíše velikost interního listu zařízení
// return záporné číslo = kód chyby při čtení
// Return 0 - list interních zařízení je prázdný
// return kladné číslo = počet interně uložených zařízení

uint32_t Internal_DevListLength(){
	char pcDevAddrLoc[64];	// 8 znaku + cr lf
	FRESULT ucRes = FR_OK;
	uint32_t cnt = 0;

	ucRes = FS_SeekToStart(&FileDevList);
	if (ucRes != FR_OK){
		return (int)(-2); // Problem s FS.
	}

	// projedu postupne cely txt soubor
	while(FS_EoF(&FileDevList) == 0){
		ucRes = FS_ReadNextLine(&FileDevList, pcDevAddrLoc, 64);
		// TODO: problém s čtením souboru

		// Je radek komentarem? Pokud ne, inkrementuju counter
		if(!IsLineComment(pcDevAddrLoc)){
			cnt++;
		}
	}

	return cnt;
}

/*
 *
 *
 *
 * INTERNÍ FUNKCE, KTERÉ NEJDOU VIDĚT ZVENKU
 *
 *
 *
 */

// Kontroluje, jestli je zarizeni uz v listu.
// Return 0 - zarizeni neni v listu.
// Return 1 - zarizeni je v listu.
// Return 2 - problem s FS.
unsigned char Internal_DevListIsDevInList(char * pcDevAddr){
	char pcDevAddrLoc[64];	// 8 znaku + cr lf
	char ucRes = FR_OK;

	if(FS_SeekToStart(&FileDevList) != FR_OK){
		return 2;
	}

	// Projedu psotupne cely txt soubor
	while(FS_EoF(&FileDevList) == 0){
		FS_ReadNextLine(&FileDevList, pcDevAddrLoc, 64); // Omezit se na 10 znaku nevadi, komentare nezpracovavam -> nemusi byt cele
		//msgListAdd(usbOutcommingList, 0, pcDevAddrLoc, strlen(pcDevAddrLoc), PRIORITY_NORMAL);

		// Je radek komentarem? Pokud ano, vynecham ho.
		if(IsLineComment(pcDevAddrLoc)){
			continue;
		}

		// Pokud jsou stringy stejne, testovana adresa uz v listu je.
		if(AreStringsEqual(pcDevAddr, pcDevAddrLoc, ADDRESS_LENGTH) == 1){
			return 1;
		}
	}

	return 0;
}

// Vraci 1, kdyz jsou stringy stejne.
unsigned char AreStringsEqual(char * pcOne, char * pcTwo, unsigned int iLength){
	unsigned int i;
	char text[25];

	for(i = 0; i < iLength; i++){
		if(pcOne[i] != pcTwo[i]){
			//strcpy(text, "ret 0\n\r");
			//msgListAdd(usbOutcommingList, 0, text, strlen(text), PRIORITY_NORMAL);
			return 0;
		}
	}
	//strcpy(text, "ret 1\n\r");
	//msgListAdd(usbOutcommingList, 0, text, strlen(text), PRIORITY_NORMAL);
	return 1;
}

// Je radek komentarem?
inline unsigned char IsLineComment(char * pcLine){
	if(pcLine[0] == '#'){
		return 1;
	}else{
		return 0;
	}
}

