/************************************************ Include Start ***********************************************/
#include "main.h"
#include "BSP_Init.h"
#include "BSP_I2c.h"
#include "APP_I2c.h"
/************************************************ Variable Start ***********************************************/
static I2C_HandleTypeDef hi2c2;
uint8_t i2c_in_dbg = 0;

/************************************************ Functions Start ***********************************************/
/************************************************ BSP I2C Logic Start ***********************************************/
/*---------------------------------------------------------------------------
|  FUNCTIONS  : BSP_I2C2_Init
|  BRIEF      : BSP_I2C2_Init Init Function
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void BSP_I2C2_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	RCC_PeriphCLKInitTypeDef RCC_PeriphCLKInitStruct;
	
	__GPIOB_CLK_ENABLE();
	__HAL_RCC_I2C2_CLK_ENABLE();
	
	GPIO_InitStruct.Pin       = GPIO_PIN_10 | GPIO_PIN_11;
	GPIO_InitStruct.Mode      = GPIO_MODE_AF_OD;
	GPIO_InitStruct.Pull      = GPIO_NOPULL;
	GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_HIGH;
	GPIO_InitStruct.Alternate = GPIO_AF4_I2C2;
	HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
	
	RCC_PeriphCLKInitStruct.PeriphClockSelection = RCC_PERIPHCLK_I2C2;
	RCC_PeriphCLKInitStruct.I2c123ClockSelection = RCC_I2C1235CLKSOURCE_D2PCLK1;	// 135MHz
	CLK_pll2(&RCC_PeriphCLKInitStruct.PLL2);
	CLK_pll3(&RCC_PeriphCLKInitStruct.PLL3);
	HAL_RCCEx_PeriphCLKConfig(&RCC_PeriphCLKInitStruct);
	
	hi2c2.Instance              = I2C2;
	//hi2c2.Init.Timing           = 0x00D048F6;
	hi2c2.Init.Timing           = 0x10802478;
	hi2c2.Init.OwnAddress1      = 0xA0;
	hi2c2.Init.AddressingMode   = I2C_ADDRESSINGMODE_7BIT;
	hi2c2.Init.DualAddressMode  = I2C_DUALADDRESS_DISABLE;
	hi2c2.Init.OwnAddress2      = 0;
	hi2c2.Init.OwnAddress2Masks = I2C_OA2_NOMASK;
	hi2c2.Init.GeneralCallMode  = I2C_GENERALCALL_DISABLE;
	hi2c2.Init.NoStretchMode    = I2C_NOSTRETCH_DISABLE;
	
	if(HAL_I2C_DeInit(&hi2c2) != HAL_OK)
	{
		while(1);
	}
	if(HAL_I2C_Init(&hi2c2) != HAL_OK)
	{
		while(1);
	}
	
	if(HAL_I2CEx_ConfigAnalogFilter(&hi2c2, I2C_ANALOGFILTER_ENABLE) != HAL_OK)
	{
		while(1);
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : BSP_I2C_Send
|  BRIEF      : BSP_I2C_Send Function
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
uint8_t BSP_I2C_Send(uint8_t dev, uint8_t *pbuf, uint16_t size)
{
	if(size > 0)
	{
		while(HAL_I2C_Master_Transmit(&hi2c2, (uint16_t)dev, pbuf, size, 100) != HAL_OK)
		{
			if(HAL_I2C_GetError(&hi2c2) != HAL_I2C_ERROR_AF)
			{
				return 0;
			}
		}
	}
	
	return 1;
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : BSP_I2C_Receive
|  BRIEF      : BSP_I2C_Receive  Function
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
uint8_t BSP_I2C_Receive(uint8_t dev, uint8_t *pbuf, uint16_t size)
{
	if(size > 0)
	{
		while(HAL_I2C_Master_Receive(&hi2c2, (uint16_t)dev, pbuf, size, 100) != HAL_OK)
		{
			if(HAL_I2C_GetError(&hi2c2) != HAL_I2C_ERROR_AF)
			{
				return 0;
			}
		}
	}
	return 1;
}


