/**
  ******************************************************************************
  * @file    BSP_Can.c 
  * @author  Ki Soo, Kim
  * @email	 kskim@csin.kr
  * @version V0.1
  * @date    9-Sep-2025
  * @brief   BSP CAN 
  ******************************************************************************
  * @attention
  *		V0.1		initial version
  *
  ******************************************************************************
  */
/************************************************ Include Start ***********************************************/
#include "main.h"
#include "BSP_Init.h"
#include "BSP_Can.h"
#include "APP_Can.h"
/************************************************ Include End ***********************************************/

/************************************************ Variable Start ***********************************************/
/* FD CAN CH1  */
FDCAN_HandleTypeDef   fd_hcan1;
static FDCAN_FilterTypeDef   fd_hcan1_filter;
static FDCAN_RxHeaderTypeDef fd_hcan1_rxheader;
/* FD CAN CH2  */
FDCAN_HandleTypeDef   fd_hcan2;
static FDCAN_FilterTypeDef   fd_hcan2_filter;
static FDCAN_RxHeaderTypeDef fd_hcan2_rxheader;
/* FD CAN CH3  */
FDCAN_HandleTypeDef   fd_hcan3;
static FDCAN_FilterTypeDef   fd_hcan3_filter;
static FDCAN_RxHeaderTypeDef fd_hcan3_rxheader;

FDCAN_TxHeaderTypeDef fd_hcan1_txheader;
FDCAN_TxHeaderTypeDef fd_hcan2_txheader;
FDCAN_TxHeaderTypeDef fd_hcan3_txheader;
/************************************************ Variable End ***********************************************/

/************************************************ Functions Start ***********************************************/
/************************************************ Functions End ***********************************************/

