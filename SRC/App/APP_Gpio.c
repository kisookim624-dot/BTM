/************************************************ Include Start ***********************************************/
#include "main.h"
#include "APP_Gpio.h"
#include "APP_Usart.h"
#include "APP_I2c.h"
#include "StrLib.h"
/************************************************ Variable Start ***********************************************/

/************************************************ Functions Start ***********************************************/
/************************************************ APP GPIO Logic Start ***********************************************/




/************************************************ APP GPIO DBG Start ***********************************************/

/*---------------------------------------------------------------------------
|  FUNCTIONS  : GPIO_Cmd_Test
|  BRIEF      : GPIO Cmd Test Function
|  PARAMETERS : *Printf, format[], szArg
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void GPIO_Cmd_Test(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg)
{
	CHAR08		*szName = NULL, *szNext = NULL;
	
	szName = String_Assort_Word(szArg, &szNext);
	
	if (0)
	{
	}
	else if(strcmp(szName, "OUT1ON") == 0)
	{
		HAL_GPIO_WritePin(TPM_OUT1_PORT, TPM_OUT1_PIN, GPIO_PIN_SET);
		I2C_Led_OnOff_Proc(I2C_LOC1, I2C_OUTPUT1, 1);
	}
	else if(strcmp(szName, "OUT1OFF") == 0)
	{
		HAL_GPIO_WritePin(TPM_OUT1_PORT, TPM_OUT1_PIN, GPIO_PIN_RESET);	
		I2C_Led_OnOff_Proc(I2C_LOC1, I2C_OUTPUT1, 0);
	}	
	else if(strcmp(szName, "OUT2ON") == 0)
	{
		HAL_GPIO_WritePin(TRM_ANA_OUT_1_PORT, TRM_ANA_OUT_1_PIN, GPIO_PIN_SET);	
		I2C_Led_OnOff_Proc(I2C_LOC2, I2C_OUTPUT2, 1);
	}
	else if(strcmp(szName, "OUT2OFF") == 0)
	{
		HAL_GPIO_WritePin(TRM_ANA_OUT_1_PORT, TRM_ANA_OUT_1_PIN, GPIO_PIN_RESET);	
		I2C_Led_OnOff_Proc(I2C_LOC2, I2C_OUTPUT2, 0);
	}	
	else if(strcmp(szName, "OUT3ON") == 0)
	{
		HAL_GPIO_WritePin(TRM_ANA_OUT_2_PORT, TRM_ANA_OUT_2_PIN, GPIO_PIN_SET);	
		I2C_Led_OnOff_Proc(I2C_LOC2, I2C_OUTPUT3, 1);
	}
	else if(strcmp(szName, "OUT3OFF") == 0)
	{
		HAL_GPIO_WritePin(TRM_ANA_OUT_2_PORT, TRM_ANA_OUT_2_PIN, GPIO_PIN_RESET);	
		I2C_Led_OnOff_Proc(I2C_LOC2, I2C_OUTPUT3, 0);
	}	
	else if(strcmp(szName, "OUT4ON") == 0)
	{
		HAL_GPIO_WritePin(OTHER_SPARE_OUT_PORT, OTHER_SPARE_OUT_PIN, GPIO_PIN_SET);
	}
	else if(strcmp(szName, "OUT4OFF") == 0)
	{
		HAL_GPIO_WritePin(OTHER_SPARE_OUT_PORT, OTHER_SPARE_OUT_PIN, GPIO_PIN_RESET);
	}
	/* GPIO Main Control */
	else if(strcmp(szName, "PWRON") == 0)
	{
		HAL_GPIO_WritePin(CPU_PWR_ALM_PORT, CPU_PWR_ALM_PIN, GPIO_PIN_SET);
	}  	
	else if(strcmp(szName, "PWROFF") == 0)
	{
		HAL_GPIO_WritePin(CPU_PWR_ALM_PORT, CPU_PWR_ALM_PIN, GPIO_PIN_RESET);
	}
	else if(strcmp(szName, "WDGHOLDON") == 0)
	{
		HAL_GPIO_WritePin(WDOG_HOLD_PORT, WDOG_HOLD_PIN, GPIO_PIN_SET);
	}  	
	else if(strcmp(szName, "WDGHOLDOFF") == 0)
	{
		HAL_GPIO_WritePin(WDOG_HOLD_PORT, WDOG_HOLD_PIN, GPIO_PIN_RESET);
	}
	else
	{
		Printf("GPIO Test Commend Retry..\r\n");
	}
}


