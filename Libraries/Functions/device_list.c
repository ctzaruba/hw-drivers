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
// Kontrola, jestli dany soubor existuje  jestli ma spravnou hlavicku.
// Pokud neexistuje, je vytvoren novy prazdny. Pokud hlavicka nesedi, je vytvoren novy prazdny.
// Return 1 -
FRESULT DevList_Init(void){
	char pcBuff[32], ucRes = FR_OK;

	ucRes = FS_OpenFile(&FileDevList, FILE_NAME_LIST_DEV);
	if(ucRes != FR_OK){
		return ucRes;
	}
	ucRes = FS_ReadNextLine(&FileDevList, pcBuff, 32);
	ucRes = FS_SeekToStart(&FileDevList);

	if(ucRes != FR_OK){
		return ucRes;
	}

	if(AreStringsEqual(FILE_HEADER_LIST_DEV, pcBuff, FILE_HEADER_LIST_DEV_LENGTH) != 1){
		ucRes = FS_CloseFile(&FileDevList);	// Zavru ho
		ucRes = FS_RemoveFile(FILE_NAME_LIST_DEV);	// Odstranim soubor
		ucRes = FS_OpenFile(&FileDevList, FILE_NAME_LIST_DEV); // Vytvorim novy soubor
		ucRes = FS_WriteToFile(&FileDevList, FILE_HEADER_LIST_DEV); // Zapisu dal hlavicku
	}
	return ucRes;
}


// Kontroluje, jestli je zarizeni uz v listu.
// Return 0 - zarizeni neni v listu.
// Return 1 - zarizeni je v listu.
// Return 2 - problem s FS.
unsigned char DevList_IsDeviceInList(char * pcDevAddr){
	char pcDevAddrLoc[12];	// 8 znaku + cr lf
	char ucRes = FR_OK;

	if(FS_SeekToStart(&FileDevList) != FR_OK){
		return 2;
	}

	// Projedu psotupne cely txt soubor
	while(FS_EoF(&FileDevList) == 0){
		FS_ReadNextLine(&FileDevList, pcDevAddrLoc, 10); // Omezit se na 10 znaku nevadi, komentare nezpracovavam -> nemusi byt cele
		//msgListAdd(usbOutcommingList, 0, pcDevAddrLoc, strlen(pcDevAddrLoc), PRIORITY_NORMAL);

		// Je radek komentarem? Pokud ano, vynecham ho.
		if(IsLineCommnet(pcDevAddrLoc)){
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
unsigned char DevList_AddDevice(char * pcDevAddr){
	char pcDevAddrLoc[12];	// 8 znaku + cr lf
	char ucRes = 0;

	strcpy(pcDevAddrLoc, pcDevAddr);
	strcat(pcDevAddrLoc, "\n\r");

	// Je tam uz takove zarizeni?
	ucRes = DevList_IsDeviceInList(pcDevAddr);
	if(ucRes == 0){ // Neni tam.
		if(FS_AppendTextToFile(&FileDevList, pcDevAddrLoc) != FR_OK){ // Pridam ho tam.
			return 2; // Pridani se nepovedlo kvuli FS.
		}
		return 0; // Pridani je ok.
	}else if (ucRes == 1){
		return 1; // Zarizeni s danou adresou tam uz je.
	}
}

// Odebere zarizeni z listu.
// Return 0 - smazani adresy bylo uspesne.
// Return 1 - zadna adresa nebyla smazana.
// Return 2 - problem s FS.
unsigned char DevList_RemoveDevice(char * pcDevAddrDeleted){
	char pcDevAddrLoc[12];	// 8 znaku + cr lf
	char ucRes = 0, ucCntr = 0;

	ucRes = FS_CreateFile(&FileDevListTemp, FILE_NAME_LIST_DEV_TEMP);
	ucRes = FS_SeekToStart(&FileDevList);
	if (ucRes != FR_OK){
		return 2; // Problem s FS.
	}

	// projedu psotupne cely txt soubor
	while(FS_EoF(&FileDevList) == 0){
		FS_ReadNextLine(&FileDevList, pcDevAddrLoc, 10);
		//msgListAdd(usbOutcommingList, 0, pcDevAddrLoc, strlen(pcDevAddrLoc), PRIORITY_NORMAL);

		// Je radek komentarem? Pokud ano, prepisu ho bez zmeny.
		if(IsLineCommnet(pcDevAddrLoc)){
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
inline unsigned char IsLineCommnet(char * pcLine){
	if(pcLine[0] == '#'){
		return 1;
	}else{
		return 0;
	}
}

