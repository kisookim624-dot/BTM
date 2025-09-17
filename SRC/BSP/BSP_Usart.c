/**
  ******************************************************************************
  * @file    BSP_Usart.c 
  * @author  Ki Soo, Kim
  * @email	 kskim@csin.kr
  * @version V0.1
  * @date    9-Sep-2025
  * @brief   Usart BSP 
  ******************************************************************************
  * @attention
  *		V0.1		initial version
  *
  ******************************************************************************
  */
/************************************************ Include Start ***********************************************/
#include "main.h"
#include "BSP_Usart.h"
#include "APP_Usart.h"
#include "APP_I2c.h"
#include "MemLib.h"
#include "msg.h"
/************************************************ Include End ***********************************************/

/************************************************ Define Start ***********************************************/
#define USART_STATUS_REG    ISR
#define USART_WRITE_DATA(USARTx, data)      ((USARTx)->TDR = (data))

/* Wait for TX empty */
#define USART_TXEMPTY(USARTx)               ((USARTx)->USART_STATUS_REG & UART_FLAG_TXE)
#define USART_WAIT(USARTx)                  while (USART_TXEMPTY(USARTx) == 0U){}
/************************************************ Define End ***********************************************/

/************************************************ Variable Start ***********************************************/
UART_HandleTypeDef huart1;
UART_HandleTypeDef huart4;
UART_HandleTypeDef huart8;

uint8_t bufReady = 0;
/************************************************ Variable End ***********************************************/

/************************************************ Functions Start ***********************************************/
/************************************************ Functions End ***********************************************/

