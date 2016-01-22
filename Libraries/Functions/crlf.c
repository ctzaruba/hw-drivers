/**
  ******************************************************************************
  * File Name          : crlf.c
  * Author             : Ing. Martin Borýsek
  * Description        : This library can add/remove carriage return and 
  *                       line feed marks at the end of the string 
  *
  * How to use this library?
  *
  ******************************************************************************/
#include "crlf.h"

void crlf(char *buf, uint32_t *len, CRLF_TypeDef flag){

	if(flag == CRLF_ADD){
		// druhý znak od konce je CR nebo LF - poslední dva znaky se natvrdo nahradí za CRLF
		if((buf[*len-2]==0x0D)||(buf[*len-2]==0x0A)){
			buf[*len-2]=0x0D;
			buf[*len-1]=0x0A;
			buf[*len-0]=0x00;
			// velikost se nemění

		// poslední znak je CR nebo LF - zvětší se velikost o 1 a za poslední a nový znak se uloží CRLF
		} else if((buf[*len-1]==0x0D)||(buf[*len-1]==0x0A)){
			buf[*len-1]=0x0D;
			buf[*len-0]=0x0A;
			buf[*len+1]=0x00;
			// zvětšit velikost o 1
			*len+=1;
		} else {
			buf[*len-0]=0x0D;
			buf[*len+1]=0x0A;
			buf[*len+2]=0x00;
			// zvětšit velikost o 2
			*len+=2;
		}

	} else if (flag == CRLF_REMOVE){

		// druhý znak od konce je CR nebo LF - poslední dva znaky se natvrdo nahradí za CRLF
		if((buf[*len-2]==0x0D)||(buf[*len-2]==0x0A)){
			buf[*len-2]=0x00;
			buf[*len-1]=0x00; // toto tu asi nemusí být
			buf[*len-0]=0x00; // toto tu asi nemusí být
			// zmenšit velikost o 2
			*len-=2;

		// poslední znak je CR nebo LF - zvětší se velikost o 1 a za poslední a nový znak se uloží CRLF
		} else if((buf[*len-1]==0x0D)||(buf[*len-1]==0x0A)){
			buf[*len-1]=0x00;
			buf[*len-0]=0x00; // toto tu asi nemusí být
			// zmenšit velikost o 1
			*len-=1;
		}
	}

}
