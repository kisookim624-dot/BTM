/**
  ******************************************************************************
  * @file    APP_I2C.c 
  * @author  Ki Soo, Kim
  * @email	 kskim@csin.kr
  * @version V0.1
  * @date    16-Sep-2025
  * @brief   I2C 통신 APP
  ******************************************************************************
  * @attention
  *		V0.1		initial version
  *
  ******************************************************************************
  */
/************************************************ Include Start ***********************************************/
#include "main.h"
#include "BSP_I2c.h"
#include "APP_I2c.h"
#include "APP_Usart.h"
#include "StrLib.h"
/************************************************ Include Stop ***********************************************/

/************************************************ Variable Start ***********************************************/
static uint8_t i2c_buf[4] = {0xFF, 0xFF, 0xFF, 0xFF};
uint8_t led_timer[I2C_TOTAL_LOC][I2C_LOC_TOTAL_LED] = {0,};
/************************************************ Variable Stop ***********************************************/

/************************************************ Functions Start ***********************************************/
static void I2C_LED_Time_Check(void);
static void I2C_Cmd_OUT_ON_Test(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg);
static void I2C_Cmd_OUT_OFF_Test(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg);
/************************************************ Functions Stop ***********************************************/

/************************************************ APP I2C Logic Start ***********************************************/
/*---------------------------------------------------------------------------
|  FUNCTIONS  : I2C_TASK
|  BRIEF      : I2C Control Task
|  PARAMETERS : *arg
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void I2C_TASK(void *arg)
{
	UNUSED(arg);
	osDelay(RTX_DELAY(200U));

	for(;;)
	{
		/* I2C LED Time Check */
		I2C_LED_Time_Check();
		osDelay(RTX_DELAY(1));
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : I2C_LED_Time_Check
|  BRIEF      : I2C LED On -> OFF Time Check Function
|  PARAMETERS : *arg
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void I2C_LED_Time_Check(void)
{
	uint8_t i2c_loc_idx = 0;
	uint8_t i2c_ctl_idx = 0;
	
	for(i2c_loc_idx = 0; i2c_loc_idx  < I2C_TOTAL_LOC; i2c_loc_idx++)
	{
		for(i2c_ctl_idx = 0; i2c_ctl_idx < I2C_LOC_TOTAL_LED; i2c_ctl_idx++)
		{
			if(led_timer[i2c_loc_idx][i2c_ctl_idx] > 0)
			{
				led_timer[i2c_loc_idx][i2c_ctl_idx]--;
			}
			else
			{
				I2C_LED_ON_CLR(i2c_buf[i2c_loc_idx], i2c_ctl_idx);
				BSP_I2C_Send(I2C2_2_WRITE_ADDR, i2c_buf, 2);
			}
		}
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : I2C_LED_ON_OFF_Timer
|  BRIEF      : I2C LEd On Control, Timer Setting Function
|  PARAMETERS : *arg
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void I2C_LED_ON_OFF_Timer(uint8_t i2c_loc, uint8_t i2c_ctl_buf, uint8_t time)
{
	I2C_LED_ON_SET(i2c_buf[i2c_loc], i2c_ctl_buf);	/* LED ON */	
	led_timer[i2c_loc][i2c_ctl_buf] = time; /* LED ON 타임 유지시간 지정 */
	BSP_I2C_Send(I2C2_2_WRITE_ADDR, i2c_buf, 2);
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : I2C_Led_Toggle_Proc
|  BRIEF      : II2C_Led Toggle Function
|  PARAMETERS : i2c_loc : I2c IC 위치, i2c_ctl_buf : LED Ctl 버퍼,
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void I2C_Led_Toggle_Proc(uint8_t i2c_loc, uint8_t i2c_ctl_buf)
{
	static uint8_t toggle_led[I2C_TOTAL_LOC][I2C_LOC_TOTAL_LED] = {0,};

	/* LED Toggle */
	if(toggle_led[i2c_loc][i2c_ctl_buf] == 0) 
	{
		toggle_led[i2c_loc][i2c_ctl_buf] = 1;
	}
	else
	{
		toggle_led[i2c_loc][i2c_ctl_buf] = 0;
	}
	
	if(toggle_led[i2c_loc][i2c_ctl_buf] == 1)	/* LED ON 명령일 경우 */
	{
		I2C_LED_ON_SET(i2c_buf[i2c_loc], i2c_ctl_buf);
	}
	else	/* LED OFF 명령일 경우 */
	{
		I2C_LED_ON_CLR(i2c_buf[i2c_loc], i2c_ctl_buf);
	}
	/* BSP I2C Send */
	BSP_I2C_Send(I2C2_2_WRITE_ADDR, i2c_buf, 2);
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : I2C_Led_OnOff_Proc
|  BRIEF      : II2C_Led On/Off Function
|  PARAMETERS : i2c_loc : I2c IC 위치, i2c_ctl_buf : LED Ctl 버퍼,
|				onoff : on/off flag
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void I2C_Led_OnOff_Proc(uint8_t i2c_loc, uint8_t i2c_ctl_buf, uint8_t onoff)
{
	if(onoff == 1)	/* LED ON 명령일 경우 */
	{
		I2C_LED_ON_SET(i2c_buf[i2c_loc], i2c_ctl_buf);
	}
	else	/* LED OFF 명령일 경우 */
	{
		I2C_LED_ON_CLR(i2c_buf[i2c_loc], i2c_ctl_buf);
	}
	
	/* BSP I2C Send */
	BSP_I2C_Send(I2C2_2_WRITE_ADDR, i2c_buf, 2);
}
/************************************************ APP I2C CMD Logic Start ***********************************************/
/*---------------------------------------------------------------------------
|  FUNCTIONS  : I2C_Cmd_Test
|  BRIEF      : I2C Test Cmd Function
|  PARAMETERS : *Printf, format[], szArg
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void I2C_Cmd_Test(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg)
{
	CHAR08		*szName = NULL, *szNext = NULL;
    ATOZ Cmd_Kind[] = { "OUTON", "OUTOFF", "IN"};
    
	szName = String_Assort_Word(szArg, &szNext);
	
	if (0)
	{
	}
	/* I2C OUT ON Debugging */
    else if(String_Cmpr_CaseInsens(Cmd_Kind[0], szName) == (INTG32)SAME)
    {
    	I2C_Cmd_OUT_ON_Test(Printf,szNext);
    }
	/* I2C OUT OFF Debugging */
    else if(String_Cmpr_CaseInsens(Cmd_Kind[1], szName) == (INTG32)SAME)
    {
    	I2C_Cmd_OUT_OFF_Test(Printf,szNext);
    }
	/* I2C IN Debugging */
    else if(String_Cmpr_CaseInsens(Cmd_Kind[2], szName) == (INTG32)SAME)
    {
    	if(i2c_in_dbg == 0)
    	{	
    		i2c_in_dbg = 1;
    		Printf("I2c In Debugging on\n");
    	}
    	else
    	{	
    		i2c_in_dbg = 0;    		
    		Printf("I2c In Debugging off\n");
    	}
    }    
	else
	{
		Printf("I2C Test Commend Retry..\r\n");
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : I2C_Cmd_OUT_ON_Test
|  BRIEF      : I2C Test Out Cmd Function
|  PARAMETERS : *Printf, format[], szArg
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void I2C_Cmd_OUT_ON_Test(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg)
{
    CHAR08	*szOptn, *szNext;
    INTG32 i2c_flag;
    uint8_t loc = 0;
    uint8_t on_off = 1;
    
    szOptn	= String_Assort_Word(szArg, &szNext);
    
    if (*szOptn == '\0')
    {
        Printf("Input I2C Out Ch... \n");
    }
    else
    {
        i2c_flag = 0;
        i2c_flag = String_Cnvt_AscToInteger(szOptn);

		if(i2c_flag > 7)
		{
			loc = 1;
			i2c_flag -= 8;
		}
		else
		{
			loc = 0;
		}
		I2C_Led_OnOff_Proc(loc, i2c_flag, on_off);

        Printf("I2c Out ON Data Set\n");
    }  

}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : I2C_Cmd_OUT_ON_Test
|  BRIEF      : I2C Test Out Cmd Function
|  PARAMETERS : *Printf, format[], szArg
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void I2C_Cmd_OUT_OFF_Test(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg)
{
    CHAR08	*szOptn, *szNext;
    INTG32 i2c_flag;
    uint8_t loc = 0;
    uint8_t on_off = 0;
    
    szOptn	= String_Assort_Word(szArg, &szNext);
    
    if (*szOptn == '\0')
    {
        Printf("Input I2C Out Ch... \n");
    }
    else
    {
        i2c_flag = 0;
        i2c_flag = String_Cnvt_AscToInteger(szOptn);

		if(i2c_flag > 7)
		{
			loc = 1;
			i2c_flag -= 8;
		}
		else
		{
			loc = 0;
		}
		I2C_Led_OnOff_Proc(loc, i2c_flag, on_off);

        Printf("I2c Out OFF Data Set\n");
    }  
}
/************************************************ APP I2C Logic End ***********************************************/

