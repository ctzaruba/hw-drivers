/**
  ******************************************************************************
  * @file    wrlskit_time.c
  * @author  Ing. Martin Bor�sek
  * @version V1.0.0
  * @date    26.8. 2015
  * @brief   This file includes Board Support Package (BSP) driver.
  ******************************************************************************/

#include "wrlskit_time.h"

RTC_HandleTypeDef rtcHandle;

HAL_StatusTypeDef Time_Init(void){

	rtcHandle.Instance = RTC;

	/* Configure RTC prescaler and RTC data registers */
	/* RTC configured as follows:
	  - Hour Format    = Format 24
	  - Asynch Prediv  = Value according to source clock
	  - Synch Prediv   = Value according to source clock
	  - OutPut         = Output Disable
	  - OutPutPolarity = High Polarity
	  - OutPutType     = Open Drain */
	rtcHandle.Init.HourFormat     = RTC_HOURFORMAT_24;
	rtcHandle.Init.AsynchPrediv   = RTC_ASYNCH_PREDIV;
	rtcHandle.Init.SynchPrediv    = RTC_SYNCH_PREDIV;
	rtcHandle.Init.OutPut         = RTC_OUTPUT_DISABLE;
	rtcHandle.Init.OutPutPolarity = RTC_OUTPUT_POLARITY_HIGH;
	rtcHandle.Init.OutPutType     = RTC_OUTPUT_TYPE_OPENDRAIN;

	if (HAL_RTC_Init(&rtcHandle) != HAL_OK)	{
		return HAL_ERROR;
	}

	return HAL_OK;
}

/**
  * @brief RTC MSP Initialization
  *        This function configures the hardware resources used in this example
  * @param hrtc: RTC handle pointer
  *
  * @note  Care must be taken when HAL_RCCEx_PeriphCLKConfig() is used to select
  *        the RTC clock source; in this case the Backup domain will be reset in
  *        order to modify the RTC Clock source, as consequence RTC registers (including
  *        the backup registers) and RCC_BDCR register are set to their reset values.
  *
  * @retval None
  */
