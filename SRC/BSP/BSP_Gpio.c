/**
  ******************************************************************************
  * @file    BSP_Gpio.c 
  * @author  Ki Soo, Kim
  * @email	 kskim@csin.kr
  * @version V0.1
  * @date    16-Sep-2025
  * @brief   Gpio BSP
  ******************************************************************************
  * @attention
  *		V0.1		initial version
  *
  ******************************************************************************
  */

/************************************************ Include Start ***********************************************/
#include "main.h"
/************************************************ Include Start ***********************************************/

/************************************************ Functions Start ***********************************************/
/************************************************ Functions Stop ***********************************************/

/************************************************ BSP Initialization Logic Start ***********************************************/
/*---------------------------------------------------------------------------
|  FUNCTIONS  : BSP_Gpio_Init
|  BRIEF      : BSP Gpio Init Function
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void BSP_Gpio_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;

	/* GPIO Clock Enable Functions */
	__HAL_RCC_GPIOA_CLK_ENABLE();
	__HAL_RCC_GPIOB_CLK_ENABLE();
	__HAL_RCC_GPIOC_CLK_ENABLE();
	__HAL_RCC_GPIOD_CLK_ENABLE();
	__HAL_RCC_GPIOE_CLK_ENABLE();
	__HAL_RCC_GPIOF_CLK_ENABLE();
	__HAL_RCC_GPIOG_CLK_ENABLE();
	__HAL_RCC_GPIOJ_CLK_ENABLE();
	__HAL_RCC_GPIOK_CLK_ENABLE();

	/* GPIO A Init */


	/* GPIO B Init */
	GPIO_InitStruct.Pin   = WDI_PIN | CPU_PWR_ALM_PIN | CPU_RUN_LED_PIN;
	GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull  = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

	HAL_GPIO_WritePin(GPIOB, WDI_PIN, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOB, CPU_PWR_ALM_PIN | CPU_RUN_LED_PIN, GPIO_PIN_SET);
	
	/* GPIO C Init */
	GPIO_InitStruct.Pin   = DBG_LED1_PIN | DBG_LED2_PIN | UART4_RTS_PIN;
	GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull  = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
	
	HAL_GPIO_WritePin(GPIOC, DBG_LED1_PIN | DBG_LED2_PIN, GPIO_PIN_SET);
	HAL_GPIO_WritePin(GPIOC, UART4_RTS_PIN, GPIO_PIN_RESET);

	/* GPIO D Init */
	GPIO_InitStruct.Pin   = UART8_RTS_PIN;
	GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull  = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);
	
	HAL_GPIO_WritePin(GPIOD, UART8_RTS_PIN, GPIO_PIN_RESET);

	/* GPIO G Init */
	GPIO_InitStruct.Pin   = TPM_OUT1_PIN | TRM_ANA_OUT_1_PIN | TRM_ANA_OUT_2_PIN | WDOG_HOLD_PIN | OTHER_SPARE_OUT_PIN 
							| GPIO_PIN_12;
	GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull  = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	HAL_GPIO_Init(GPIOG, &GPIO_InitStruct);

	GPIO_InitStruct.Pin   = TPM_IN_1_PIN | TRM_ANA_IN_1_PIN | OTHER_SPARE_IN_PIN;
	GPIO_InitStruct.Mode  = GPIO_MODE_INPUT;
	GPIO_InitStruct.Pull  = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	HAL_GPIO_Init(GPIOG, &GPIO_InitStruct);

	HAL_GPIO_WritePin(GPIOG, TPM_OUT1_PIN | TRM_ANA_OUT_1_PIN | TRM_ANA_OUT_2_PIN | OTHER_SPARE_OUT_PIN | GPIO_PIN_12, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOG, WDOG_HOLD_PIN , GPIO_PIN_SET);
	
	/* GPIO F Init */
	GPIO_InitStruct.Pin   = MASTER_ID_PIN;
	GPIO_InitStruct.Mode  = GPIO_MODE_INPUT;
	GPIO_InitStruct.Pull  = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	HAL_GPIO_Init(GPIOF, &GPIO_InitStruct);

}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : board_id_read
|  BRIEF      : Board ID Read Function
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void board_id_read(void)
{
	if (HAL_GPIO_ReadPin(MASTER_ID_PORT, MASTER_ID_PIN) == GPIO_PIN_RESET)
	{
		g_board_master_id = 0;
	}
	else
	{
		g_board_master_id = 1;
	}	
}
/************************************************ BSP Initialization Logic Stop ***********************************************/


