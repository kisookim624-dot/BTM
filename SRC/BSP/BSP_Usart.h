/**
  ******************************************************************************
  * @file    BSP_Usart.h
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
/************************************************ include Start ***********************************************/
#include "main.h"
#include "APP_Usart.h"
/************************************************ include End ***********************************************/

/************************************************ Defines Start ***********************************************/
#define USART1_PreemptPriority 			 5	/* USART1 Global Interrupt */
#define UART4_PreemptPriority			 3	  /*!< UART4 global Interrupt											 */
#define UART8_PreemptPriority			 3	  /*!< UART8 global interrupt											 */
/************************************************ Defines End ***********************************************/

/************************************************ External Variable Start ***********************************************/
extern UART_HandleTypeDef huart1;
extern UART_HandleTypeDef huart4;
extern UART_HandleTypeDef huart8;
extern uint8_t bufReady;
/************************************************ External Variable End ***********************************************/

/************************************************ External Functions Start ***********************************************/
extern void BSP_USART1_Init(void);
extern void BSP_USART4_Init(void);
extern void BSP_USART8_Init(void);

extern void DBGPushData(uint8_t ch);
extern void MprintfSendByteINT(void);
extern void Bsp_USART1_Send(uint8_t DataArray[], uint32_t count);
extern void BSP_USART_SendData (UART_HandleTypeDef *huart, uint8_t *data, uint8_t size);
/************************************************ External Functions End ***********************************************/

