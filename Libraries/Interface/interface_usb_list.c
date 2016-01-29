/**
  ******************************************************************************
  * @file    interface_usb_list.c
  * @author  Ing. Martin Borýsek
  * @version v 1.0.0
  * @date    15.10. 2015
  * @brief   Source file for USBD CDC interface
  ******************************************************************************/

#include "main.h"
#include "stdio.h"
#include "interface_usb_list.h"
//#include "rs485.h"
#include "msg.h"
#include "dev.h"
#include "crlf.h"

#define APP_RX_DATA_SIZE  100
#define APP_TX_DATA_SIZE  100

// tyto proměnné jsou tu jenom aby ve výchozím stavu mohlo USB při příjmu/odeslání kam sypat data, než to v aplikaci nastavím jinak
uint8_t UserRxBufferFS[APP_RX_DATA_SIZE];

/* Send Data over USB CDC are stored in this buffer       */
uint8_t UserTxBufferFS[APP_TX_DATA_SIZE];

// USB timer se volá každou milisekundu a odesílá data přes USB
TIM_HandleTypeDef    timUSB;

// handler pro USB zařízení
USBD_HandleTypeDef  *hUsbDevice_0;
extern USBD_HandleTypeDef hUsbDeviceFS;

/** @defgroup USBD_CDC_Private_FunctionPrototypes
  * @{
  */
static int8_t CDC_Init_FS     (void);
static int8_t CDC_DeInit_FS   (void);
static int8_t CDC_Control_FS  (uint8_t cmd, uint8_t* pbuf, uint16_t length);
static int8_t CDC_Receive_FS  (uint8_t* pbuf, uint32_t *Len);

static void TIM_Config(void);

USBD_CDC_ItfTypeDef USBD_Interface_fops_FS =
{
  CDC_Init_FS,
  CDC_DeInit_FS,
  CDC_Control_FS,
  CDC_Receive_FS
};

/*
extern list_t usbIncommingList;
extern list_t usbOutcommingList;
*/

/**
  * @brief  CDC_Itf_Init
  *         Initializes the CDC media low layer
  * @param  None
  * @retval Result of the opeartion: USBD_OK if all operations are OK else USBD_FAIL
  */
static int8_t CDC_Init_FS(void)
{

  hUsbDevice_0 = &hUsbDeviceFS;

  /*##-3- Configure the TIM Base generation  #################################*/
  TIM_Config();


  if(HAL_TIM_Base_Start_IT(&timUSB) != HAL_OK)
  {
	// TODO: ošetřit
    //Error_Handler();
  }


  // todo: tady s tím něco udělat
  USBD_CDC_SetTxBuffer(hUsbDevice_0, UserTxBufferFS, 0);
  USBD_CDC_SetRxBuffer(hUsbDevice_0, UserRxBufferFS);
  return (USBD_OK);
}

/**
  * @brief  CDC_DeInit_FS
  *         DeInitializes the CDC media low layer
  * @param  None
  * @retval Result of the operation: USBD_OK if all operations are OK else USBD_FAIL
  */
static int8_t CDC_DeInit_FS(void)
{
  /* USER CODE BEGIN 4 */ 
  return (USBD_OK);
  /* USER CODE END 4 */ 
}

/**
  * @brief  CDC_Control_FS
  *         Manage the CDC class requests
  * @param  cmd: Command code            
  * @param  pbuf: Buffer containing command data (request parameters)
  * @param  length: Number of data to be sent (in bytes)
  * @retval Result of the operation: USBD_OK if all operations are OK else USBD_FAIL
  */