/************************************************ APP Usart Control Logic Start ***********************************************/
/*---------------------------------------------------------------------------
|  FUNCTIONS  : BSP_USART1_Init
|  BRIEF      : BSP Usart1 Init Function
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void BSP_USART1_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	
	__GPIOA_CLK_ENABLE();
	__USART1_CLK_ENABLE();
	
	GPIO_InitStruct.Pin       = GPIO_PIN_9 | GPIO_PIN_10;
	GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
	GPIO_InitStruct.Pull      = GPIO_PULLUP;
	GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_HIGH;
	GPIO_InitStruct.Alternate = GPIO_AF7_USART1;
	HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
	
	HAL_NVIC_SetPriority(USART1_IRQn, USART1_PreemptPriority, 0);
	HAL_NVIC_EnableIRQ(USART1_IRQn);
	
	huart1.Instance        = USART1;
	huart1.Init.BaudRate   = 115200;
	huart1.Init.WordLength = UART_WORDLENGTH_8B;
	huart1.Init.StopBits   = UART_STOPBITS_1;
	huart1.Init.Parity     = UART_PARITY_NONE;
	huart1.Init.HwFlowCtl  = UART_HWCONTROL_NONE;
	huart1.Init.Mode       = UART_MODE_TX_RX;
	huart1.Init.OverSampling   = UART_OVERSAMPLING_16;
	huart1.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
	
	if(HAL_UART_DeInit(&huart1) != HAL_OK)
	{
		while(1);
	}
	if(HAL_UART_Init(&huart1) != HAL_OK) 
	{
		while(1);
	}
	__HAL_UART_ENABLE_IT(&huart1, UART_IT_RXNE);
	__HAL_UART_ENABLE_IT(&huart1, UART_IT_PE);
	__HAL_UART_ENABLE_IT(&huart1, UART_IT_ERR);	
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : BSP_USART4_Init
|  BRIEF      : BSP Usart4 Init Function(DEC)
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void BSP_USART4_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	
	__GPIOA_CLK_ENABLE();
	__UART4_CLK_ENABLE();
	
	GPIO_InitStruct.Pin       = GPIO_PIN_0 | GPIO_PIN_1;
	GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
	GPIO_InitStruct.Pull      = GPIO_PULLUP;
	GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_VERY_HIGH;
	GPIO_InitStruct.Alternate = GPIO_AF8_UART4;
	HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
	HAL_NVIC_SetPriority(UART4_IRQn, UART4_PreemptPriority, 0);
	HAL_NVIC_EnableIRQ(UART4_IRQn);

	huart4.Instance        = UART4;
	huart4.Init.BaudRate   = 115200;
	huart4.Init.WordLength = UART_WORDLENGTH_8B;
	huart4.Init.StopBits   = UART_STOPBITS_1;
	huart4.Init.Parity     = UART_PARITY_NONE;
	huart4.Init.HwFlowCtl  = UART_HWCONTROL_NONE;
	huart4.Init.Mode       = UART_MODE_TX_RX;
	huart4.Init.OverSampling   = UART_OVERSAMPLING_16;
	huart4.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
	
	if(HAL_UART_DeInit(&huart4) != HAL_OK)
	{
		while(1);
	}
	if(HAL_UART_Init(&huart4) != HAL_OK)
	{
		while(1);
	}
	/* HAL UART RX Interrupt Enable */
	__HAL_UART_ENABLE_IT(&huart4,UART_IT_RXNE);
	__HAL_UART_ENABLE_IT(&huart4,UART_IT_PE);
	__HAL_UART_ENABLE_IT(&huart4,UART_IT_ERR);
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : BSP_USART8_Init
|  BRIEF      : BSP Usart8 Init Function(SPARE)
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void BSP_USART8_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	
	__GPIOJ_CLK_ENABLE();
	__UART8_CLK_ENABLE();
	
	GPIO_InitStruct.Pin       = GPIO_PIN_8 | GPIO_PIN_9;
	GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
	GPIO_InitStruct.Pull      = GPIO_PULLUP;
	GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_VERY_HIGH;
	GPIO_InitStruct.Alternate = GPIO_AF8_UART8;
	HAL_GPIO_Init(GPIOJ, &GPIO_InitStruct);
	
	HAL_NVIC_SetPriority(UART8_IRQn, UART8_PreemptPriority, 0);
	HAL_NVIC_EnableIRQ(UART8_IRQn);
	
	huart8.Instance        = UART8;
	huart8.Init.BaudRate   = 115200;
	huart8.Init.WordLength = UART_WORDLENGTH_8B;
	huart8.Init.StopBits   = UART_STOPBITS_1;
	huart8.Init.Parity     = UART_PARITY_NONE;
	huart8.Init.HwFlowCtl  = UART_HWCONTROL_NONE;
	huart8.Init.Mode       = UART_MODE_TX_RX;
	huart8.Init.OverSampling   = UART_OVERSAMPLING_16;
	huart8.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
	
	if(HAL_UART_DeInit(&huart8) != HAL_OK)
	{
		while(1);
	}
	if(HAL_UART_Init(&huart8) != HAL_OK)
	{
		while(1);
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : USART1_IRQHandler
|  BRIEF      : This function handles USART1 global interrupt.
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/  
void USART1_IRQHandler(void)
{
  uint8_t rdata = 0u;

  if( __HAL_UART_GET_IT(&huart1,UART_IT_RXNE))
  {	
    rdata = (uint8_t)(huart1.Instance->RDR);
    DBGPushData(rdata); // dbg_fwdn // uart isr // push data to uart buffer & set timeout (10ms)
  }
  if( __HAL_UART_GET_IT(&huart1,UART_IT_TXE))
  {
  	MprintfSendByteINT();
  }
  if( __HAL_UART_GET_IT(&huart1,UART_IT_ORE))
  {
    //dprintf("UART1 Overrun ERROR!!\r\n");
  }   
  if( __HAL_UART_GET_IT(&huart1,UART_IT_NE))
  {
    //dprintf("UART1 Noise ERROR!!\r\n");
  }   
  if( __HAL_UART_GET_IT(&huart1,UART_IT_FE))
  {
    //dprintf("UART1 Framming ERROR!!\r\n");
  }   
  __HAL_UART_CLEAR_PEFLAG(&huart1);
  __HAL_UART_CLEAR_FEFLAG(&huart1);
  __HAL_UART_CLEAR_NEFLAG(&huart1);
  __HAL_UART_CLEAR_OREFLAG(&huart1);
  __HAL_UART_CLEAR_IDLEFLAG(&huart1);
  HAL_NVIC_ClearPendingIRQ(USART1_IRQn);

  HAL_UART_IRQHandler(&huart1);

}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : UART4_IRQHandler
|  BRIEF      : This function handles USART4 global interrupt.
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/  
void UART4_IRQHandler(void)
{
	static uint8_t rdata[DEC_RS422_RX_SIZE] = {0, };
	static uint8_t idx = 0;
	
	if( __HAL_UART_GET_IT(&huart4,UART_IT_RXNE))
	{
	  rdata[idx] = (uint8_t)(huart4.Instance->RDR);
	  idx++;
	  if(idx == DEC_RS422_RX_SIZE)
	  {
		 idx = 0;
	  }
	}
	if( __HAL_UART_GET_IT(&huart4,UART_IT_TXE))
	{
	  
	}
	if( __HAL_UART_GET_IT(&huart4,UART_IT_ORE))
	{
	  //dprintf("UART8 Overrun ERROR!!\r\n");
	}	
	if( __HAL_UART_GET_IT(&huart4,UART_IT_NE))
	{
	  //dprintf("UART8 Noise ERROR!!\r\n");
	}	
	if( __HAL_UART_GET_IT(&huart4,UART_IT_FE))
	{
	  //dprintf("UART8 Framming ERROR!!\r\n");
	}	
	
	__HAL_UART_CLEAR_PEFLAG(&huart4);
	__HAL_UART_CLEAR_FEFLAG(&huart4);
	__HAL_UART_CLEAR_NEFLAG(&huart4);
	__HAL_UART_CLEAR_OREFLAG(&huart4);
	__HAL_UART_CLEAR_IDLEFLAG(&huart4);
	HAL_NVIC_ClearPendingIRQ(UART4_IRQn);
	HAL_UART_IRQHandler(&huart4);

}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : UART8_IRQHandler
|  BRIEF      : This function handles USART8 global interrupt.
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/  
void UART8_IRQHandler(void)
{
  static uint8_t rdata[SPARE_RS422_RX_SIZE] = {0, };
  static uint8_t idx = 0;

  if( __HAL_UART_GET_IT(&huart8,UART_IT_RXNE))
  {	
    rdata[idx] = (uint8_t)(huart8.Instance->RDR);
    idx++;
    if(idx == SPARE_RS422_RX_SIZE)
    {
       Spare_Rs422_Rx_Msg_Put(rdata);
       idx = 0;
    }
  }
  if( __HAL_UART_GET_IT(&huart8,UART_IT_TXE))
  {
    
  }
  if( __HAL_UART_GET_IT(&huart8,UART_IT_ORE))
  {
    //dprintf("UART8 Overrun ERROR!!\r\n");
  }   
  if( __HAL_UART_GET_IT(&huart8,UART_IT_NE))
  {
    //dprintf("UART8 Noise ERROR!!\r\n");
  }   
  if( __HAL_UART_GET_IT(&huart8,UART_IT_FE))
  {
    //dprintf("UART8 Framming ERROR!!\r\n");
  }   

  __HAL_UART_CLEAR_PEFLAG(&huart8);
  __HAL_UART_CLEAR_FEFLAG(&huart8);
  __HAL_UART_CLEAR_NEFLAG(&huart8);
  __HAL_UART_CLEAR_OREFLAG(&huart8);
  __HAL_UART_CLEAR_IDLEFLAG(&huart8);
  HAL_NVIC_ClearPendingIRQ(UART8_IRQn);
  HAL_UART_IRQHandler(&huart8);
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : BUF_SetData
|  BRIEF      : BUF_SetData Function
|  PARAMETERS : ch
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void DBGPushData(uint8_t ch)
{
	BUF_SetData(&stUart1RxBuf,ch , 10U);
}

/*---------------------------------------------------------------------------
|  FUNCTIONS  : MprintfSendByteINT
|  BRIEF      : MprintfSendByteINT Function
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void MprintfSendByteINT(void)
{
	uint8_t ch =0U;
	
	if(BUF_GetData(&PrintfTxBuf,&ch) != 0U)
	{
		bufReady = 1;
		((huart1.Instance)->TDR = (ch));
	}
	else
	{
		bufReady = 0u;
		__HAL_UART_DISABLE_IT(&huart1,UART_IT_TXE);
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Bsp_USART1_Send
|  BRIEF      : Bsp_USART1_Send Function
|  PARAMETERS : DataArray[], count
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Bsp_USART1_Send(uint8_t DataArray[], uint32_t count)
{
	/* Go through entire data array */
	while ((count--) != 0U)
	{
		/* Wait to be ready, buffer empty */
		USART_WAIT(USART1);
		/* Send data */
		USART_WRITE_DATA(USART1, (uint16_t)(*DataArray++));
		/* Wait to be ready, buffer empty */
		USART_WAIT(USART1);
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : BSP_USART_SendData
|  BRIEF      : BSP_USART CH4, CH8 TX/RX Function
|  PARAMETERS : *huart[], *data, size
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void BSP_USART_SendData (UART_HandleTypeDef *huart, uint8_t *data, uint8_t size)
{
	
	if (huart->Instance == UART4)
	{
	   HAL_GPIO_WritePin(UART4_RTS_PORT, UART4_RTS_PIN, GPIO_PIN_SET);
	   HAL_UART_Transmit(&huart4, data, size , 1000);
	   HAL_GPIO_WritePin(UART4_RTS_PORT, UART4_RTS_PIN, GPIO_PIN_RESET);
	   I2C_LED_ON_OFF_Timer(I2C_LOC2, I2C_RS422_TX1, 30);
	}
	else if (huart->Instance == UART8)
	{

	}
}
/************************************************ APP Usart Control Logic End ***********************************************/

