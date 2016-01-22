/**
  ******************************************************************************
  * File Name          : crlf.h
  * Description        : 
  ******************************************************************************/

#ifndef __CRLF_H
#define __CRLF_H

#ifdef __cplusplus
 extern "C" {
#endif

#include "stm32xxxx_hal.h"

#include <stdio.h>
#include <inttypes.h>
#include <stdlib.h>
#include <string.h>

typedef enum
{
	CRLF_ADD     = 0x00,
	CRLF_REMOVE  = 0x01
} CRLF_TypeDef;

void crlf(char *buf, uint32_t *len, CRLF_TypeDef flag);

#ifdef __cplusplus
}
#endif

#endif /* __CRLF_H */
