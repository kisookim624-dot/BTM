/************************************************ Include Start ***********************************************/
#include "main.h"
#include "BSP_I2c.h"
#include "APP_Dbg.h"
#include "APP_Rtx.h"
#include "APP_Usart.h"
#include "StrLib.h"
#include "UsrCmdlnp.h"
/************************************************ Variable Start ***********************************************/
I2c_In_Status I2C_Status_In = {0,};
Fault_Status  Board_Fault_Status = {0,};
uint8_t Clk_Mon_Status_Err_Cnt = 0;
/************************************************ Functions Start ***********************************************/
static void Power_Check(uint8_t* i2c_buf);
static void Check_Clk_Mon_Status(void);
/************************************************ APP DBG Logic Start ***********************************************/

/*---------------------------------------------------------------------------
|  FUNCTIONS  : DBG_Task
|  BRIEF      : Debugging Task
|  PARAMETERS : *arg
|  RETURNS    : None
+----------------------------------------------------------------------------*/
__NO_RETURN void DBG_Task(void *arg)
{
	uint8_t tim_start_flag = 0;
	UNUSED(arg);
	osDelay(RTX_DELAY(200U));
	
	for(;;)
	{
		/* OS Timer 사용 시, Kenal 시작 이후에 Timer를 생성해야되기 때문에,
		   Kenal 시작 후 생성하도록 작업 */
		if(tim_start_flag == 0)
		{
			Timer_OS_Start();
			tim_start_flag = 1;
		}
		osDelay(RTX_DELAY(100U));
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : POWER_MON_100ms_Callback
|  BRIEF      : 100ms Period Power Monitering Function
|  PARAMETERS : *argument
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void POWER_MON_100ms_Callback(void *argument)
{
	static uint8_t i2c2_buf[4] = {0,};
	
	/* I2C Read.. */
	BSP_I2C_Receive(I2C2_1_READ_ADDR, i2c2_buf, 2);
	Power_Check(i2c2_buf);

	/* CPLD Clock Check Function */
	Check_Clk_Mon_Status();
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Power_Check
|  BRIEF      : Power Check Function
|  PARAMETERS : None
|  RETURNS    : None
|
|				I2C_3V3_N_UV = 0,
|				I2C_3V3_N_OV,
|				I2C_5V0_N_UV,
|				I2C_RESERVE1,
|				I2C_SPARE1,
|				I2C_SPARE2,
|				I2C_BD0,
|				I2C_BD1,
+----------------------------------------------------------------------------*/
void Power_Check(uint8_t* i2c_buf)
{
	uint8_t st_chk = 0;
	static uint8_t cnt = 0;
	
	/* 상태체크 변수 반전 */
	I2C_Status_In.value = ~(*(i2c_buf + 0));
	/* Board Id 확인 */
	g_board_board_id0 = I2C_Status_In.bit.bd_id0;
	g_board_board_id1 = I2C_Status_In.bit.bd_id1;
	
	/* I2C Input Check Debugging */
	if(i2c_in_dbg == 1)
	{
		if(++cnt == 5)
		{
			mprintf("I2C Status In Check -> 0X%02x\n", I2C_Status_In.value);
			cnt = 0;
		}
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Check_Clk_Mon_Status
|  BRIEF      : CPLD Clock Monitering Function
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Check_Clk_Mon_Status(void)
{
	/* Clock Monitor Err Count Add */
	Clk_Mon_Status_Err_Cnt++;

	if (Clk_Mon_Status_Err_Cnt > (uint8_t)ERR_MAX_CNT) /* Error Count > 25 */
	{
		PRINTF_ERROR("CLK MON STATUS ERROR\n");
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Clear_Clk_Mon_Status_Err_Cnt
|  BRIEF      : CPLD Clock Monitering Function
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Clear_Clk_Mon_Status_Err_Cnt(void)
{
	/* Clock Monitor Err Count Clear */
	Clk_Mon_Status_Err_Cnt = 0;
}
/************************************************ APP DBG Command Start ***********************************************/


