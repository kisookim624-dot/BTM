/************************************************ Include Start ***********************************************/
#include "main.h"
#include "BSP_Init.h"
#include "BSP_Gpio.h"
#include "BSP_Usart.h"
#include "BSP_I2c.h"
#include "BSP_Can.h"
#include "BSP_Spi.h"
#include "BSP_Exti.h"
#include "BSP_Tim.h"
#include "BSP_Ethernet.h"
#include "BSP_EMMC.h"
/************************************************ Variable Start ***********************************************/


/************************************************ Functions Start ***********************************************/
void SCB_Cache_Init(void);
void Sys_Clock_Init(void);
/************************************************ BSP Initialization Logic Start ***********************************************/
/*---------------------------------------------------------------------------
|  FUNCTIONS  : BSP_User_Initialize
|  BRIEF      : BSP Init Function
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void BSP_User_Initialize(void)
{
	HAL_MPU_Disable();
	/* SCB Cache Init Function */
	SCB_Cache_Init();
	HAL_Init();
	/* System Clock Setting */
	Sys_Clock_Init();
	SystemCoreClockUpdate();
	
	/* BSP GPIO Init */
	BSP_Gpio_Init();

	/* BSP USART Init */
	BSP_USART1_Init();
	BSP_USART4_Init();
	/* FSMC Init */
	BSP_FSMC_Initialize();
	/* BSP Timer Init */
	BSP_Tim3_Init();
	/* BSP SPI Init */
	BSP_SPI2_Init();
