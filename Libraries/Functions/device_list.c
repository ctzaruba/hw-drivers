/**
  ******************************************************************************
  * File Name          : filesystem.c
  * Author             : Ing. Martin Borýsek
  * Description        : This library helps to work with files 
  *
  * How to use this library?
  *
  ******************************************************************************/
#include "filesystem.h"
#include "device_list.h"
#include "ff.h"
//#include "kit_leds.h"
#include "msg.h"
#include "ff_gen_drv.h"
#include "sd_diskio.h"
#include "interface_usb_list.h"
#include "main.h"

FIL FileDevList, FileDevListTemp;

// Inicializace Device listu.
// pokud soubor devicelist neexistuje, je vytvoren a vlozi se do nej hlavicka
// pokud soubor existuje, zkontroluje se hlavicka
// Return 0 - vse je OK (soubor se vytvoril, popr. existoval validni)
// return cislo = chyba
FRESULT Internal_DevListInit(void){
	char pcBuff[64];
	char ucRes = FR_OK;

	char usbbuffer[64];

		// otevre nebo vytvori soubor
		ucRes = FS_OpenFile(&FileDevList, FILE_NAME_LIST_DEV);
		if(ucRes != FR_OK){
			return 2;
		}

		// zkontroluju, jestli je soubor prazdny
		if(FS_EoF(&FileDevList)){

			ucRes = FS_WriteToFile(&FileDevList, FILE_HEADER_LIST_DEV);
			if(ucRes != FR_OK){
				return 3;
			}

			// soubor ulozi
			ucRes = FS_SaveFile(&FileDevList);
			if(ucRes != FR_OK){
				return 4;
			}

			// soubor je vytvoren, skoci se zase na zacatek
			ucRes = FS_SeekToStart(&FileDevList);
			if(ucRes != FR_OK){
				return 9;
			}
		}

		// precte se prvni radek
		ucRes = FS_ReadNextLine(&FileDevList, pcBuff, 32);

		// zjisti se, jestli je hlavicka OK
		if(AreStringsEqual(FILE_HEADER_LIST_DEV, pcBuff, strlen(FILE_HEADER_LIST_DEV)) != 1){
			return 8;
		}

	return FR_OK;
}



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

// Prida zarizeni do listu.
// Return 0 - zarizeni uspesne pridano.
// Return 1 - zarizeni s danou adresou tam uz je.
// Return 2 - problem s FS.
unsigned char Internal_DevListAddDev(char * pcDevAddr){
	char pcDevAddrLoc[64];	// 8 znaku + cr lf
	char ucRes = 0;

	strcpy(pcDevAddrLoc, pcDevAddr);
	strcat(pcDevAddrLoc, "\n");

	// Je tam uz takove zarizeni?
	ucRes = Internal_DevListIsDevInList(pcDevAddr);
	// zařízení už je v listu
	if(ucRes) {
		return ucRes;
	} else {
		if(ucRes == 0){ // Neni tam.
			ucRes = FS_AppendTextToFile(&FileDevList, pcDevAddrLoc);
			if(ucRes){ // Pridam ho tam.
				/*
				char usbbuffer[100];
				sprintf(usbbuffer, "Append vratil %d\n", (int)ucRes);
				msgListAdd(ITF_USB0, DIR_OUT, usbbuffer, strlen(usbbuffer));
				*/

				return 3; // Pridani se nepovedlo kvuli FS.
			}
			return 0; // Pridani je ok.
		}
	}
}

// vypíše velikost interního listu zařízení
// return záporné číslo = kód chyby při čtení
// Return 0 - list interních zařízení je prázdný
// return kladné číslo = počet interně uložených zařízení

int Internal_DevListLength(){
	char pcDevAddrLoc[64];	// 8 znaku + cr lf
	FRESULT ucRes = FR_OK;
	int ucCnt = 0;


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
			ucCnt++;
		}
	}

	return ucCnt;
}

unsigned char Internal_DevListGetDev(char * pcDevAddr, uint32_t cnt){

	char buffer[64];	// 8 znaku + cr lf
	char ucRes = 0;
	uint32_t intCnt = 0;

	ucRes = FS_SeekToStart(&FileDevList);
	if (ucRes != FR_OK){
		return 1; // Problem s FS.
	}

	// projedu psotupne cely txt soubor
	while(FS_EoF(&FileDevList) == 0){
		FS_ReadNextLine(&FileDevList, buffer, 64);

		// Je radek komentarem? Pokud ano, prepisu ho bez zmeny.
		if(IsLineComment(buffer)){
			continue;
		}

		if(cnt == intCnt){
			strcpy(pcDevAddr, buffer);
			return 0;
		}

		intCnt++;
	}

	return 2;
}

// Odebere zarizeni z listu.
// Return 0 - smazani adresy bylo uspesne.
// Return 1 - zadna adresa nebyla smazana.
// Return 2 - problem s FS.
unsigned char Internal_DevListRemoveDev(char * pcDevAddrDeleted){
	char pcDevAddrLoc[64];	// 8 znaku + cr lf
	char ucRes = 0, ucCntr = 0;

	// funkce funguje tak

	ucRes = FS_CreateFile(&FileDevListTemp, FILE_NAME_LIST_DEV_TEMP);
	ucRes = FS_SeekToStart(&FileDevList);
	if (ucRes != FR_OK){
		return 2; // Problem s FS.
	}

	// projedu psotupne cely txt soubor
	while(FS_EoF(&FileDevList) == 0){
		FS_ReadNextLine(&FileDevList, pcDevAddrLoc, 64);
		//msgListAdd(usbOutcommingList, 0, pcDevAddrLoc, strlen(pcDevAddrLoc), PRIORITY_NORMAL);

		// Je radek komentarem? Pokud ano, prepisu ho bez zmeny.
		if(IsLineComment(pcDevAddrLoc)){
			FS_AppendTextToFile(&FileDevListTemp, pcDevAddrLoc);
			continue;
		}

		// Pokud jsou adresy rozdilne, neni to ta, kterou jsem chtel smazat a zapisu ji do noveho souboru.
		if(AreStringsEqual(pcDevAddrDeleted, pcDevAddrLoc, ADDRESS_LENGTH) != 1){
			FS_AppendTextToFile(&FileDevListTemp, pcDevAddrLoc);
		}else{
			ucCntr++;	// Adresa smazana
		}
	}

	ucRes = FS_CloseFile(&FileDevList);	// Zavru originalni soubor
	ucRes = FS_RemoveFile(FILE_NAME_LIST_DEV);	// Odstaranim orig. soubor
	ucRes = FS_CloseFile(&FileDevListTemp); // Zavru i docasny soubor
	ucRes = FS_RenameFile(FILE_NAME_LIST_DEV_TEMP, FILE_NAME_LIST_DEV); // prejmenuju docasny na originalni
	ucRes = FS_OpenFile(&FileDevList, FILE_NAME_LIST_DEV);	// Originalni zpatky otviram pro dalsi praci s nim
	if (ucRes != FR_OK){
		return 2; // Problem s FS.
	}
	// Smazal jsem aspon jednu adresu?
	if (ucCntr != 0){
		return 0;
	}else{
		return 1;
	}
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

