/**
  ******************************************************************************
  * @file    APP_EMMC.c 
  * @author  Ki Soo, Kim
  * @email	 kskim@csin.kr
  * @version V0.1
  * @date    9-Sep-2025
  * @brief   EMMC Memory APP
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
#include "BSP_Spi.h"
#include "APP_Spi.h"
/************************************************ Include Stop ***********************************************/

/************************************************ Variable Start ***********************************************/
static uint8_t table_sector[512] = {0,};
/************************************************ Variable Stop ***********************************************/


/************************************************ Functions Start ***********************************************/
//static void EmmcTableGet(void);

#ifdef DEBUG
static void EMMC_Write_Cmd_Test(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg);
static void EMMC_Read_Cmd_Test(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg);
static void EMMC_Erase_Cmd_Test(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg);
#endif
/************************************************ Functions Stop ***********************************************/

/************************************************ APP Emmc Logic Start ***********************************************/
/*---------------------------------------------------------------------------
|  FUNCTIONS  : LOG_MANAGE_TASK
|  BRIEF      : Log 관리 테스크
|  PARAMETERS : *arg
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void LOG_MANAGE_TASK(void *arg)
{
	osStatus_t evt;
	uint8_t   emmc_buffer[512];
	uint8_t	  write_size = 0;
	
	UNUSED(arg);
	osDelay(RTX_DELAY(200U));

	for(;;)
	{
		evt = osEventFlagsWait(log_evtHandle, TOTAL_LOG_EVT, osFlagsWaitAny, osWaitForever);
		if(EVENT_CHECK(evt, TOTAL_LOG_EVT))
		{
			//test write..

			
			
		}
	}
}
#if 0
/*---------------------------------------------------------------------------
|	FUNCTIONS	| EmmcTableGet
|	BRIEF		| Get the log table stored in eMMC.
|				| If the versions are different, delete the existing table
|				| and set the table values ??for the new version.
|	PARAMETERS	| none
|	RETURNS		| none
+----------------------------------------------------------------------------*/
void EmmcTableGet(void)
{
	uint32_t crc;
	uint8_t cnt = 0;

	// table crc check
	do
	{
		Bsp_EMMC_Read((uint8_t *)&table_sector, EMMC_LOG_TABLE_ADDR, 1U);
		crc = dx_crc_32_def(dx_crc_32_def_init(0xFFFFFFFFU), (uint8_t *)table_sector, (sizeof(LogTable) - 4));
		// Log table Validation error
		if(p_table->crc != crc)
		{
			cnt++;
			if(cnt > 3)
			{
				p_table->crc = crc;
				EmmcTableUpdate((uint8_t *)&table_sector);

				mprintf("eMMC table crc error\n");
			}
			osDelay(RTX_DELAY(50U));
		}
	} while(p_table->crc != crc);

	// table version check
	if(p_table->ver != table_default.ver)
	{
		memset(table_sector, 0, 512U);
		memcpy(table_sector, (uint8_t *)&table_default, sizeof(LogTable));
		p_table->crc = dx_crc_32_def(dx_crc_32_def_init(0xFFFFFFFFU), (uint8_t *)table_sector, (sizeof(LogTable) - 4));
		EmmcTableUpdate((uint8_t *)&table_sector);

		mprintf("eMMC table version mismatch\n");
	}
	else
	{
		mprintf("eMMC table get OK\n");
	}
}
#endif
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Erase_log
|  BRIEF      : Erase Log Function
|  PARAMETERS : ulStartSector, ulEndSector
|  RETURNS    : Erase Result
+----------------------------------------------------------------------------*/
int32_t Erase_log(uint32_t ulStartSector, uint32_t ulEndSector)
{
	int32_t rtn = RTN_ERROR;
	
//	ClearBlockInfo();

	if((ulStartSector > ulEndSector) || (ulEndSector >= EMMC_BLOCK_END_ADDR))
	{
		rtn = RTN_ERROR;
		PRINTF_LOG("Erase Address Wrong 0x%08X ~ 0x%08X\n",ulStartSector, ulEndSector);
	}
	else
	{
		rtn = Bsp_EMMC_Erase(ulStartSector, ulEndSector);
		
		if(rtn == 0)
		{
			PRINTF_LOG("Erase OK : Address  0x%08X ~ 0x%08X\n",ulStartSector, ulEndSector);
		}
		else
		{
			PRINTF_LOG("Erase Fail : Address  0x%08X ~ 0x%08X\n",ulStartSector, ulEndSector);
		}
	}

	return rtn;
}
/************************************************ APP Emmc CMD Logic Start ***********************************************/
#ifdef DEBUG
/*---------------------------------------------------------------------------
|  FUNCTIONS     : UsrCmd_EMMC
|  BRIEF         : eMMC 시험
|  PARAMETERS    : none
|  RETURNS       : none
+----------------------------------------------------------------------------*/
void UsrCmd_EMMC(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg)
{
	IDX32	idx = 0U;
	CHAR08	*szOptn, *szNext;
	PRIVATE typeCMD 	CMD_EMMC[] =
	{
		{"WRITE",		&EMMC_Write_Cmd_Test},
		{"READ",		&EMMC_Read_Cmd_Test},	
	};
	
	PRIVATE NBR32		NbrOfCmd = (sizeof(CMD_EMMC) / sizeof(CMD_EMMC[0]));

	szOptn = String_Assort_Word(szArg, &szNext);
	if (*szOptn != '\0')
	{
		/* step2. 일치하는 옵션 문자열을 찾아 관련 디버그 함수를 수행하고 종료 */
		for (idx = 0U; idx < NbrOfCmd; idx++)
		{
			if (String_Cmpr_CaseInsens(&CMD_EMMC[idx].szCmd[0], szOptn) == (INTG32)SAME)
			{
				CMD_EMMC[idx].pFuncCmd(Printf, szNext);
				break;
			}
		}

		/* step3. 일치하는 옵션 문자열이 없다면
					도움말을 보여주고 종료 */
		if (idx == NbrOfCmd)
		{
			Printf("EMMC Cmd Input Please !!\n");
		}
	}
	else
	{
		//
	}

	return;
}
/*---------------------------------------------------------------------------
|  FUNCTIONS     : UsrCmd_WriteEMMCFun
|  BRIEF         : eMMC 시험
|  PARAMETERS    : none
|  RETURNS       : none
+----------------------------------------------------------------------------*/
void EMMC_Write_Cmd_Test(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg)
{
	char str_test_buf[1024 * 3];
	int val;
	int rtn;
	
	int i;
	uint8_t my_buffer[512];
	
	for(i=0;i<512;i++)
	{
		my_buffer[i] = (uint8_t)((i +1) % 256);
	}
	
	val = String_Cnvt_AscToInteger(szArg);
	rtn = Bsp_EMMC_Write(my_buffer, (uint32_t)val, 1U);
	
	if(rtn == 0)
	{
		HEXA_VIEW_LOG((uint8_t *)my_buffer, 512, 8);
	}
	else
	{
		mprintf("Bsp_EMMC_Write error\n");
	}

}
/*---------------------------------------------------------------------------
|  FUNCTIONS     : UsrCmd_ReadEMMCFun
|  BRIEF         : eMMC 시험
|  PARAMETERS    : none
|  RETURNS       : none
+----------------------------------------------------------------------------*/
void EMMC_Read_Cmd_Test(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg)
{
	int val;
	int rtn;
	
	int i;
	uint8_t my_buffer[512];
	
	val = String_Cnvt_AscToInteger(szArg);
	rtn = Bsp_EMMC_Read(my_buffer,(uint32_t)val, 1U);
	if(rtn == 0)
	{		
		mprintf("\n");
		mprintf("Cnt : %u\n", my_buffer[0]);
		mprintf("Sector : %u\n", my_buffer[4]);
		
		HEXA_View_new((uint8_t *)"[LOG Read Data]", my_buffer, 512, 8);
	}
	else
	{
		mprintf("Bsp_EMMC_Read error\n");
	}
}
#endif
/************************************************ APP Emmc Logic Stop ***********************************************/

