/************************************************ Include Start ***********************************************/
#include "main.h"
#include "BSP_Tim.h"
#include "BSP_Spi.h"
#include "APP_Dbg.h"
/************************************************ Variable Start ***********************************************/
static TIM_HandleTypeDef htim3;

/************************************************ Functions Start ***********************************************/
static void BSP_Tim3_Start(void);
static void BSP_Tim3_Stop(void);
static void BSP_Tim3_deinit(void);
/************************************************ BSP Initialization Logic Start ***********************************************/
/*---------------------------------------------------------------------------
|  FUNCTIONS  : BSP_Tim3_Init
|  BRIEF      : BSP Timer Interrupt3 Init Function
|  PARAMETERS : None
|  RETURNS    : None
|  NOTES	  : 100us Period Timer Callback
+----------------------------------------------------------------------------*/
void BSP_Tim3_Init(void)
{
	__HAL_RCC_TIM3_CLK_ENABLE();
	
	htim3.Instance               = TIM3;
	htim3.Init.Period            = (100 - 1);	// 1MHz / 100 = 10KHz(100us)
	htim3.Init.Prescaler         = 270;			// 270MHz
	htim3.Init.ClockDivision     = TIM_CLOCKDIVISION_DIV1;
	htim3.Init.CounterMode       = TIM_COUNTERMODE_UP;
	htim3.Init.RepetitionCounter = 0;
	htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
	
	if (HAL_TIM_Base_Init(&htim3) != HAL_OK)
	{
		HAL_GPIO_WritePin(GPIOC, DBG_LED1_PIN, GPIO_PIN_RESET);
	}
	
	HAL_NVIC_SetPriority(TIM3_IRQn, 4, 0);
	
	if (HAL_TIM_Base_Start_IT(&htim3) != HAL_OK)
	{
		HAL_GPIO_WritePin(GPIOC, DBG_LED1_PIN, GPIO_PIN_RESET);
	}
	
	BSP_Tim3_Start();
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : BSP_Tim3_Start
|  BRIEF      : BSP Timer Interrupt3 start Function
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void BSP_Tim3_Start(void)
{
	HAL_NVIC_EnableIRQ(TIM3_IRQn);
	__HAL_TIM_ENABLE_IT(&htim3, TIM_IT_UPDATE);
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : BSP_Tim3_Stop
|  BRIEF      : BSP Timer Interrupt3 Stop Function
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void BSP_Tim3_Stop(void)
{
	__HAL_TIM_DISABLE_IT(&htim3, TIM_IT_UPDATE);
	HAL_NVIC_DisableIRQ(TIM3_IRQn);
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : rx_tmr_3_deinit
|  BRIEF      : BSP Timer Interrupt3 deInit Function
|  PARAMETERS : None
|  RETURNS    : None
|  NOTES	  : Timer3 Interrupt Stop
+----------------------------------------------------------------------------*/
void BSP_Tim3_deinit(void)
{
	HAL_TIM_Base_Stop_IT(&htim3);
	HAL_TIM_Base_DeInit(&htim3);
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : TIM3_IRQHandler
|  BRIEF      : BSP Timer3 Interrupt Function
|  PARAMETERS : None
|  RETURNS    : None
|  NOTES	  : 100us Timer Interrupt
+----------------------------------------------------------------------------*/
void TIM3_IRQHandler(void)
{
	static uint8_t ms_1period_cnt = 0U;
	
	HAL_TIM_IRQHandler(&htim3);
	
	ms_1period_cnt++;

	/* 1ms Period */
	if(ms_1period_cnt == 10U)
	{
		ms_1period_cnt = 0U;
	}
	/* 100us Period(부하를 줄이기 위해 1ms 주기에는 Skip) */
	else
	{
	}

}