/************************************************ BSP CAN Logic Start ***********************************************/
/*---------------------------------------------------------------------------
|  FUNCTIONS  : BSP_CAN1_Init
|  BRIEF      : Can CH1 Init Function
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void BSP_CAN1_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	RCC_PeriphCLKInitTypeDef RCC_PeriphCLKInitStruct;
	
	__HAL_RCC_GPIOA_CLK_ENABLE();
	__HAL_RCC_FDCAN_CLK_ENABLE();
	
	GPIO_InitStruct.Pin       = GPIO_PIN_11 | GPIO_PIN_12;
	GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
	GPIO_InitStruct.Pull      = GPIO_PULLUP;
	GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_VERY_HIGH;
	GPIO_InitStruct.Alternate = GPIO_AF9_FDCAN1;
	HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

	RCC_PeriphCLKInitStruct.PeriphClockSelection = RCC_PERIPHCLK_FDCAN;
	RCC_PeriphCLKInitStruct.FdcanClockSelection = RCC_FDCANCLKSOURCE_PLL2;
	CLK_pll2(&RCC_PeriphCLKInitStruct.PLL2);
	CLK_pll3(&RCC_PeriphCLKInitStruct.PLL3);
	HAL_RCCEx_PeriphCLKConfig(&RCC_PeriphCLKInitStruct);

	HAL_NVIC_SetPriority(FDCAN1_IT0_IRQn, 2, 0);
	//HAL_NVIC_SetPriority(FDCAN1_IT1_IRQn, 2, 0);
	HAL_NVIC_EnableIRQ(FDCAN1_IT0_IRQn);
	//HAL_NVIC_EnableIRQ(FDCAN1_IT1_IRQn);
	
	// Bit time configuration:
	// Bit time parameter         | Nominal      |  Data
	// ---------------------------|--------------|------------------
	// fdcan_ker_ck               | 80 MHz       | 80 MHz
	// Time_quantum (tq)          | 12.5 ns      | 12.5 ns
	// Synchronization_segment    | 1 tq         | 1 tq
	// Propagation_segment        | 47 tq        | 11 tq
	// Phase_segment_1            | 16 tq        | 4 tq
	// Phase_segment_2            | 16 tq        | 4 tq
	// Synchronization_Jump_width | 16 tq        | 4 tq
	// Bit_length                 | 80 tq = 1    | 20 tq = 0.25
	// Bit_rate                   | 1 MBit/s     | 4 MBit/s
	fd_hcan1.Instance                  = FDCAN1;
	fd_hcan1.Init.FrameFormat          = FDCAN_FRAME_FD_BRS;
	fd_hcan1.Init.Mode                 = FDCAN_MODE_NORMAL;
	fd_hcan1.Init.AutoRetransmission   = ENABLE;
	fd_hcan1.Init.TransmitPause        = DISABLE;
	fd_hcan1.Init.ProtocolException    = ENABLE;
	fd_hcan1.Init.NominalPrescaler     = 0x1;
	fd_hcan1.Init.NominalSyncJumpWidth = 0x10;
	fd_hcan1.Init.NominalTimeSeg1      = 0x3F;
	fd_hcan1.Init.NominalTimeSeg2      = 0x10;
	fd_hcan1.Init.DataPrescaler        = 0x1;
	fd_hcan1.Init.DataSyncJumpWidth    = 0x4;
	fd_hcan1.Init.DataTimeSeg1         = 0xF;
	fd_hcan1.Init.DataTimeSeg2         = 0x4;
	fd_hcan1.Init.MessageRAMOffset     = 0;
	fd_hcan1.Init.StdFiltersNbr        = 1;
	fd_hcan1.Init.ExtFiltersNbr        = 0;
	//
	fd_hcan1.Init.RxFifo0ElmtsNbr      = 1;
	//fd_hcan1.Init.RxFifo0ElmtSize      = FDCAN_DATA_BYTES_8;
	fd_hcan1.Init.RxFifo0ElmtSize      = FDCAN_DATA_BYTES_64;
	fd_hcan1.Init.RxFifo1ElmtsNbr      = 0;
	//fd_hcan1.Init.RxFifo1ElmtSize      = FDCAN_DATA_BYTES_8;
	fd_hcan1.Init.RxBuffersNbr         = 0;
	//fd_hcan1.Init.RxBufferSize         = FDCAN_DATA_BYTES_8;
	//
	fd_hcan1.Init.TxEventsNbr          = 0;
	fd_hcan1.Init.TxBuffersNbr         = 0;
	fd_hcan1.Init.TxFifoQueueElmtsNbr  = 1;
	fd_hcan1.Init.TxFifoQueueMode      = FDCAN_TX_FIFO_OPERATION;
	//fd_hcan1.Init.TxElmtSize           = FDCAN_DATA_BYTES_8;
	fd_hcan1.Init.TxElmtSize           = FDCAN_DATA_BYTES_64;
#if 0
	if (HAL_FDCAN_DeInit(&fd_hcan1) != HAL_OK)
	{
		while(1);
	}
#else
	if(HAL_FDCAN_Init(&fd_hcan1) != HAL_OK)
	{
		while(1);
	}
#endif
	
}

/*---------------------------------------------------------------------------
|  FUNCTIONS  : BSP_CAN2_Init
|  BRIEF      : Can CH2 Init Function
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void BSP_CAN2_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	RCC_PeriphCLKInitTypeDef RCC_PeriphCLKInitStruct;
	
	__HAL_RCC_GPIOB_CLK_ENABLE();
	__HAL_RCC_FDCAN_CLK_ENABLE();

	GPIO_InitStruct.Pin       = GPIO_PIN_5 | GPIO_PIN_6;
	GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
	GPIO_InitStruct.Pull      = GPIO_PULLUP;
	GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_VERY_HIGH;	  
	GPIO_InitStruct.Alternate = GPIO_AF9_FDCAN2;
	HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

	RCC_PeriphCLKInitStruct.PeriphClockSelection = RCC_PERIPHCLK_FDCAN;
	RCC_PeriphCLKInitStruct.FdcanClockSelection = RCC_FDCANCLKSOURCE_PLL2;
	CLK_pll2(&RCC_PeriphCLKInitStruct.PLL2);
	CLK_pll3(&RCC_PeriphCLKInitStruct.PLL3);
	HAL_RCCEx_PeriphCLKConfig(&RCC_PeriphCLKInitStruct);

	HAL_NVIC_SetPriority(FDCAN2_IT0_IRQn, 2, 0);
	//HAL_NVIC_SetPriority(FDCAN2_IT1_IRQn, 2, 0);
	HAL_NVIC_EnableIRQ(FDCAN2_IT0_IRQn);
	//HAL_NVIC_EnableIRQ(FDCAN2_IT1_IRQn);
	
	// Bit time configuration:
	// Bit time parameter         | Nominal      |  Data
	// ---------------------------|--------------|------------------
	// fdcan_ker_ck               | 80 MHz       | 80 MHz
	// Time_quantum (tq)          | 12.5 ns      | 12.5 ns
	// Synchronization_segment    | 1 tq         | 1 tq
	// Propagation_segment        | 47 tq        | 11 tq
	// Phase_segment_1            | 16 tq        | 4 tq
	// Phase_segment_2            | 16 tq        | 4 tq
	// Synchronization_Jump_width | 16 tq        | 4 tq
	// Bit_length                 | 80 tq = 1    | 20 tq = 0.25
	// Bit_rate                   | 1 MBit/s     | 4 MBit/s
	fd_hcan2.Instance                  = FDCAN2;
	fd_hcan2.Init.FrameFormat          = FDCAN_FRAME_FD_BRS;
	fd_hcan2.Init.Mode                 = FDCAN_MODE_NORMAL;
	fd_hcan2.Init.AutoRetransmission   = ENABLE;
	fd_hcan2.Init.TransmitPause        = DISABLE;
	fd_hcan2.Init.ProtocolException    = ENABLE;
	fd_hcan2.Init.NominalPrescaler     = 0x1;
	fd_hcan2.Init.NominalSyncJumpWidth = 0x10;
	fd_hcan2.Init.NominalTimeSeg1      = 0x3F;
	fd_hcan2.Init.NominalTimeSeg2      = 0x10;
	fd_hcan2.Init.DataPrescaler        = 0x1;
	fd_hcan2.Init.DataSyncJumpWidth    = 0x4;
	fd_hcan2.Init.DataTimeSeg1         = 0xF;
	fd_hcan2.Init.DataTimeSeg2         = 0x4;
	fd_hcan2.Init.MessageRAMOffset     = 160;
	fd_hcan2.Init.StdFiltersNbr        = 1;
	fd_hcan2.Init.ExtFiltersNbr        = 0;
	//
	fd_hcan2.Init.RxFifo0ElmtsNbr      = 1;
	//fd_hcan2.Init.RxFifo0ElmtSize      = FDCAN_DATA_BYTES_8;
	fd_hcan2.Init.RxFifo0ElmtSize      = FDCAN_DATA_BYTES_64;
	fd_hcan2.Init.RxFifo1ElmtsNbr      = 0;
	//fd_hcan2.Init.RxFifo1ElmtSize      = FDCAN_DATA_BYTES_8;
	fd_hcan2.Init.RxBuffersNbr         = 0;
	//fd_hcan2.Init.RxBufferSize         = FDCAN_DATA_BYTES_8;
	//
	fd_hcan2.Init.TxEventsNbr          = 0;
	fd_hcan2.Init.TxBuffersNbr         = 0;
	fd_hcan2.Init.TxFifoQueueElmtsNbr  = 1;
	fd_hcan2.Init.TxFifoQueueMode      = FDCAN_TX_FIFO_OPERATION;
	//fd_hcan2.Init.TxElmtSize           = FDCAN_DATA_BYTES_8;
	fd_hcan2.Init.TxElmtSize           = FDCAN_DATA_BYTES_64;
#if 0
	if (HAL_FDCAN_DeInit(&fd_hcan2) != HAL_OK)
	{
		while(1);
	}
#else
	if (HAL_FDCAN_Init(&fd_hcan2) != HAL_OK) 
	{
		while(1);
	}
#endif	
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : BSP_CAN3_Init
|  BRIEF      : Can CH3 Init Function
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void BSP_CAN3_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	RCC_PeriphCLKInitTypeDef RCC_PeriphCLKInitStruct;
	
	__HAL_RCC_GPIOG_CLK_ENABLE();
	__HAL_RCC_FDCAN_CLK_ENABLE();
	
	GPIO_InitStruct.Pin       = GPIO_PIN_9 | GPIO_PIN_10;
	GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
	GPIO_InitStruct.Pull      = GPIO_PULLUP;
	GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_VERY_HIGH;
	GPIO_InitStruct.Alternate = GPIO_AF2_FDCAN3;
	HAL_GPIO_Init(GPIOG, &GPIO_InitStruct);

	RCC_PeriphCLKInitStruct.PeriphClockSelection = RCC_PERIPHCLK_FDCAN;
	RCC_PeriphCLKInitStruct.FdcanClockSelection = RCC_FDCANCLKSOURCE_PLL2;
	CLK_pll2(&RCC_PeriphCLKInitStruct.PLL2);
	CLK_pll3(&RCC_PeriphCLKInitStruct.PLL3);
	HAL_RCCEx_PeriphCLKConfig(&RCC_PeriphCLKInitStruct);

	HAL_NVIC_SetPriority(FDCAN3_IT0_IRQn, 2, 0);
	//HAL_NVIC_SetPriority(FDCAN3_IT1_IRQn, 2, 0);
	HAL_NVIC_EnableIRQ(FDCAN3_IT0_IRQn);
	//HAL_NVIC_EnableIRQ(FDCAN3_IT1_IRQn);
	
	// Bit time configuration:
	// Bit time parameter         | Nominal      |  Data
	// ---------------------------|--------------|------------------
	// fdcan_ker_ck               | 80 MHz       | 80 MHz
	// Time_quantum (tq)          | 12.5 ns      | 12.5 ns
	// Synchronization_segment    | 1 tq         | 1 tq
	// Propagation_segment        | 47 tq        | 11 tq
	// Phase_segment_1            | 16 tq        | 4 tq
	// Phase_segment_2            | 16 tq        | 4 tq
	// Synchronization_Jump_width | 16 tq        | 4 tq
	// Bit_length                 | 80 tq = 1    | 20 tq = 0.25
	// Bit_rate                   | 1 MBit/s     | 4 MBit/s
	fd_hcan3.Instance                  = FDCAN3;
	fd_hcan3.Init.FrameFormat          = FDCAN_FRAME_FD_BRS;
	fd_hcan3.Init.Mode                 = FDCAN_MODE_NORMAL;
	fd_hcan3.Init.AutoRetransmission   = ENABLE;
	fd_hcan3.Init.TransmitPause        = DISABLE;
	fd_hcan3.Init.ProtocolException    = ENABLE;
	fd_hcan3.Init.NominalPrescaler     = 0x1;
	fd_hcan3.Init.NominalSyncJumpWidth = 0x10;
	fd_hcan3.Init.NominalTimeSeg1      = 0x3F;
	fd_hcan3.Init.NominalTimeSeg2      = 0x10;
	fd_hcan3.Init.DataPrescaler        = 0x1;
	fd_hcan3.Init.DataSyncJumpWidth    = 0x4;
	fd_hcan3.Init.DataTimeSeg1         = 0xF;
	fd_hcan3.Init.DataTimeSeg2         = 0x4;
	fd_hcan3.Init.MessageRAMOffset     = 320;
	fd_hcan3.Init.StdFiltersNbr        = 1;
	fd_hcan3.Init.ExtFiltersNbr        = 0;
	//
	fd_hcan3.Init.RxFifo0ElmtsNbr      = 1;
	//fd_hcan3.Init.RxFifo0ElmtSize      = FDCAN_DATA_BYTES_8;
	fd_hcan3.Init.RxFifo0ElmtSize      = FDCAN_DATA_BYTES_64;
	fd_hcan3.Init.RxFifo1ElmtsNbr      = 0;
	//fd_hcan3.Init.RxFifo1ElmtSize      = FDCAN_DATA_BYTES_8;
	fd_hcan3.Init.RxBuffersNbr         = 0;
	//fd_hcan3.Init.RxBufferSize         = FDCAN_DATA_BYTES_8;
	//
	fd_hcan3.Init.TxEventsNbr          = 0;
	fd_hcan3.Init.TxBuffersNbr         = 0;
	fd_hcan3.Init.TxFifoQueueElmtsNbr  = 1;
	fd_hcan3.Init.TxFifoQueueMode      = FDCAN_TX_FIFO_OPERATION;
	//fd_hcan3.Init.TxElmtSize           = FDCAN_DATA_BYTES_8;
	fd_hcan3.Init.TxElmtSize           = FDCAN_DATA_BYTES_64;
#if 0
	if (HAL_FDCAN_DeInit(&fd_hcan3) != HAL_OK)
	{
		while(1);
	}
#else
	if (HAL_FDCAN_Init(&fd_hcan3) != HAL_OK)
	{
		while(1);
	}	
#endif	
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : BSP_CAN_BUS_RXInit
|  BRIEF      : CAN CH1,2,3 Rx Init Function
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void BSP_CAN_BUS_RXInit(void)
{
	/******* CAN CH1 *******/
	// Configure Rx filter to receive data
	fd_hcan1_filter.IdType       = FDCAN_STANDARD_ID;
	fd_hcan1_filter.FilterIndex  = 0;
	//fd_hcan1_filter.FilterType   = FDCAN_FILTER_MASK;
	fd_hcan1_filter.FilterType   = FDCAN_FILTER_RANGE;
	fd_hcan1_filter.FilterConfig = FDCAN_FILTER_TO_RXFIFO0;
	fd_hcan1_filter.FilterID1    = 0x0000;
	fd_hcan1_filter.FilterID2    = 0x0000;
	
	if(HAL_FDCAN_ConfigFilter(&fd_hcan1, &fd_hcan1_filter) != HAL_OK) 
	{
		while(1);
	}
	/* FD_CAN Start */
	if(HAL_FDCAN_Start(&fd_hcan1) != HAL_OK)
	{
		while(1);
	}
	if(HAL_FDCAN_ActivateNotification(&fd_hcan1, FDCAN_IT_RX_FIFO0_NEW_MESSAGE | FDCAN_IT_TX_FIFO_EMPTY, 0) != HAL_OK) 
	{
		while(1);
	}
	/* HAL FD Can 시작 이후에 Global Filter 함수를 적용해야 Rx Fifo Callback 함수 호출 가능 */
	HAL_FDCAN_ConfigGlobalFilter(&fd_hcan1, FDCAN_REJECT, FDCAN_REJECT, FDCAN_REJECT_REMOTE, FDCAN_REJECT_REMOTE);
	/******* CAN CH2 *******/
	
	// Configure Rx filter to receive data
	fd_hcan2_filter.IdType       = FDCAN_STANDARD_ID;
	fd_hcan2_filter.FilterIndex  = 0;
	//fd_hcan2_filter.FilterType   = FDCAN_FILTER_MASK;
	fd_hcan2_filter.FilterType   = FDCAN_FILTER_RANGE;
	fd_hcan2_filter.FilterConfig = FDCAN_FILTER_TO_RXFIFO0;
	fd_hcan2_filter.FilterID1    = 0x0000;
	fd_hcan2_filter.FilterID2    = 0x0000;
	
	if(HAL_FDCAN_ConfigFilter(&fd_hcan2, &fd_hcan2_filter) != HAL_OK)
	{
		while(1);
	}

	if(HAL_FDCAN_Start(&fd_hcan2) != HAL_OK)
	{
		while(1);
	}
	if(HAL_FDCAN_ActivateNotification(&fd_hcan2, FDCAN_IT_RX_FIFO0_NEW_MESSAGE | FDCAN_IT_TX_FIFO_EMPTY, 0) != HAL_OK) 
	{
		while(1);
	}

	HAL_FDCAN_ConfigGlobalFilter(&fd_hcan2, FDCAN_REJECT, FDCAN_REJECT, FDCAN_REJECT_REMOTE, FDCAN_REJECT_REMOTE);

	/******* CAN CH3 *******/

	// Configure Rx filter to receive data
	fd_hcan3_filter.IdType       = FDCAN_STANDARD_ID;
	fd_hcan3_filter.FilterIndex  = 0;
	//fd_hcan3_filter.FilterType   = FDCAN_FILTER_MASK;
	fd_hcan3_filter.FilterType   = FDCAN_FILTER_RANGE;
	fd_hcan3_filter.FilterConfig = FDCAN_FILTER_TO_RXFIFO0;
	fd_hcan3_filter.FilterID1    = 0x0000;
	fd_hcan3_filter.FilterID2    = 0x0000;
	
	if(HAL_FDCAN_ConfigFilter(&fd_hcan3, &fd_hcan3_filter) != HAL_OK)
	{
		while(1);
	}	
	if(HAL_FDCAN_Start(&fd_hcan3) != HAL_OK)
	{
		while(1);
	}

	if(HAL_FDCAN_ActivateNotification(&fd_hcan3, FDCAN_IT_RX_FIFO0_NEW_MESSAGE | FDCAN_IT_TX_FIFO_EMPTY, 0) != HAL_OK) 
	{
		while(1);
	}
	HAL_FDCAN_ConfigGlobalFilter(&fd_hcan3, FDCAN_REJECT, FDCAN_REJECT, FDCAN_REJECT_REMOTE, FDCAN_REJECT_REMOTE);
	
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : FDCAN1_IT0_IRQHandler
|  BRIEF      : FDCAN1 IRQ Handler
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void FDCAN1_IT0_IRQHandler(void)
{
	HAL_FDCAN_IRQHandler(&fd_hcan1);
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : FDCAN2_IT0_IRQHandler
|  BRIEF      : FDCAN2 IRQ Handler
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void FDCAN2_IT0_IRQHandler(void)
{
	HAL_FDCAN_IRQHandler(&fd_hcan2);
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : FDCAN3_IT0_IRQHandler
|  BRIEF      : FDCAN3 IRQ Handler
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void FDCAN3_IT0_IRQHandler(void)
{
	HAL_FDCAN_IRQHandler(&fd_hcan3);
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : BSP_CAN_send
|  BRIEF      : BSP CAN Tx Function
|  PARAMETERS : sid : can id, *buf : can tx buffer, dlc, can_ch
|  RETURNS    : None
+----------------------------------------------------------------------------*/
uint8_t BSP_CAN_send(uint32_t sid, uint8_t *buf, uint32_t dlc, uint8_t can_ch)
{
	uint8_t bsp_can_chk = 1;
	
	/* CAN CH1 */
	if(can_ch == FD_CAN_CH1)
	{
		fd_hcan1_txheader.Identifier          = (sid & 0x7ff);
		fd_hcan1_txheader.IdType              = FDCAN_STANDARD_ID;
		fd_hcan1_txheader.TxFrameType         = FDCAN_DATA_FRAME;
		fd_hcan1_txheader.DataLength          = dlc;
		fd_hcan1_txheader.ErrorStateIndicator = FDCAN_ESI_ACTIVE;
		fd_hcan1_txheader.BitRateSwitch       = FDCAN_BRS_OFF;
		fd_hcan1_txheader.FDFormat            = FDCAN_CLASSIC_CAN;
		fd_hcan1_txheader.TxEventFifoControl  = FDCAN_NO_TX_EVENTS;
		fd_hcan1_txheader.MessageMarker       = 0;
		if(HAL_FDCAN_GetTxFifoFreeLevel(&fd_hcan1) > 0)
		{
			if(HAL_FDCAN_AddMessageToTxFifoQ(&fd_hcan1, &fd_hcan1_txheader, buf) != HAL_OK)
			{
				bsp_can_chk = 0;
			}
			else
			{

			}
		}
	}
	/* CAN CH2 */
	if(can_ch == FD_CAN_CH2)
	{
		fd_hcan2_txheader.Identifier          = (sid & 0x7ff);
		fd_hcan2_txheader.IdType              = FDCAN_STANDARD_ID;
		fd_hcan2_txheader.TxFrameType         = FDCAN_DATA_FRAME;
		fd_hcan2_txheader.DataLength          = dlc;
		fd_hcan2_txheader.ErrorStateIndicator = FDCAN_ESI_ACTIVE;
		fd_hcan2_txheader.BitRateSwitch       = FDCAN_BRS_OFF;
		fd_hcan2_txheader.FDFormat            = FDCAN_CLASSIC_CAN;
		fd_hcan2_txheader.TxEventFifoControl  = FDCAN_NO_TX_EVENTS;
		fd_hcan2_txheader.MessageMarker       = 0;
		
		if(HAL_FDCAN_GetTxFifoFreeLevel(&fd_hcan2) > 0)
		{
			if(HAL_FDCAN_AddMessageToTxFifoQ(&fd_hcan2, &fd_hcan2_txheader, buf) != HAL_OK)
			{
				bsp_can_chk = 0;
			}
			else
			{	

			}
		}
	}
	
	/* CAN CH3 */
	if(can_ch == FD_CAN_CH3)
	{
		fd_hcan3_txheader.Identifier          = (sid & 0x7ff);
		fd_hcan3_txheader.IdType              = FDCAN_STANDARD_ID;
		fd_hcan3_txheader.TxFrameType         = FDCAN_DATA_FRAME;
		fd_hcan3_txheader.DataLength          = dlc;
		fd_hcan3_txheader.ErrorStateIndicator = FDCAN_ESI_ACTIVE;
		fd_hcan3_txheader.BitRateSwitch       = FDCAN_BRS_OFF;
		fd_hcan3_txheader.FDFormat            = FDCAN_CLASSIC_CAN;
		fd_hcan3_txheader.TxEventFifoControl  = FDCAN_NO_TX_EVENTS;
		fd_hcan3_txheader.MessageMarker       = 0;
		
		if(HAL_FDCAN_AddMessageToTxFifoQ(&fd_hcan3, &fd_hcan3_txheader, buf) != HAL_OK)
		{
			bsp_can_chk = 0;
		}
	}	
	return bsp_can_chk;
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : HAL_FDCAN_TxFifoEmptyCallback
|  BRIEF      : CAN Tx Fifo Empty Callback Function
|  PARAMETERS : *hfdcan
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void HAL_FDCAN_TxFifoEmptyCallback(FDCAN_HandleTypeDef *hfdcan)
{
	if(hfdcan->Instance == FDCAN1)
	{	
		if(fd_hcan1_txheader.IdType == FDCAN_STANDARD_ID)
		{			
			/* Exe */
			if (fd_hcan1_txheader.DataLength == FDCAN_DLC_BYTES_8)
			{
				if(Can1_Startflag == 1)
				{
					if(Balise_Buf_init == 1U)
					{
						CAN_Data_Send_Proc(Balise_Can1_buf[Balise_Buf_chk - 1U], FD_CAN_CH1);
					}
					else
					{
						CAN_Data_Send_Proc(Balise_Can1_buf[Balise_Buf_flag], FD_CAN_CH1);
					}
				}
			}
		}
		else
		{
		}
	}
	if(hfdcan->Instance == FDCAN2)
	{	
		if(fd_hcan2_txheader.IdType == FDCAN_STANDARD_ID)
		{		
			/* Exe */
			if(fd_hcan2_txheader.DataLength == FDCAN_DLC_BYTES_8)
			{
				if(Can2_Startflag == 1)
				{
					CAN_Data_Send_Proc(can2_tx_data, FD_CAN_CH2);
				}			
			}
		}
		else
		{
		}
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : HAL_FDCAN_RxFifo0Callback
|  BRIEF      : CAN Rx Fifo Callback Function
|  PARAMETERS : *hfdcan, RxFifo0ITs
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void HAL_FDCAN_RxFifo0Callback(FDCAN_HandleTypeDef *hfdcan, uint32_t RxFifo0ITs)
{
	uint8_t   RxData1[CAN_DATA_SIZE] = {0,};	/* CAN1_RX Buffer Create */
	uint8_t   RxData2[CAN_DATA_SIZE] = {0,};	/* CAN1_RX Buffer Create */
	uint8_t   RxData3[CAN_DATA_SIZE] = {0,};	/* CAN1_RX Buffer Create */

	/* FD Can1 */
	if(hfdcan->Instance == FDCAN1)
	{
		if((RxFifo0ITs & FDCAN_IT_RX_FIFO0_NEW_MESSAGE) != RESET)
		{		
			if(HAL_FDCAN_GetRxMessage(hfdcan, FDCAN_RX_FIFO0, &fd_hcan1_rxheader, RxData1) == HAL_OK)
			{
				if(fd_hcan1_rxheader.DataLength == FDCAN_DLC_BYTES_8)
				{
					if((fd_hcan1_rxheader.Identifier == ATP1_TO_BTM1_F1) || (fd_hcan1_rxheader.Identifier == ATP1_TO_BTM1_F2)
					|| (fd_hcan1_rxheader.Identifier == ATP1_TO_BTM1_F3))
					{
						CAN_RX_Save(FD_CAN_CH1, fd_hcan1_rxheader.Identifier , RxData1); /* CAN_CH1 8Bytes Data Save */
					}
				}
			}
		}
		else
		{
			/* Reception Error */
		}
	}
	/* FD Can2 */
	if(hfdcan->Instance == FDCAN2)
	{
		if((RxFifo0ITs & FDCAN_IT_RX_FIFO0_NEW_MESSAGE) != RESET)
		{		
			if(HAL_FDCAN_GetRxMessage(hfdcan, FDCAN_RX_FIFO0, &fd_hcan2_rxheader, RxData2) == HAL_OK)
			{
				if(fd_hcan2_rxheader.DataLength == FDCAN_DLC_BYTES_8)
				{
					if((fd_hcan2_rxheader.Identifier == ATP2_TO_BTM1_F1) || (fd_hcan2_rxheader.Identifier == ATP2_TO_BTM1_F2))
					{
						CAN_RX_Save(FD_CAN_CH2, fd_hcan2_rxheader.Identifier , RxData2); /* CAN_CH1 8Bytes Data Save */
					}
				}
			}
		}
		else
		{
			/* Reception Error */
		}
	}
	/* FD Can3 */
	if(hfdcan->Instance == FDCAN3)
	{
		if((RxFifo0ITs & FDCAN_IT_RX_FIFO0_NEW_MESSAGE) != RESET)
		{		
			if(HAL_FDCAN_GetRxMessage(hfdcan, FDCAN_RX_FIFO0, &fd_hcan3_rxheader, RxData1) == HAL_OK)
			{
				if(fd_hcan3_rxheader.DataLength == FDCAN_DLC_BYTES_8)
				{
					CAN_RX_Save(FD_CAN_CH3, fd_hcan3_rxheader.Identifier , RxData3); /* CAN_CH1 8Bytes Data Save */
				}				
			}
		}
		else
		{
			/* Reception Error */
		}
	}
}
/************************************************ BSP CAN Logic End ***********************************************/