static int8_t CDC_Control_FS  (uint8_t cmd, uint8_t* pbuf, uint16_t length)
{ 
  /* USER CODE BEGIN 5 */
  switch (cmd)
  {
  case CDC_SEND_ENCAPSULATED_COMMAND:
 
    break;

  case CDC_GET_ENCAPSULATED_RESPONSE:
 
    break;

  case CDC_SET_COMM_FEATURE:
 
    break;

  case CDC_GET_COMM_FEATURE:

    break;

  case CDC_CLEAR_COMM_FEATURE:

    break;

  /*******************************************************************************/
  /* Line Coding Structure                                                       */
  /*-----------------------------------------------------------------------------*/
  /* Offset | Field       | Size | Value  | Description                          */
  /* 0      | dwDTERate   |   4  | Number |Data terminal rate, in bits per second*/
  /* 4      | bCharFormat |   1  | Number | Stop bits                            */
  /*                                        0 - 1 Stop bit                       */
  /*                                        1 - 1.5 Stop bits                    */
  /*                                        2 - 2 Stop bits                      */
  /* 5      | bParityType |  1   | Number | Parity                               */
  /*                                        0 - None                             */
  /*                                        1 - Odd                              */ 
  /*                                        2 - Even                             */
  /*                                        3 - Mark                             */
  /*                                        4 - Space                            */
  /* 6      | bDataBits  |   1   | Number Data bits (5, 6, 7, 8 or 16).          */
  /*******************************************************************************/
  case CDC_SET_LINE_CODING:   
	
    break;

  case CDC_GET_LINE_CODING:     

    break;

  case CDC_SET_CONTROL_LINE_STATE:

    break;

  case CDC_SEND_BREAK:
 
    break;    
    
  default:
    break;
  }

  return (USBD_OK);
  /* USER CODE END 5 */
}

/**
  * @brief  CDC_Itf_DataRx
  *         Data received over USB OUT endpoint are sent over CDC interface
  *         through this function.
  * @param  Buf: Buffer of data to be transmitted
  * @param  Len: Number of data received (in bytes)
  * @retval Result of the opeartion: USBD_OK if all operations are OK else USBD_FAIL
  */
static int8_t CDC_Receive_FS (uint8_t* Buf, uint32_t *Len)
{

	// TODO: následující 2 řádky
	uint32_t len = 0;
	len = *Len;

	crlf((char*)Buf, &len, CRLF_REMOVE);

	// z USB přišla zpráva, tak se uloží do bufferu ke zpracování
	//msgListAdd(usbIncommingList, 0, (char*)Buf, len, PRIORITY_NORMAL);
	msgListAdd(ITF_USB0, DIR_IN, (char*)Buf, len);

	// znovu přepnu USB do režimu čtení packetu
	USBD_CDC_ReceivePacket(hUsbDevice_0);

	return (USBD_OK);
}

// TODO: oddělit timer do vlastního souboru a vyrobit funkci CDC_Transmit_FS

/**
  * @brief  TIM period elapsed callback
  * @param  htim: TIM handle
  * @retval None
  */

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{

	BSP_LED_Toggle(GREEN1);

	//uint8_t result = USBD_OK;
	char msg[100];
	//char* msg;
	//uint8_t itfNum = 0;
	uint32_t len = 0;

	if(msgListGetFromItf(ITF_USB0, DIR_OUT, msg, &len)!=MSG_LIST_EMPTY){

		USBD_CDC_SetTxBuffer(hUsbDevice_0, (uint8_t*)msg, len);
		USBD_CDC_TransmitPacket(hUsbDevice_0);

	}
}

/**
  * @brief  TIM_Config: Configure TIMx timer
  * @param  None.
  * @retval None.
  */
static void TIM_Config(void)
{
	uint32_t uwPrescalerValue = 0;
	uwPrescalerValue = (uint32_t)((SystemCoreClock/2)/ 10000) - 1;

  /* Set TIMx instance */
  timUSB.Instance = TIMx;

  /* Initialize TIM3 peripheral as follows:
       + Period = 10000 - 1
       + Prescaler = ((SystemCoreClock/2)/10000) - 1
       + ClockDivision = 0
       + Counter direction = Up
  */
  //timUSB.Init.Period = (CDC_POLLING_INTERVAL) - 1;
  timUSB.Init.Period = (CDC_POLLING_INTERVAL*10) - 1;
  //timUSB.Init.Prescaler = 50; // default 84-1
  timUSB.Init.Prescaler = uwPrescalerValue; // default 84-1

  timUSB.Init.ClockDivision = 0;
  timUSB.Init.CounterMode = TIM_COUNTERMODE_UP;
  //timUSB.Init.RepetitionCounter = 0; // přidáno

  if(HAL_TIM_Base_Init(&timUSB) != HAL_OK)
  {
    /* Initialization Error */
	// TODO: ošetřit
    //Error_Handler();
  }

  TIMx_CLK_ENABLE();
  HAL_NVIC_SetPriority(TIMx_IRQn, 5, 0);
  HAL_NVIC_EnableIRQ(TIMx_IRQn);

}
