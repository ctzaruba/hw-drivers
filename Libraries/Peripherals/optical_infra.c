/**
  ******************************************************************************
  * File Name          : optical_infra.c
  * Description        : This file provides general functions for optical sensor 
  ******************************************************************************/

#include "stm32l1xx_hal.h"     
#include "optical_infra.h"

// private variables for optical sensor {infra OFF value, infra ON value}
__IO uint32_t	optical_tmp[2] = {0,0}; // promìnná, do které se postupnì pøièítají prùmìrované hodnoty
__IO uint16_t	optical_new[2] = {0,0}; // aktuální namìøený vzorek z IRDA
__IO uint8_t 	optical_cnt[2] = {0,0}; // kolikátá hodnota se zrovna naèítá a prùmìruje
__IO uint32_t 	optical_avg[2] = {0,0}; // pokud je nenulové, tak mám novou získanou hodnotu

/**
  * @brief ADC MSP initialization
  *        This function configures the hardware resources used in this example:
  *          - Enable clock of ADC peripheral
  *          - Configure the GPIO associated to the peripheral channels
  *          - Configure the DMA associated to the peripheral
  *          - Configure the NVIC associated to the peripheral interruptions
  * @param hadc: ADC handle pointer
  * @retval None
  */
void HAL_ADC_MspInit(ADC_HandleTypeDef *hadc)
{
  GPIO_InitTypeDef          GPIO_InitStruct;
  static DMA_HandleTypeDef  DmaHandle;
  RCC_OscInitTypeDef        RCC_OscInitStructure;

  /*##-1- Enable peripherals and GPIO Clocks #################################*/
  /* Enable clock of GPIO associated to the peripheral channels */
  ADCx_CHANNELa_GPIO_CLK_ENABLE();

  /* Enable clock of ADCx peripheral */
  ADCx_CLK_ENABLE();

  /* Note: STM32L1 ADC is using a dedicated asynchronous clock derived        */
  /*       from HSI RC oscillator 16MHz.                                      */
  /*       The clock source has to be enabled at RCC top level using function */
  /*       "HAL_RCC_OscConfig()" (see comments in stm32l1_hal_adc.c header)   */

  /* Enable asynchronous clock source of ADCx */
  HAL_RCC_GetOscConfig(&RCC_OscInitStructure);
  RCC_OscInitStructure.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStructure.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStructure.HSIState = RCC_HSI_ON;
  HAL_RCC_OscConfig(&RCC_OscInitStructure);

  /* Enable clock of DMA associated to the peripheral */
  ADCx_DMA_CLK_ENABLE();

  /*##-2- Configure peripheral GPIO ##########################################*/
  /* Configure GPIO pin of the selected ADC channel */
  GPIO_InitStruct.Pin = ADCx_CHANNELa_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(ADCx_CHANNELa_GPIO_PORT, &GPIO_InitStruct);

  /*##-3- Configure the DMA streams ##########################################*/
  /* Configure DMA parameters */
  DmaHandle.Instance = ADCx_DMA;

  DmaHandle.Init.Direction           = DMA_PERIPH_TO_MEMORY;
  DmaHandle.Init.PeriphInc           = DMA_PINC_DISABLE;
  DmaHandle.Init.MemInc              = DMA_MINC_ENABLE;
  DmaHandle.Init.PeriphDataAlignment = DMA_PDATAALIGN_HALFWORD;   /* Transfer from ADC by half-word to match with ADC resolution 10 or 12 bits */
  DmaHandle.Init.MemDataAlignment    = DMA_MDATAALIGN_HALFWORD;   /* Transfer to memory by half-word to match with buffer variable type: half-word */
  DmaHandle.Init.Mode                = DMA_CIRCULAR;
  DmaHandle.Init.Priority            = DMA_PRIORITY_HIGH;

  /* Deinitialize  & Initialize the DMA for new transfer */
  HAL_DMA_DeInit(&DmaHandle);
  HAL_DMA_Init(&DmaHandle);

  /* Associate the initialized DMA handle to the ADC handle */
  __HAL_LINKDMA(hadc, DMA_Handle, DmaHandle);

  /*##-4- Configure the NVIC #################################################*/

  /* NVIC configuration for DMA interrupt (transfer completion or error) */
  /* Priority: high-priority */
  HAL_NVIC_SetPriority(ADCx_DMA_IRQn, 1, 0);
  HAL_NVIC_EnableIRQ(ADCx_DMA_IRQn);


  /* NVIC configuration for ADC interrupt */
  /* Priority: high-priority */
  HAL_NVIC_SetPriority(ADCx_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(ADCx_IRQn);
}

/**
  * @brief ADC MSP de-initialization
  *        This function frees the hardware resources used in this example:
  *          - Disable clock of ADC peripheral
  *          - Revert GPIO associated to the peripheral channels to their default state
  *          - Revert DMA associated to the peripheral to its default state
  *          - Revert NVIC associated to the peripheral interruptions to its default state
  * @param hadc: ADC handle pointer
  * @retval None
  */
void HAL_ADC_MspDeInit(ADC_HandleTypeDef *hadc)
{
  /*##-1- Reset peripherals ##################################################*/
  ADCx_FORCE_RESET();
  ADCx_RELEASE_RESET();

  /*##-2- Disable peripherals and GPIO Clocks ################################*/
  /* De-initialize GPIO pin of the selected ADC channel */
  HAL_GPIO_DeInit(ADCx_CHANNELa_GPIO_PORT, ADCx_CHANNELa_PIN);

  /*##-3- Disable the DMA streams ############################################*/
  /* De-Initialize the DMA associated to the peripheral */
  if(hadc->DMA_Handle != NULL)
  {
    HAL_DMA_DeInit(hadc->DMA_Handle);
  }
  /*##-4- Disable the NVIC ###################################################*/
  /* Disable the NVIC configuration for DMA interrupt */
  HAL_NVIC_DisableIRQ(ADCx_DMA_IRQn);

  /* Disable the NVIC configuration for ADC interrupt */
  HAL_NVIC_DisableIRQ(ADCx_IRQn);
}

/**
  * @brief TIM MSP initialization
  *        This function configures the hardware resources used in this example:
  *          - Enable clock of peripheral
  * @param htim: TIM handle pointer
  * @retval None
  */
void HAL_TIM_Base_MspInit(TIM_HandleTypeDef *htim)
{
  /* TIM peripheral clock enable */
  TIMx_CLK_ENABLE();
}

/**
  * @brief TIM MSP de-initialization
  *        This function frees the hardware resources used in this example:
  *          - Disable clock of peripheral
  * @param htim: TIM handle pointer
  * @retval None
  */
void HAL_TIM_Base_MspDeInit(TIM_HandleTypeDef *htim)
{
  /*##-1- Reset peripherals ##################################################*/
  TIMx_FORCE_RESET();
  TIMx_RELEASE_RESET();
}

 /**
   * @brief  TIM configuration
   * @param  None
   * @retval None
   */
 static void Infra_TIM_Config(TIM_HandleTypeDef *timHandle)
 {
   TIM_MasterConfigTypeDef sMasterConfig;

   /* Time Base configuration */
   timHandle->Instance = TIM2;

   /* Configure timer frequency */
   /* Note: Setting of timer prescaler to 489 to increase the maximum range    */
   /*       of the timer, to fit within timer range of 0xFFFF.                 */
   /*       Setting of reload period to SysClk/489 to maintain a base          */
   /*       frequency of 1us.                                                  */
   /*       With SysClk set to 32MHz, timer frequency (defined by label        */
   /*       TIMER_FREQUENCY_HZ range) is min=1Hz, max=32.719kHz.               */
   /* Note: Timer clock source frequency is retrieved with function            */
   /*       HAL_RCC_GetPCLK1Freq().                                            */
   /*       Alternate possibility, depending on prescaler settings:            */
   /*       use variable "SystemCoreClock" holding HCLK frequency, updated by  */
   /*       function HAL_RCC_ClockConfig().                                    */
   timHandle->Init.Period = ((HAL_RCC_GetPCLK1Freq() / (489 * TIMER_FREQUENCY_HZ)) - 1);
   timHandle->Init.Prescaler = (489-1);
   timHandle->Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
   timHandle->Init.CounterMode = TIM_COUNTERMODE_UP;

   if (HAL_TIM_Base_Init(&timHandle) != HAL_OK)
   {
     /* Timer initialization Error */
     Infra_Error_Handler();
   }

   /* Timer TRGO selection */
   sMasterConfig->MasterOutputTrigger = TIM_TRGO_UPDATE;
   sMasterConfig->MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;

   if (HAL_TIMEx_MasterConfigSynchronization(&timHandle, &sMasterConfig) != HAL_OK)
   {
     /* Timer TRGO selection Error */
     Infra_Error_Handler();
   }

 }


/**
   * @brief  ADC configuration
   * @param  None
   * @retval None
   */
 static void Infra_ADC_Config(ADC_HandleTypeDef *adcHandle)
 {
	  ADC_ChannelConfTypeDef   sConfig;

	  /* Configuration of ADCx init structure: ADC parameters and regular group */
	  adcHandle->Instance = ADCx;

	  adcHandle->Init.ClockPrescaler        = ADC_CLOCK_ASYNC_DIV4;
	  adcHandle->Init.Resolution            = ADC_RESOLUTION_12B;
	  adcHandle->Init.DataAlign             = ADC_DATAALIGN_RIGHT;
	  adcHandle->Init.ScanConvMode          = DISABLE;                       /* Sequencer disabled (ADC conversion on only 1 channel: channel set on rank 1) */
	  adcHandle->Init.EOCSelection          = ADC_EOC_SEQ_CONV;
	  adcHandle->Init.LowPowerAutoWait      = ADC_AUTOWAIT_DISABLE;
	  adcHandle->Init.LowPowerAutoPowerOff  = ADC_AUTOPOWEROFF_DISABLE;
	  adcHandle->Init.ChannelsBank          = ADC_CHANNELS_BANK_A;
	  adcHandle->Init.ContinuousConvMode    = DISABLE;                       /* Continuous mode disabled to have only 1 conversion at each conversion trig */
	  adcHandle->Init.NbrOfConversion       = 1;                             /* Parameter discarded because sequencer is disabled */
	  adcHandle->Init.DiscontinuousConvMode = DISABLE;                       /* Parameter discarded because sequencer is disabled */
	  adcHandle->Init.NbrOfDiscConversion   = 1;                             /* Parameter discarded because sequencer is disabled */
	  adcHandle->Init.ExternalTrigConv      = ADC_EXTERNALTRIGCONV_Tx_TRGO;  /* Trig of conversion start done by external event */
	  adcHandle->Init.ExternalTrigConvEdge  = ADC_EXTERNALTRIGCONVEDGE_RISING;
	  adcHandle->Init.DMAContinuousRequests = ENABLE;

	  if (HAL_ADC_Init(&adcHandle) != HAL_OK)
	  {
	    /* ADC initialization error */
	    Infra_Error_Handler();
	  }

	  /* Configuration of channel on ADCx regular group on sequencer rank 1 */
	  /* Note: Considering IT occurring after each number of                      */
	  /*       "ADCCONVERTEDVALUES_BUFFER_SIZE"  ADC conversions (IT by DMA end   */
	  /*       of transfer), select sampling time and ADC clock with sufficient   */
	  /*       duration to not create an overhead situation in IRQHandler.        */
	  sConfig->Channel      = ADCx_CHANNELa;
	  sConfig->Rank         = ADC_REGULAR_RANK_1;
	  sConfig->SamplingTime = ADC_SAMPLETIME_48CYCLES ;// default 96

	  if (HAL_ADC_ConfigChannel(&adcHandle, &sConfig) != HAL_OK)
	  {
	    /* Channel Configuration Error */
	    Infra_Error_Handler();
	  }

 }

 /**
   * @brief  Conversion complete callback in non blocking mode, infra ON value is measured 
   * @param  AdcHandle : AdcHandle handle
   * @note   This example shows a simple way to report end of conversion
   *         and get conversion result. You can add your own implementation.
   * @retval None
   */
 void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *AdcHandle)
 {

	 // zrovna se zmìøila intenzita pøi zapnuté IRDA
	 optical_tmp[1] += (uint16_t) optical_new[1];

	 optical_cnt[1]++;

	 if(optical_cnt[1]==32){
		 optical_tmp[1]/=32;
		 optical_avg[1] = optical_tmp[1];
		 optical_cnt[1] = 0;
		 optical_tmp[1] = 0;
	 }

	 // disable infra LED
	 BSP_PIN_Reset(PIN_PB14);

 }

 /**
   * @brief  Conversion DMA half-transfer callback in non blocking mode, infra OFF value is measured 
   * @param  hadc: ADC handle
   * @retval None
   */
 void HAL_ADC_ConvHalfCpltCallback(ADC_HandleTypeDef* hadc)
 {
	 // zrovna se zmìøila intenzita pøi vypnuté IRDA
	 optical_tmp[0] += (uint16_t) optical_new[0];

	 optical_cnt[0]++;

	 if(optical_cnt[0]==32){
		 optical_tmp[0]/=32;
		 optical_avg[0] = optical_tmp[0];
		 optical_cnt[0] = 0;
		 optical_tmp[0] = 0;
	 }

	 // enable infra LED
	 BSP_PIN_Set(PIN_PB14);

 }

 /**
   * @brief  ADC error callback in non blocking mode
   * 		(ADC conversion with interruption or transfer by DMA)
   * @param  hadc: ADC handle
   * @retval None
   */
 void HAL_ADC_ErrorCallback(ADC_HandleTypeDef *hadc)
 {
   // In case of ADC error, call main error handler
   Error_Handler();
 }

 /**
   * @brief  This function is executed in case of error occurrence.
   * @param  None
   * @retval None
   */
 __weak static void Infra_Error_Handler(void)
 {
 	while(1)
 	{

 	}
 }
