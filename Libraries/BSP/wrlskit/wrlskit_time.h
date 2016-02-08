/**
  ******************************************************************************
  * @file     wrlskit_time.h
  * @author  Ing. Martin Borýsek
  * @version V1.0.0
  * @date    12. 10. 2015
  * @brief   This file includes Time driver.
  ******************************************************************************/

#ifndef __WRLSKIT_TIME_H
#define __WRLSKIT_TIME_H

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
//#include "main.h"
#include "stm32xxxx_hal.h"
//#include "kit_general.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>     /* atoi */

/**
 * @brief  RTC Struct for date/time
 */
typedef struct {
	uint8_t seconds;     /*!< Seconds parameter, from 00 to 59 */
	uint8_t minutes;     /*!< Minutes parameter, from 00 to 59 */
	uint8_t hours;       /*!< Hours parameter, 24Hour mode, 00 to 23 */
 	uint8_t day;         /*!< Day in a week, from 1 to 7 */
 	uint8_t date;        /*!< Date in a month, 1 to 31 */
 	uint8_t month;       /*!< Month in a year, 1 to 12 */
 	uint8_t year;        /*!< Year parameter, 00 to 99, 00 is 2000 and 99 is 2099 */
 	uint32_t unix;       /*!< Seconds from 01.01.1970 00:00:00 */
} TM_RTC_t;

/**
 * @brief RTC Result enumeration
 */
typedef enum {
	TM_RTC_Result_Ok,   /*!< Everything OK */
	TM_RTC_Result_Error /*!< An error occurred */
} TM_RTC_Result_t;

#define RTC_CLOCK_SOURCE_LSI

#ifdef RTC_CLOCK_SOURCE_LSI
#define RTC_ASYNCH_PREDIV		0x7F
#define RTC_SYNCH_PREDIV		0x0120
#endif

#ifdef RTC_CLOCK_SOURCE_LSE
#define RTC_ASYNCH_PREDIV  0x7F
#define RTC_SYNCH_PREDIV   0x00FF
#endif

HAL_StatusTypeDef Time_Init(void);
HAL_StatusTypeDef RTC_SetDate(TM_RTC_t* datetime);
HAL_StatusTypeDef RTC_SetTime(TM_RTC_t* datetime);
HAL_StatusTypeDef RTC_GetDate(TM_RTC_t* datetime);
HAL_StatusTypeDef RTC_GetTime(TM_RTC_t* datetime);

TM_RTC_Result_t RTC_ParseDate(TM_RTC_t* datetime, char* command);
TM_RTC_Result_t RTC_ParseTime(TM_RTC_t* datetime, char* command);

TM_RTC_Result_t TM_RTC_TimeToString(TM_RTC_t* datetime, char* pcText);
TM_RTC_Result_t TM_RTC_DateToString(TM_RTC_t* datetime, char* pcText);


void Error_RTC(void);


#ifdef __cplusplus
}
#endif

#endif /* __WRLSKIT_TIME_H */
