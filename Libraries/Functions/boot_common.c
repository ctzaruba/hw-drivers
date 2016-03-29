/**
  ******************************************************************************
  * File Name          : main.c
  * Description        : Main program body
  ******************************************************************************

  ******************************************************************************
  */
/* Includes ------------------------------------------------------------------*/

#include "main.h"


/**
 * Spocita a vrati CRC.
 *
 * @param pucData
 * @param ucLength
 * @return vysledek
 */
uint16_t CalcCrc(uint8_t* pucData, uint16_t ucLength){
	uint16_t ucCrcCalculated = 0, i;

	for(i =0; i < ucLength; i++){
		ucCrcCalculated += pucData[i];
	}
	return ucCrcCalculated;
}

/**
 * Spocita CRC a overi, jestli v parametru predane CRC sedi s vypoctenym.
 *
 * @param pucData
 * @param ucLength
 * @param ucCrcHigh
 * @param ucCrcLow
 * @return 0/1
 */
uint8_t IsCrcOk(uint8_t* pucData, uint16_t ucLength, uint8_t ucCrcHigh, uint8_t ucCrcLow){
	return CalcCrc(pucData, ucLength) == (uint16_t)((ucCrcHigh << 8) + ucCrcLow) ? 1 : 0;
}



/**
 * Rozhodne o shodnosti dvou stringu s pomocnym debug infem do konzole.
 *
 * @param pucDst
 * @param pucSrc
 * @param iLength
 * @return
 */
void DataCpy(uint8_t* pucDst, uint8_t* pucSrc, uint16_t iLength){
	uint16_t i;

	for(i = 0; i < iLength; i++){
		pucDst[i] = pucSrc[i];
	}
}


/**
 * Rozhodne o shodnosti dvou stringu s pomocnym debug infem do konzole.
 *
 * @param pucOne
 * @param pucTwo
 * @param ucLength
 * @return
 */
uint8_t StringEquals(uint8_t* pucOne, uint8_t* pucTwo, uint16_t ucLength){
	uint16_t i;

	for (i = 0; i < ucLength; i++) {
		if (pucOne[i] != pucTwo[i]){
			return 0;
		}
	}
	return 1;
}


/**
 * Prevede string na cele cislo.
 *
 * @param pcStr - string s celym cislem, musi zacinat cislici
 * @param ucLen - delka stringu (kolik znaku funkce vyhodnocuje)
 * @return vraci cele cislo
 */
uint32_t ScanInt(uint8_t * pcStr, uint8_t ucLen){
    uint8_t i;
    uint32_t ulRet = 0;

    for(i = 0; i < ucLen; i++){
    	if ((pcStr[i] < '0') || (pcStr[i] > '9')){
    		break;;
    	}
    	ulRet = 10 * ulRet + pcStr[i] - '0';
    }
    return ulRet;
}

/**
 * Vypocita, kolik paketu mam odesilat.
 *
 * @param binSize
 * @return
 */
uint32_t PacketsCnt(uint32_t ulSize) {
	uint32_t pcktCnt = ulSize/ BOOT_PCKT_SIZE_DATA; 	// Spocitam pocet packetu

	if (ulSize != (pcktCnt * BOOT_PCKT_SIZE_DATA)) { 	// Pokud to nevyslo na cele pakety, prijde navic jeden jen castecny plny.
		pcktCnt++;
	}
	return pcktCnt;
}