//	BSP_SPI4_Init();

	/* BSP CAN Init */
	BSP_CAN1_Init();
	BSP_CAN2_Init();
	BSP_CAN3_Init();
	BSP_CAN_BUS_RXInit();

	/* BSP EXTI Init */
	BSP_Exti15_10_Init();
	/* BSP I2C2 Init */
	BSP_I2C2_Init();
	/* BSP EMMC Init */
	BSP_EMMC_Initialize();
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : SCB_Cache_Init
|  BRIEF      : SCB_Cache Init Function
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void SCB_Cache_Init(void)
{
	SCB_InvalidateDCache();
	SCB_InvalidateICache();
	SCB_DisableICache();
	SCB_DisableDCache();
	SCB_CleanDCache();
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Sys_Clock_Init
|  BRIEF      : Sys_Clock Init Function
|  PARAMETERS : None
|  RETURNS    : None

*  @brief  System Clock Configuration
*		  The system Clock is configured as follow : 
*			 System Clock source			= PLL (HSE BYPASS)
*			 SYSCLK(Hz) 					= 540000000 (CPU Clock)
*			 HCLK(Hz)						= 270000000 (AXI and AHBs Clock)
*			 AHB Prescaler					= 2
*			 D1 APB3 Prescaler				= 2 (APB3 Clock  100MHz)
*			 D2 APB1 Prescaler				= 2 (APB1 Clock  100MHz)
*			 D2 APB2 Prescaler				= 2 (APB2 Clock  100MHz)
*			 D3 APB4 Prescaler				= 2 (APB4 Clock  100MHz)
*			 HSE Frequency(Hz)				= 25000000
*			 PLL_M							= 5
*			 PLL_N							= 108
*			 PLL_P							= 1
*			 PLL_Q							= 2
*			 PLL_R							= 2
*			 VDD(V) 						= 3.3
*			 Flash Latency(WS)				= 4

+----------------------------------------------------------------------------*/
void Sys_Clock_Init(void)
{

	RCC_ClkInitTypeDef RCC_ClkInitStruct = { 0, };
	RCC_OscInitTypeDef RCC_OscInitStruct = { 0, };
	RCC_PeriphCLKInitTypeDef PeriphClkInitStruct;
	HAL_StatusTypeDef ret = HAL_OK;

	/*!< Supply configuration update enable */
	HAL_PWREx_ConfigSupply(PWR_LDO_SUPPLY);

	/* The voltage scaling allows optimizing the power consumption when the device is
	clocked below the maximum system frequency, to update the voltage scaling value
	regarding system frequency refer to product datasheet.	*/
	__HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);
	while(!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY)) {}

	__HAL_RCC_SYSCFG_CLK_ENABLE();
	__HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE0);
	while(!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY)) {}

	// Enable HSE Oscillator and activate PLL with HSE as source
	RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
	//RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI48 | RCC_OSCILLATORTYPE_HSE;
	//RCC_OscInitStruct.HSEState = RCC_HSE_ON;
	RCC_OscInitStruct.HSEState = RCC_HSE_BYPASS;
	//RCC_OscInitStruct.HSI48State = RCC_HSI48_ON;
	//RCC_OscInitStruct.HSIState = RCC_HSI_OFF;
	RCC_OscInitStruct.HSIState = RCC_HSI_ON;
	RCC_OscInitStruct.CSIState = RCC_CSI_OFF;
	RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
	RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
	RCC_OscInitStruct.PLL.PLLM = 5;
	RCC_OscInitStruct.PLL.PLLN = 108;
	RCC_OscInitStruct.PLL.PLLFRACN = 0;
	RCC_OscInitStruct.PLL.PLLP = 1;
	RCC_OscInitStruct.PLL.PLLR = 2;
	RCC_OscInitStruct.PLL.PLLQ = 2;
	RCC_OscInitStruct.PLL.PLLVCOSEL = RCC_PLL1VCOWIDE;
	RCC_OscInitStruct.PLL.PLLRGE = RCC_PLL1VCIRANGE_2;

	ret = HAL_RCC_OscConfig(&RCC_OscInitStruct);
	if(ret != HAL_OK)
	{
		while(1);
	}

	// Select PLL as system clock source and configure	bus clocks dividers
	RCC_ClkInitStruct.ClockType = (RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK \
		| RCC_CLOCKTYPE_D1PCLK1 | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2  | RCC_CLOCKTYPE_D3PCLK1);
	RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
	RCC_ClkInitStruct.SYSCLKDivider = RCC_SYSCLK_DIV1;
	RCC_ClkInitStruct.AHBCLKDivider = RCC_HCLK_DIV2;
	RCC_ClkInitStruct.APB3CLKDivider = RCC_APB3_DIV2;
	RCC_ClkInitStruct.APB1CLKDivider = RCC_APB1_DIV2;
	RCC_ClkInitStruct.APB2CLKDivider = RCC_APB2_DIV2;
	RCC_ClkInitStruct.APB4CLKDivider = RCC_APB4_DIV2;
	ret = HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_3);
	
	if(ret != HAL_OK) 
	{
		while(1);
	}

	// activate CSI clock mondatory for I/O Compensation Cell
	__HAL_RCC_CSI_ENABLE();
	
	// Enable SYSCFG clock mondatory for I/O Compensation Cell
	__HAL_RCC_SYSCFG_CLK_ENABLE();
	
	// Enables the I/O Compensation Cell
	HAL_EnableCompensationCell();
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : CLK_pll2
|  BRIEF      : CLK_pll2 Function
|  PARAMETERS : *pll
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void CLK_pll2(RCC_PLL2InitTypeDef *pll)
{
	pll->PLL2M      = 5;
	pll->PLL2N      = 80;
	pll->PLL2FRACN  = 0;
	pll->PLL2P      = 2;	// 200MHz
	pll->PLL2Q      = 5;	// 80MHz
	//pll->PLL2R      = 2;	// 200MHz
	pll->PLL2R      = 4;	// 100MHz
	pll->PLL2VCOSEL = RCC_PLL2VCOWIDE;
	pll->PLL2RGE    = RCC_PLL2VCIRANGE_2;
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : CLK_pll3
|  BRIEF      : CLK_pll3 Init Function
|  PARAMETERS : *pll
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void CLK_pll3(RCC_PLL3InitTypeDef *pll)
{
	pll->PLL3M      = 5;
	pll->PLL3N      = 128;
	//pll->PLL3N      = 116;
	pll->PLL3FRACN  = 0;
	pll->PLL3P      = 4;	// 160MHz
	pll->PLL3Q      = 4;	// 160MHz
	pll->PLL3R      = 4;	// 160MHz
	pll->PLL3VCOSEL = RCC_PLL3VCOWIDE;
	pll->PLL3RGE    = RCC_PLL3VCIRANGE_2;
}

