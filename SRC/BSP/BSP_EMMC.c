/**
  ******************************************************************************
  * @file    BSP_EMMC.c 
  * @author  Ki Soo, Kim
  * @email	 kskim@csin.kr
  * @version V0.1
  * @date   16-Sep-2025
  * @brief   BSP EMMC
  ******************************************************************************
  * @attention
  *		V0.1		initial version
  *
  ******************************************************************************
  */

/************************************************ Include Start ***********************************************/
#include "main.h"
#include "BSP_EMMC.h"
#include "APP_EMMC.h"
#include "StrLib.h"
#include "UsrCmdlnp.h"
#include "MemLib.h"
/************************************************ Include Stop ***********************************************/

/************************************************ Variable Start ***********************************************/
MMC_HandleTypeDef hmmc1;

#ifdef _EMMC_NEW_MUTEX_FUNC
	uint8_t		g_emmc_mutex_var = 0U;
#endif
/************************************************ Variable Stop ***********************************************/

/************************************************ Functions Start ***********************************************/
static void emmc_mutex_enter(void);
static void emmc_mutex_exit(void);
/************************************************ Functions Stop ***********************************************/

/************************************************ BSP Emmc Logic Start ***********************************************/
/*---------------------------------------------------------------------------
|  FUNCTIONS  : BSP_EMMC_Initialize
|  BRIEF      : EMMC Init Function
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void BSP_EMMC_Initialize(void)
{
#ifdef _EMMC_NEW_MUTEX_FUNC
	emmc_mutex_enter();
#endif
  hmmc1.Instance = SDMMC1;
  hmmc1.Init.ClockEdge = SDMMC_CLOCK_EDGE_RISING;
//  hmmc1.Init.ClockBypass = SDMMC_CLOCK_BYPASS_DISABLE;
  hmmc1.Init.ClockPowerSave = SDMMC_CLOCK_POWER_SAVE_DISABLE;
  hmmc1.Init.BusWide = SDMMC_BUS_WIDE_1B;
  hmmc1.Init.HardwareFlowControl = SDMMC_HARDWARE_FLOW_CONTROL_ENABLE;
  hmmc1.Init.ClockDiv = 2;
  
  if(HAL_MMC_Init(&hmmc1) != HAL_OK)
  {  
     while(1);
  }
  if(HAL_MMC_ConfigWideBusOperation(&hmmc1, SDMMC_BUS_WIDE_8B) != HAL_OK)
  {  
     while(1);
  }  
#ifdef _EMMC_NEW_MUTEX_FUNC
	emmc_mutex_exit();
#endif
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : HAL_MMC_MspInit
|  BRIEF      : EMMC HAL Mapping Function
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void HAL_MMC_MspInit(MMC_HandleTypeDef* mmcHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  
  if(mmcHandle->Instance == SDMMC1)
  {
    /* SDMMC1 clock enable */
    __HAL_RCC_SDMMC1_CLK_ENABLE();
    
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_GPIOD_CLK_ENABLE();
	
    /* SDMMC1 interrupt Init */
    HAL_NVIC_SetPriority(SDMMC1_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(SDMMC1_IRQn);	
    /**SDMMC1 GPIO Configuration
    PC6     ------> SDMMC1_D6
    PC7     ------> SDMMC1_D7
    PC8     ------> SDMMC1_D0
    PC9     ------> SDMMC1_D1
    PC10    ------> SDMMC1_D2
    PC11    ------> SDMMC1_D3
    PC12    ------> SDMMC1_CK
    PD2     ------> SDMMC1_CMD
    PB8     ------> SDMMC1_D4
    PB9     ------> SDMMC1_D5
    PE1     ------> SDMMC-DS
    */
    GPIO_InitStruct.Pin = GPIO_PIN_8|GPIO_PIN_9;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF12_SDMMC1;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
    
    GPIO_InitStruct.Pin = GPIO_PIN_6|GPIO_PIN_7|GPIO_PIN_8|GPIO_PIN_9
                          |GPIO_PIN_10|GPIO_PIN_11|GPIO_PIN_12;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF12_SDMMC1;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_2;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF12_SDMMC1;
    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);
    
    GPIO_InitStruct.Pin = GPIO_PIN_1;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLDOWN;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);
  }
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : HAL_MMC_MspDeInit
|  BRIEF      : EMMC HAL Mapping Disable Function
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void HAL_MMC_MspDeInit(MMC_HandleTypeDef* mmcHandle)
{

}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : SDMMC1_IRQHandler
|  BRIEF	  : This function handles SDMMC1 global interrupt.
|  PARAMETERS : None
|  RETURNS	  : None
+----------------------------------------------------------------------------*/
void SDMMC1_IRQHandler(void)
{
   HAL_MMC_IRQHandler(&hmmc1);
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Bsp_EMMC_Write
|  BRIEF      :
|  PARAMETERS :
|  RETURNS    : lRet: Operation result
+----------------------------------------------------------------------------*/
int32_t Bsp_EMMC_Write(uint8_t * pubBuf, uint32_t ulSector, uint32_t ulCount)
{
	int32_t lRet = -1;
	uint32_t ulTimer = 0;
	HAL_MMC_CardStateTypeDef stsCard = HAL_MMC_CARD_READY;
	
#ifdef  _EMMC_NEW_MUTEX_FUNC
	emmc_mutex_enter();
#endif

	if(HAL_MMC_WriteBlocks(&hmmc1, pubBuf, ulSector, ulCount, _EMMC_RW_TIMEOUT) == (HAL_StatusTypeDef)HAL_MMC_ERROR_NONE)
	{
		ulTimer = HAL_GetTick() + EMMC_WR_TIMEOUT;
		while(ulTimer > HAL_GetTick())
		{
#if (_W5300_FIX_RX_DATA_LOSS)
			osDelay(1);
#endif
			if(hmmc1.State != HAL_MMC_STATE_BUSY)
			{
				stsCard = HAL_MMC_GetCardState(&hmmc1);
				if(stsCard == HAL_MMC_CARD_TRANSFER)
				{	
					lRet = 0;
					break;
				}
			}
		}
	}
	/* EMMC Write 실패.. */
	if(lRet == -1)
	{
		HAL_MMC_Abort(&hmmc1);
		mprintf("EMMC WRITE ERROR: ErrC=0x%X\n", hmmc1.ErrorCode);
	}
#ifdef	_EMMC_NEW_MUTEX_FUNC
	emmc_mutex_exit();
#endif

	return lRet;
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Bsp_EMMC_Read
|  BRIEF      : Reads Sector(s)
|  PARAMETERS : ulSector: Sector address
|				ulCount: Number of sectors to read (TODO:max value)
|  RETURNS    : lRet: Operation result
+----------------------------------------------------------------------------*/
int32_t Bsp_EMMC_Read(uint8_t * pubBuf, uint32_t ulSector, uint32_t ulCount)
{
	int32_t lRet = -1;
	uint32_t ulTimer = 0;
	HAL_MMC_CardStateTypeDef stsCard = HAL_MMC_CARD_READY;

#ifdef _EMMC_NEW_MUTEX_FUNC
	emmc_mutex_enter();
#endif
	if(HAL_MMC_ReadBlocks(&hmmc1, pubBuf, ulSector, ulCount, _EMMC_RW_TIMEOUT) == (HAL_StatusTypeDef)HAL_MMC_ERROR_NONE)
	{
		ulTimer = HAL_GetTick() + EMMC_RD_TIMEOUT;
		while(ulTimer > HAL_GetTick())
		{
#if (_W5300_FIX_RX_DATA_LOSS)
			osDelay(1);
#endif
			if(hmmc1.State != HAL_MMC_STATE_BUSY)
			{
				stsCard = HAL_MMC_GetCardState(&hmmc1);
				if(stsCard == HAL_MMC_CARD_TRANSFER)
				{
					lRet = 0;
					break;
				}
			}
		}
	}
	/* EMMC Read 실패.. */
	if(lRet == -1)
	{
		HAL_MMC_Abort(&hmmc1);
		mprintf("[LOG]EMMC READ ERROR: ErrC=0x%X\n", hmmc1.ErrorCode);
	}

#ifdef _EMMC_NEW_MUTEX_FUNC
	emmc_mutex_exit();
#endif
	return lRet;
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Bsp_EMMC_Erase
|  BRIEF      : Erases Sector(s)
|  PARAMETERS : ulStartSector: Start Sector address
|				ulEndSector: End Sector address
|  RETURNS    : lRet: Operation result
+----------------------------------------------------------------------------*/
int32_t Bsp_EMMC_Erase(uint32_t ulStartSector, uint32_t ulEndSector)
{
	int32_t lRet = -1;
	uint32_t ulTimer = 0;

	if(HAL_MMC_Erase(&hmmc1, ulStartSector, ulEndSector) == (HAL_StatusTypeDef)HAL_MMC_ERROR_NONE)
	{
		ulTimer = HAL_GetTick() + EMMC_ERASE_TIMEOUT;
		while(ulTimer > HAL_GetTick())
		{
			if(hmmc1.State != HAL_MMC_STATE_BUSY)
			{
				if(HAL_MMC_GetCardState(&hmmc1) == HAL_MMC_CARD_TRANSFER)
				{
					lRet = 0;
					break;
				}
			}
		}
	}
	return lRet;
}
#ifdef _EMMC_NEW_MUTEX_FUNC	
/*---------------------------------------------------------------------------
|  FUNCTIONS  : emmc_mutex_enter
|  BRIEF	  : Emmc Mutex Enter Function
|  PARAMETERS : None
|  RETURNS	  : None
+----------------------------------------------------------------------------*/
void emmc_mutex_enter(void)
{
	while(1U == g_emmc_mutex_var)
	{
		osDelay(1);
	}
	g_emmc_mutex_var = 1U;
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : emmc_mutex_exit
|  BRIEF	  : Emmc Mutex Exit Function
|  PARAMETERS : None
|  RETURNS	  : None
+----------------------------------------------------------------------------*/
void emmc_mutex_exit(void)
{
	g_emmc_mutex_var = 0U;
}
#endif
/************************************************ BSP Emmc Logic Stop ***********************************************/

