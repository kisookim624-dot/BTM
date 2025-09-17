/************************************************ Include Start ***********************************************/
#include "main.h"
#include "APP_Gpio.h"
#include "APP_Usart.h"
#include "APP_I2c.h"
#include "StrLib.h"
/************************************************ Variable Start ***********************************************/
uint8_t __Ctl_In_Data[INPUT_TOTAL_TRM] = {0,};
uint8_t __Ctl_Out_Data[OUTPUT_TOTAL_TRM] = {0,};

/************************************************ Functions Start ***********************************************/
static void TRM_Input_Check(void);
static void TRM_Output_Control(void);
static void TRM_CTL_DBG(uint8_t ctl_elect, uint8_t onoff);
/************************************************ APP Trm In/Out Control Logic Start ***********************************************/

/*---------------------------------------------------------------------------
|  FUNCTIONS  : TRM_CTL_Task
|  BRIEF      : TRM In/Out Control Task
|  PARAMETERS : *arg
|  RETURNS    : None
+----------------------------------------------------------------------------*/
__NO_RETURN void TRM_CTL_Task(void *arg)
{

	UNUSED(arg);
	osDelay(RTX_DELAY(200U));
	
	for(;;)
	{	
		/* TRM Input Check */
		TRM_Input_Check();
		/*  TRM Output Control*/
		TRM_Output_Control();
		
		osDelay(RTX_DELAY(500U));
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : TRM_Input_Check
|  BRIEF      : TRM In Check Function
|  PARAMETERS : None
|  RETURNS    : None
|  Memo       : 
|				INPUT
|				PG0 - TPM_IN_1(TPM_TEMP_Faultn)
|				PG1 - TPM_IN_2(27M_DETn)
|				PG2 - TPM_ANA_IN_1(TPM_TEMP_Faultn)
|				PG3	- OTHER_SPARE_IN(E_Other_Spare_IN)
+----------------------------------------------------------------------------*/
void TRM_Input_Check(void)
{
	uint8_t led_ctl_flag = 0;

	/* 입력 데이터 확인 시 */
	/* INPUT_TPM_1 */
	if(__Ctl_In_Data[INPUT_TPM_1] == 1)
	{
		I2C_Led_OnOff_Proc(I2C_LOC1, I2C_INPUT1, 1);
	}
	else
	{
		I2C_Led_OnOff_Proc(I2C_LOC1, I2C_INPUT1, 0);
	}
	/* INPUT_TPM_IN_2 */
	if(__Ctl_In_Data[INPUT_TPM_IN_2] == 1)
	{
		I2C_Led_OnOff_Proc(I2C_LOC2, I2C_INPUT2, 1);

	}
	else
	{
		I2C_Led_OnOff_Proc(I2C_LOC2, I2C_INPUT2, 0);
	}
	/* INPUT_TPM_ANA_1 */
	if(__Ctl_In_Data[INPUT_TPM_ANA_1] == 1)
	{
		I2C_Led_OnOff_Proc(I2C_LOC2, I2C_INPUT3, 1);

	}
	else
	{
		I2C_Led_OnOff_Proc(I2C_LOC2, I2C_INPUT3, 0);
	}
	/* INPUT_SPARE */
	if(__Ctl_In_Data[INPUT_SPARE] == 1)
	{

	}
	else
	{

	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : TRM_Output_Control
|  BRIEF      : TRM Out Control Function
|  PARAMETERS : None
|  RETURNS    : None
|  Memo       : 
|
|				OUTPUT
|				PG4 - TPM_OUT_1(SHDN_IN)
|				PG5 - TPM_ANA_OUT_1(PDT_ON)
|				PG6 - TPM_ANA_OUT_2(PDT_TEST_IN)
|				PG8 - OTHER_SPARE_OUT(Spare)
+----------------------------------------------------------------------------*/
void TRM_Output_Control(void)
{
	uint8_t led_ctl_flag = 0;

	/* 입력 데이터 확인 시 */
	/* OUTPUT_TPM_OUT_1 */
	if(__Ctl_Out_Data[OUTPUT_TPM_OUT_1] == 1)
	{
		HAL_GPIO_WritePin(TPM_OUT1_PORT, TPM_OUT1_PIN, GPIO_PIN_SET);
		I2C_Led_OnOff_Proc(I2C_LOC1, I2C_OUTPUT1, 1);
	}
	else
	{
		HAL_GPIO_WritePin(TPM_OUT1_PORT, TPM_OUT1_PIN, GPIO_PIN_RESET);	
		I2C_Led_OnOff_Proc(I2C_LOC1, I2C_OUTPUT1, 0);
	}
	/* OUTPUT_TPM_ANA_OUT_1 */
	if(__Ctl_Out_Data[OUTPUT_TPM_ANA_OUT_1] == 1)
	{
		HAL_GPIO_WritePin(TRM_ANA_OUT_1_PORT, TRM_ANA_OUT_1_PIN, GPIO_PIN_SET);	
		I2C_Led_OnOff_Proc(I2C_LOC2, I2C_OUTPUT2, 1);
	}
	else
	{
		HAL_GPIO_WritePin(TRM_ANA_OUT_1_PORT, TRM_ANA_OUT_1_PIN, GPIO_PIN_RESET);	
		I2C_Led_OnOff_Proc(I2C_LOC2, I2C_OUTPUT2, 0);
	}
	/* OUTPUT_TPM_ANA_OUT_2 */
	if(__Ctl_Out_Data[OUTPUT_TPM_ANA_OUT_2] == 1)
	{
		HAL_GPIO_WritePin(TRM_ANA_OUT_2_PORT, TRM_ANA_OUT_2_PIN, GPIO_PIN_SET);	
		I2C_Led_OnOff_Proc(I2C_LOC2, I2C_OUTPUT3, 1);
	}
	else
	{
		HAL_GPIO_WritePin(TRM_ANA_OUT_2_PORT, TRM_ANA_OUT_2_PIN, GPIO_PIN_RESET);	
		I2C_Led_OnOff_Proc(I2C_LOC2, I2C_OUTPUT3, 0);
	}
	/* OUTPUT_OTHER_SPARE */
	if(__Ctl_Out_Data[OUTPUT_OTHER_SPARE] == 1)
	{
		HAL_GPIO_WritePin(OTHER_SPARE_OUT_PORT, OTHER_SPARE_OUT_PIN, GPIO_PIN_SET);
	}
	else
	{
		HAL_GPIO_WritePin(OTHER_SPARE_OUT_PORT, OTHER_SPARE_OUT_PIN, GPIO_PIN_RESET);
	}
}

/*---------------------------------------------------------------------------
|  FUNCTIONS  : INPUT_CHECK_10ms_Callback
|  BRIEF      : 10ms Period Input Check Function
|  PARAMETERS : *argument
|  RETURNS    : None
|  NOTES	  : 10ms Call back, 채터링 카운트 20
|				-> 200ms동안 입력 확인되야 데이터 Setting
+----------------------------------------------------------------------------*/
void INPUT_CHECK_10ms_Callback(void *argument)
{
	uint8_t input_check[INPUT_TOTAL_TRM] = {0,}; /* Input 체크 변수 */
	static uint8_t input_chatt_cnt[INPUT_TOTAL_TRM] = {0,};	/* 채터링 카운트 변수 */
	uint8_t idx = 0;

	/* GPIO Input 확인 */
	input_check[INPUT_TPM_1] = (uint8_t)HAL_GPIO_ReadPin(TPM_IN_1_PORT, TPM_IN_1_PIN);
	input_check[INPUT_TPM_IN_2] = (uint8_t)HAL_GPIO_ReadPin(TPM_IN_2_PORT, TPM_IN_2_PIN);
	input_check[INPUT_TPM_ANA_1] = (uint8_t)HAL_GPIO_ReadPin(TRM_ANA_IN_1_PORT, TRM_ANA_IN_1_PIN);	
	input_check[INPUT_SPARE] = (uint8_t)HAL_GPIO_ReadPin(OTHER_SPARE_IN_PORT, OTHER_SPARE_IN_PIN);

	/* IN 확인 */
	for(idx = 0; idx < INPUT_TOTAL_TRM; idx++)
	{
		/* 입력이 확인 될경우.. */
		if(input_check[idx] == 1)
		{
			input_chatt_cnt[idx]++;
		}
		/* 입력이 들어오지 않을 경우 */
		else
		{
			input_chatt_cnt[idx] = 0;
			__Ctl_In_Data[idx] = 0;
		}
		
		if(input_chatt_cnt[idx] >= TRMCTL_IN_CHATTERING_TIME)
		{
			input_chatt_cnt[idx] = 0;
			/* 해당 입력 채터링 지연 후 해당 Input 데이터 활성화 */
			__Ctl_In_Data[idx] = 1;
		}
	}
	
}
/************************************************ APP Trm In/Out Control DBG Start ***********************************************/
/*---------------------------------------------------------------------------
|  FUNCTIONS  : TRM_CTL_DBG
|  BRIEF      : TRM Control Debugging Function
|  PARAMETERS : ctl_elect, onoff
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void TRM_CTL_DBG(uint8_t ctl_elect, uint8_t onoff)
{

	eFLG tpm_in1_chk 		= False;
	eFLG tpm_in2_chk 		= False;
	eFLG trm_ana_in1_chk 	= False;
	eFLG other_spare_in_chk = False;

	switch(ctl_elect)
	{
		case DBG_TRMCTL_NONE :
										mprintf("DBG_TRMCTL None..\r\n");
										break;
		case DBG_TRMCTL_TPM_OUT_1 :
										if(onoff == 1) 
										{
											__Ctl_Out_Data[OUTPUT_TPM_OUT_1] = 1;
											mprintf("[Debugging] TPM_OUT1 ON\r\n");
										}
										else
										{
											__Ctl_Out_Data[OUTPUT_TPM_OUT_1] = 0;
											mprintf("[Debugging] TPM_OUT1 OFF\r\n");
										}
										break;
		case DBG_TRMCTL_TRM_ANA_OUT_1 :
										if(onoff == 1) 
										{
											__Ctl_Out_Data[OUTPUT_TPM_ANA_OUT_1] = 1;
											mprintf("[Debugging] TRM_ANA_OUT1 ON\r\n");
										}
										else
										{
											__Ctl_Out_Data[OUTPUT_TPM_ANA_OUT_1] = 0;
											mprintf("[Debugging] TRM_ANA_OUT1 OFF\r\n");
										}		
										break;
		case DBG_TRMCTL_TRM_ANA_OUT_2 :
										if(onoff == 1) 
										{
											__Ctl_Out_Data[OUTPUT_TPM_ANA_OUT_2] = 1;
											mprintf("[Debugging] TRM_ANA_OUT2 ON\r\n");
										}
										else
										{
											__Ctl_Out_Data[OUTPUT_TPM_ANA_OUT_2] = 0;
											mprintf("[Debugging] TRM_ANA_OUT2 OFF\r\n");
										}		
										break;
		case DBG_TRMCTL_OTHER_SPARE_OUT :
										if(onoff == 1) 
										{
											__Ctl_Out_Data[OUTPUT_OTHER_SPARE] = 1;
											mprintf("[Debugging] Other Spare Out ON\r\n");
										}
										else
										{
											__Ctl_Out_Data[OUTPUT_OTHER_SPARE] = 0;
											mprintf("[Debugging] Other Spare Out OFF\r\n");
										}		
										break;		
		case DBG_TRMCTL_IN :
										tpm_in1_chk = (eFLG)HAL_GPIO_ReadPin(TPM_IN_1_PORT, TPM_IN_1_PIN);
										tpm_in2_chk = (eFLG)HAL_GPIO_ReadPin(TPM_IN_2_PORT, TPM_IN_2_PIN);
										trm_ana_in1_chk = (eFLG)HAL_GPIO_ReadPin(TRM_ANA_IN_1_PORT, TRM_ANA_IN_1_PIN);
										other_spare_in_chk = (eFLG)HAL_GPIO_ReadPin(OTHER_SPARE_IN_PORT, OTHER_SPARE_IN_PIN);

										mprintf("[HAL_IN]tpm in 1 -> %d tpm in 2 -> %d\r\n", tpm_in1_chk, tpm_in2_chk);
										mprintf("[HAL_IN]trm_ana_in 1 -> %d spare -> %d\r\n", trm_ana_in1_chk, other_spare_in_chk);
										mprintf("[CHTT_IN]Input Data -> %d %d %d %d\n", __Ctl_In_Data[0], __Ctl_In_Data[1], __Ctl_In_Data[2], __Ctl_In_Data[3]);
										break;
	}
}

/*---------------------------------------------------------------------------
|  FUNCTIONS  : TPM_Cmd_Test
|  BRIEF      : TRM Cmd Test Function
|  PARAMETERS : *Printf, format[], szArg
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void TPM_Cmd_Test(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg)
{
	CHAR08		*szName = NULL, *szNext = NULL;
	
	szName = String_Assort_Word(szArg, &szNext);
	
	if (0)
	{
	}
	else if(strcmp(szName, "OUT1ON") == 0)
	{
		TRM_CTL_DBG(DBG_TRMCTL_TPM_OUT_1, 1);
	}
	else if(strcmp(szName, "OUT1OFF") == 0)
	{
		TRM_CTL_DBG(DBG_TRMCTL_TPM_OUT_1, 0);
	}	
	else if(strcmp(szName, "OUT2ON") == 0)
	{
		TRM_CTL_DBG(DBG_TRMCTL_TRM_ANA_OUT_1, 1);
	}
	else if(strcmp(szName, "OUT2OFF") == 0)
	{
		TRM_CTL_DBG(DBG_TRMCTL_TRM_ANA_OUT_1, 0);
	}	
	else if(strcmp(szName, "OUT3ON") == 0)
	{
		TRM_CTL_DBG(DBG_TRMCTL_TRM_ANA_OUT_2, 1);
	}
	else if(strcmp(szName, "OUT3OFF") == 0)
	{
		TRM_CTL_DBG(DBG_TRMCTL_TRM_ANA_OUT_2, 0);
	}	
	else if(strcmp(szName, "OUT4ON") == 0)
	{
		TRM_CTL_DBG(DBG_TRMCTL_OTHER_SPARE_OUT, 1);
	}
	else if(strcmp(szName, "OUT4OFF") == 0)
	{
		TRM_CTL_DBG(DBG_TRMCTL_OTHER_SPARE_OUT, 0);
	}	
	else if(strcmp(szName, "IN") == 0)
	{
		TRM_CTL_DBG(DBG_TRMCTL_IN, 0);
	}	
	else
	{
		Printf("TPM Test Commend Retry..\r\n");
	}
}



