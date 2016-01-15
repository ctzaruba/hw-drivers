/**
  ******************************************************************************
  * File Name          : optical_infra.c
  * Description        : This file provides functions for optical sensor 
  ******************************************************************************/

#ifndef __OPTICAL_INFRA_H
#define __OPTICAL_INFRA_H

#ifdef __cplusplus
 extern "C" {
#endif

 /* Definition of ADCx clock resources */
 #define ADCx                            ADC1
 #define ADCx_CLK_ENABLE()               __HAL_RCC_ADC1_CLK_ENABLE()

 #define ADCx_FORCE_RESET()              __HAL_RCC_ADC1_FORCE_RESET()
 #define ADCx_RELEASE_RESET()            __HAL_RCC_ADC1_RELEASE_RESET()

 /* Definition of ADCx channels */
 #define ADCx_CHANNELa                   ADC_CHANNEL_4

 /* Definition of ADCx channels pins */
 #define ADCx_CHANNELa_GPIO_CLK_ENABLE() __HAL_RCC_GPIOA_CLK_ENABLE()
 #define ADCx_CHANNELa_GPIO_PORT         GPIOA
 #define ADCx_CHANNELa_PIN               GPIO_PIN_4
 #define ADCx_CHANNELb_GPIO_CLK_ENABLE() __HAL_RCC_GPIOA_CLK_ENABLE()
 #define ADCx_CHANNELb_GPIO_PORT         GPIOA
 #define ADCx_CHANNELb_PIN               GPIO_PIN_5

 /* Definition of ADCx DMA resources */
 #define ADCx_DMA_CLK_ENABLE()           __HAL_RCC_DMA1_CLK_ENABLE()
 #define ADCx_DMA                        DMA1_Channel1

 #define ADCx_DMA_IRQn                   DMA1_Channel1_IRQn
 #define ADCx_DMA_IRQHandler             DMA1_Channel1_IRQHandler

 /* Definition of ADCx NVIC resources */
 #define ADCx_IRQn                       ADC1_IRQn
 #define ADCx_IRQHandler                 ADC1_IRQHandler

 // timer for ADC
 #define TIMx                            TIM2
 #define TIMx_CLK_ENABLE()               __HAL_RCC_TIM2_CLK_ENABLE()

 #define TIMx_FORCE_RESET()              __HAL_RCC_TIM2_FORCE_RESET()
 #define TIMx_RELEASE_RESET()            __HAL_RCC_TIM2_RELEASE_RESET()

 #define ADC_EXTERNALTRIGCONV_Tx_TRGO    ADC_EXTERNALTRIGCONV_T2_TRGO

 #define TIMER_FREQUENCY_HZ             ((uint32_t)1000)    /* Timer frequency (unit: Hz). With SysClk set to 32MHz, timer frequency TIMER_FREQUENCY_HZ range is min=1Hz, max=32.719kHz. */
 #define ADCCONVERTEDVALUES_BUFFER_SIZE   2    /* Size of array aADCxConvertedValues[] */

   
#ifdef __cplusplus
}
#endif

#endif /* __OPTICAL_INFRA_H */