void HAL_RTC_MspInit(RTC_HandleTypeDef *hrtc)
{
  RCC_OscInitTypeDef        RCC_OscInitStruct;
  RCC_PeriphCLKInitTypeDef  PeriphClkInitStruct;

  /*##-1- Enables the PWR Clock and Enables access to the backup domain ###################################*/
  /* To change the source clock of the RTC feature (LSE, LSI), You have to:
     - Enable the power clock using __HAL_RCC_PWR_CLK_ENABLE()
     - Enable write access using HAL_PWR_EnableBkUpAccess() function before to
       configure the RTC clock source (to be done once after reset).
     - Reset the Back up Domain using __HAL_RCC_BACKUPRESET_FORCE() and
       __HAL_RCC_BACKUPRESET_RELEASE().
     - Configure the needed RTC clock source */
  __HAL_RCC_PWR_CLK_ENABLE();
  HAL_PWR_EnableBkUpAccess();

  /*##-2- Configue LSE/LSI as RTC clock soucre ###############################*/
#ifdef RTC_CLOCK_SOURCE_LSE
  RCC_OscInitStruct.OscillatorType =  RCC_OSCILLATORTYPE_LSI | RCC_OSCILLATORTYPE_LSE;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  RCC_OscInitStruct.LSEState = RCC_LSE_ON;
  RCC_OscInitStruct.LSIState = RCC_LSI_OFF;
  if(HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_RTC();
  }

  PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_RTC;
  PeriphClkInitStruct.RTCClockSelection = RCC_RTCCLKSOURCE_LSE;
  if(HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
  {
    Error_RTC();
  }
#elif defined (RTC_CLOCK_SOURCE_LSI)
  RCC_OscInitStruct.OscillatorType =  RCC_OSCILLATORTYPE_LSI | RCC_OSCILLATORTYPE_LSE;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  RCC_OscInitStruct.LSIState = RCC_LSI_ON;
  RCC_OscInitStruct.LSEState = RCC_LSE_OFF;
  if(HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
	 Error_RTC();
  }

  PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_RTC;
  PeriphClkInitStruct.RTCClockSelection = RCC_RTCCLKSOURCE_LSI;
  if(HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
  {
	 Error_RTC();
  }
#else
#error Please select the RTC Clock source inside the main.h file
#endif /*RTC_CLOCK_SOURCE_LSE*/

  /*##-2- Enable RTC peripheral Clocks #######################################*/
  /* Enable RTC Clock */
  __HAL_RCC_RTC_ENABLE();

  /*##-4- Configure the NVIC for RTC Alarm ###################################*/
  //HAL_NVIC_SetPriority(RTC_Alarm_IRQn, 0x0F, 0);
  //HAL_NVIC_EnableIRQ(RTC_Alarm_IRQn);
}

/**
  * @brief RTC MSP De-Initialization
  *        This function frees the hardware resources used in this example:
  *          - Disable the Peripheral's clock
  * @param hrtc: RTC handle pointer
  * @retval None
  */
void HAL_RTC_MspDeInit(RTC_HandleTypeDef *hrtc)
{
  /*##-1- Reset peripherals ##################################################*/
   __HAL_RCC_RTC_DISABLE();
}

/**
  * @brief  Configure the current date.
  * @param  TODO: dodělat :)
  * @retval None
  */
HAL_StatusTypeDef RTC_SetDate(TM_RTC_t* datetime){
	RTC_DateTypeDef  sdatestructure;
	TM_RTC_t tmp;

	tmp.date = datetime->date;
	tmp.month = datetime->month;
	tmp.year = datetime->year;
	tmp.day = datetime->day;

	if (
		tmp.year > 0x99 ||
		tmp.month == 0 ||
		tmp.month > 0x12 ||
		tmp.date == 0 ||
		tmp.date > 0x31 ||
		tmp.day == 0 ||
		tmp.day > 0x7
	) {
		return HAL_ERROR;
	}

	sdatestructure.Year = tmp.year;
	sdatestructure.Month = tmp.month;
	sdatestructure.Date = tmp.date;
	sdatestructure.WeekDay = tmp.day;

	if(HAL_RTC_SetDate(&rtcHandle, &sdatestructure, RTC_FORMAT_BIN) != HAL_OK) {
		return HAL_ERROR;
	}

  return HAL_OK;

}

/**
  * @brief  Configure the current time.
  * @param  TODO: dodělat :)
  * @retval None
  */
HAL_StatusTypeDef RTC_SetTime(TM_RTC_t* datetime){

	RTC_TimeTypeDef  stimestructure;
	TM_RTC_t tmp;

	tmp.hours = datetime->hours;
	tmp.minutes = datetime->minutes;
	tmp.seconds = datetime->seconds;

	// check data validity
	if (
		tmp.hours > 0x23 ||
		tmp.minutes > 0x59 ||
		tmp.seconds > 0x59
	) {
		return HAL_ERROR;
	}

	stimestructure.Hours = tmp.hours;
	stimestructure.Minutes = tmp.minutes;
	stimestructure.Seconds = tmp.seconds;

	stimestructure.TimeFormat = RTC_HOURFORMAT_24;
	stimestructure.DayLightSaving = RTC_DAYLIGHTSAVING_NONE ;
	stimestructure.StoreOperation = RTC_STOREOPERATION_RESET;

	if(HAL_RTC_SetTime(&rtcHandle,&stimestructure,RTC_FORMAT_BIN) != HAL_OK)	{
		Error_RTC();
	}

	return HAL_OK;

}

HAL_StatusTypeDef RTC_GetDate(TM_RTC_t* datetime){

	RTC_DateTypeDef  sdatestructure;
	RTC_TimeTypeDef  stimestructure;

	// musím vytáhnout datum i čas, jinak to správně nefunguje, nevim proč
	if(HAL_RTC_GetTime(&rtcHandle, &stimestructure, RTC_FORMAT_BIN)!=HAL_OK){
		return HAL_ERROR;
	}

	if(HAL_RTC_GetDate(&rtcHandle, &sdatestructure, RTC_FORMAT_BIN)!=HAL_OK){
		return HAL_ERROR;
	}

	datetime->year = sdatestructure.Year;
	datetime->month = sdatestructure.Month;
	datetime->date = sdatestructure.Date;
	datetime->day = sdatestructure.WeekDay;

	return HAL_OK;

}

/**
  * @brief  Configure the current time.
  * @param  TODO: dodělat :)
  * @retval None
  */
HAL_StatusTypeDef RTC_GetTime(TM_RTC_t* datetime){

	RTC_TimeTypeDef  stimestructure;
	RTC_DateTypeDef  sdatestructure;

	// musím vytáhnout datum i čas, jinak to správně nefunguje, nevim proč
	if(HAL_RTC_GetTime(&rtcHandle, &stimestructure, RTC_FORMAT_BIN)!=HAL_OK){
		return HAL_ERROR;
	}

	if(HAL_RTC_GetDate(&rtcHandle, &sdatestructure, RTC_FORMAT_BIN)!=HAL_OK){
		return HAL_ERROR;
	}

	datetime->hours = stimestructure.Hours;
	datetime->minutes = stimestructure.Minutes;
	datetime->seconds = stimestructure.Seconds;

	return HAL_OK;
}

TM_RTC_Result_t RTC_ParseDate(TM_RTC_t* datetime, char* command){

	// datum je očekáváno ve formátu DATE_15/10/13-2 (rok/měsíc/den-den_v_týdnu)

	char buf[3];
	int tmp;

	if((command[4] != '_') || (command[7] != '/') || (command[10] != '/') || (command[13] != '-')){
		return TM_RTC_Result_Error;
	}

	strncpy(buf, command+5, 2);
	buf[2] = 0x00;
	tmp = atoi(buf);
	if(tmp>99) {
		return TM_RTC_Result_Error;
	} else {
		datetime->year = tmp;
	}

	strncpy(buf, command+8, 2);
	buf[2] = 0x00;
	tmp = atoi(buf);
	if(tmp>12) {
		return TM_RTC_Result_Error;
	} else {
		datetime->month = tmp;
	}

	strncpy(buf, command+11, 2);
	buf[2] = 0x00;
	tmp = atoi(buf);
	if(tmp>31) {
		return TM_RTC_Result_Error;
	} else {
		datetime->date = tmp;
	}

	strncpy(buf, command+14, 1);
	buf[1] = 0x00;
	tmp = atoi(buf);
	if(tmp>7) {
		return TM_RTC_Result_Error;
	} else {
		datetime->day = tmp;
	}

	return TM_RTC_Result_Ok;

}

TM_RTC_Result_t RTC_ParseTime(TM_RTC_t* datetime, char* command){

	// čas je očekáván ve formátu TIME_11:04:31

	char buf[3];
	int tmp;

	if((command[4] != '_') || (command[7] != ':') || (command[10] != ':')){
		return TM_RTC_Result_Error;
	}

	strncpy(buf, command+5, 2);
	buf[2] = 0x00;
	tmp = atoi(buf);
	if(tmp>23) {
		return TM_RTC_Result_Error;
	} else {
		datetime->hours = tmp;
	}

	strncpy(buf, command+8, 2);
	buf[2] = 0x00;
	tmp = atoi(buf);
	if(tmp>60) {
		return TM_RTC_Result_Error;
	} else {
		datetime->minutes = tmp;
	}

	strncpy(buf, command+11, 2);
	buf[2] = 0x00;
	tmp = atoi(buf);
	if(tmp>60) {
		return TM_RTC_Result_Error;
	} else {
		datetime->seconds = tmp;
	}

	return TM_RTC_Result_Ok;
}


TM_RTC_Result_t TM_RTC_DateToString(TM_RTC_t* datetime, char* pcText){

	if((datetime == NULL) || (pcText == NULL)){
		return 1;
	}

	sprintf(pcText, "%02d/%02d/%02d", datetime->date, datetime->month, datetime->year);
	return 0;
}

TM_RTC_Result_t TM_RTC_TimeToString(TM_RTC_t* datetime, char* pcText){

	if((datetime == NULL) || (pcText == NULL)){
		return 1;
	}

	sprintf(pcText, "%02d:%02d:%02d", datetime->hours, datetime->minutes, datetime->seconds );
	return 0;
}



/**
  * @brief  This function is executed in case of error occurrence.
  * @param  None
  * @retval None
  */
void Error_RTC(void){

}

