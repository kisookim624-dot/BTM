/************************************************ Include Start ***********************************************/
#include "main.h"
#include "BSP_Exti.h"
#include "APP_Dbg.h"
/************************************************ Functions Start ***********************************************/

/************************************************ BSP Initialization Logic Start ***********************************************/
/*---------------------------------------------------------------------------
|  FUNCTIONS  : BSP_Exti15_10_Init
|  BRIEF      : BSP Exti15_10 Init Function
|  PARAMETERS : None
|  RETURNS    : None
|  NOTES	  : PB13 - nWDO-ALM(ÀúÇ× DNI Ã³¸®µÊ)
|				PG15 - CLK-MON-STATUS
+----------------------------------------------------------------------------*/
void BSP_Exti15_10_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;

	GPIO_InitStructure.Pin   = GPIO_PIN_13;
	GPIO_InitStructure.Pull  = GPIO_PULLUP;
	GPIO_InitStructure.Mode  = GPIO_MODE_IT_FALLING;
	GPIO_InitStructure.Speed = GPIO_SPEED_FREQ_HIGH;
	HAL_GPIO_Init(GPIOB, &GPIO_InitStructure);

	/* Sync Clock Exti Init */
	GPIO_InitStructure.Pin   = GPIO_PIN_1;
	GPIO_InitStructure.Pull  = GPIO_PULLUP;
	GPIO_InitStructure.Mode  = GPIO_MODE_IT_FALLING;
	GPIO_InitStructure.Speed = GPIO_SPEED_FREQ_HIGH;
	HAL_GPIO_Init(GPIOG, &GPIO_InitStructure);

	/* CPLD Clock Mon Exti Init */
	GPIO_InitStructure.Pin   = GPIO_PIN_15;
	GPIO_InitStructure.Pull  = GPIO_PULLUP;
	GPIO_InitStructure.Mode  = GPIO_MODE_IT_FALLING;
	GPIO_InitStructure.Speed = GPIO_SPEED_FREQ_HIGH;
	HAL_GPIO_Init(GPIOG, &GPIO_InitStructure);
	
	HAL_NVIC_SetPriority(EXTI15_10_IRQn, 4, 0);
	HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);
}

/*---------------------------------------------------------------------------
|  FUNCTIONS  : EXTI15_10_IRQHandler
|  BRIEF      : Exti Interrupt 15_10(PB13 : nWDO-ALM, PG15 : CLK_MON_STATUS)
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void EXTI15_10_IRQHandler(void)
{
	
	if(__HAL_GPIO_EXTI_GET_IT(GPIO_PIN_13) != RESET)
	{
		__HAL_GPIO_EXTI_CLEAR_IT(GPIO_PIN_13);
	}
	if(__HAL_GPIO_EXTI_GET_IT(GPIO_PIN_15) != RESET)
	{
		Clear_Clk_Mon_Status_Err_Cnt();	
		__HAL_GPIO_EXTI_CLEAR_IT(GPIO_PIN_15);
	}
}

