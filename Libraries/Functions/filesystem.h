/**
  ******************************************************************************
  * File Name          : filesystem.h
  * Description        : 
  ******************************************************************************/

#ifndef __FILESYSTEM_H
#define __FILESYSTEM_H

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
	FILESYSTEM_OK     = 0x00,
	FILESYSTEM_ERROR  = 0x01
} Filesystem_TypeDef;

Filesystem_TypeDef filesystemInit();

#ifdef __cplusplus
}
#endif

#endif /* __FILESYSTEM_H */
