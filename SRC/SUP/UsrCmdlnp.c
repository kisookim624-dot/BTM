/*****************************************************************************
 * Filename:	UserCmdInp.c												 *
 *																			 *
 * Author:		LWG													 		 *
 * 				CSIN TECH		Bucheon-si, South Korea						 *
 * 																			 *
 * Datum:		2022 .02 . 18												 *
 *																			 *
 * Description:					 				 							 *
 *																			 *
 * CPU : STM32F7															 *
 *																			 *
 ****************************************************************************/

/* ------------------------------- Includes ----------------------------------*/
#include "main.h"
#include "project_def.h"
#include <stdio.h>                      /* Standard I/O .h-file               */
#include <ctype.h>                      /* Character functions                */
#include <string.h>                     /* String and memory functions        */
#include <time.h>
#include "CSIN_TYPE.H"
#include "UsrCmdlnp.h"
#include "APP_Rtx.h"
#include "APP_Usart.h"
#include "MemLib.h"
#include "StrLib.h"
#include "APP_Gpio.h"
#include "APP_I2c.h"
#include "APP_Dbg.h"
#include "APP_Ethernet.h"
#include "APP_EMMC.h"
#include "APP_Spi.h"
#include "BSP_Spi.h"
/* ------------------------------- Includes End ------------------------------*/

/* ------------------------------- Private typedef ---------------------------*/


/* ------------------------------- Private typedef End -----------------------*/
/* ------------------------------- Private define ----------------------------*/
/* ------------------------------- Private define End ------------------------*/
/* ------------------------------- Private macro -----------------------------*/
/* ------------------------------- Private macro End -------------------------*/
/* ------------------------------- Private variables -------------------------*/
typeUsrInpCmd	UsrInpCmd;
PRIVATE ATOZ	szPrompt  = "CSIN TECH>";

/* ------------------------------- Private variables End ---------------------*/
/* ------------------------------- Public variables --------------------------*/
/* ------------------------------- Public variables End ----------------------*/
/* ------------------------------- Private function prototypes ---------------*/
static void	Send_ClearLine(void (*Send)(DATA08 data[], SIZE32 size));
static void	Send_PrevCmdLine(void (*Send)(DATA08 data[], SIZE32 size), void (*Printf)(const CHAR08 format[], ...));
static eUsrCmdType UsrCmd_Process_DirectionKey(DATA08 pBuf[],
							CNT32 *pCnt,
							void (*Send)(DATA08 data[], SIZE32 size),
							void (*Printf)(const CHAR08 format[], ...),
							DATA08 bufEcho[],
							SIZE32 *psizeEcho);
static void UsrCmd_Process_UpKey(DATA08 pBuf[], 
					CNT32 *pCnt, 
					void (*Send)(DATA08 data[], SIZE32 size), 
					void (*Printf)(const CHAR08 format[], ...), 
					DATA08 bufEcho []);
static void UsrCmd_Process_DownKey(DATA08 pBuf[], 
						CNT32 *pCnt, 
						void (*Send)(DATA08 data[], SIZE32 size), 
						void (*Printf)(const CHAR08 format[], ...), 
						DATA08 bufEcho[]);
static eUsrCmdType	UsrCmd_Process_LastChar(DATA08 pBuf[], 
						CNT32 *pCnt, 
						void (*Send)(DATA08 data[], SIZE32 size), 
						void (*Printf)(const CHAR08 format[], ...), 
						DATA08 bufEcho[], 
						SIZE32 *psizeEcho);
static void UsrCmd_Help(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg);
static void TestCmd_Help(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg);
static void UsrCmd_Version(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg);
static void UsrCmd_History(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg);
void UsrCmd_DBG(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg);
void UsrCmd_COM(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg);
void UsrCmd_BALISE(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg);
void UsrCmd_TEST(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg);
void UsrCmd_TASK_MON(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg);


const typeCMD	UsrInpCMD[] =
	{
		{"HELP",		UsrCmd_Help},
		{"VER",			UsrCmd_Version},
		{"DBG",			UsrCmd_DBG},
		{"COM", 		UsrCmd_COM},		
		{"BALISE", 		UsrCmd_BALISE},
		{"TEST", 		UsrCmd_TEST},
		{"EMMC", 		UsrCmd_EMMC},
		{"ETHINFO", 	UsrCmd_NET_INFO},
		{"TASK",		UsrCmd_TASK_MON},
        {"CMDHIS",		UsrCmd_History},
/* END */
		{NULL, NULL}
	};
uint16_t dbg_flag;
uint16_t com_flag;
/* ------------------------------- Private function prototypes End -----------*/


/* ------------------------------- Public functions --------------------------*/
/*---------------------------------------------------------------------------
|  FUNCTIONS     : UsrCmd_Help
|  BRIEF         : 
|  PARAMETERS    : *Printf, format[], szArg
|  RETURNS       : None
+----------------------------------------------------------------------------*/
void UsrCmd_Help(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg)
{
	Printf("\r\n*********** Help Information START haha ***********");
	
	Printf("\n--KEY :\n");
	Printf("ESC  : User command input mode (Log output off)\n");
	Printf("UP   : History up\n");
	Printf("DOWN : History down\n");

	Printf("\n--Common :\n");
	
	Printf("1) HELP\r\n");
	Printf("2) VER\r\n");
	Printf("3) DBG : [ERROR] [422] [CAN] [SPI] [DGNS] [LOG] [BALISELOC] [BALISECAN]\r\n");
	Printf("4) COM : [CANTX] [CANTX] [422TX] [422RX] [SPITX] [SPIRX] [ETHTX] [ETHRX] [LOG]\r\n");	
	Printf("5) BALISE : [LOC] [CAN] [DBG]\r\n");	
	Printf("6) TEST : [I2C] [GPIO]\r\n");	
	Printf("7) EMMC : [WRITE] [READ] [ERASE] [TIME]\r\n");
	Printf("5) NETINFO\r\n");
	Printf("7) TASKMON\r\n");
	Printf("8) CMDHIS   : History Commend\r\n");
	
	Printf("*********** Help Information END haha ***********\r\n");
}
/*---------------------------------------------------------------------------
|  FUNCTIONS     : TestCmd_Help
|  BRIEF         : 
|  PARAMETERS    : None
|  RETURNS       : None
+----------------------------------------------------------------------------*/
void TestCmd_Help(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg)
{
	Printf("\r\n*********** Test Help Information START haha ***********");
	
	Printf("\n--Test Command List :\n");
	
	Printf("1) TPM\r\n");
	Printf("2) I2C\r\n");
	Printf("3) GPIO\r\n");

	Printf("*********** Test Help Information END haha ***********\r\n");
}
/*---------------------------------------------------------------------------
|  FUNCTIONS     : BootLogDisp
|  BRIEF         : 
|  PARAMETERS    : None
|  RETURNS       : none
+----------------------------------------------------------------------------*/
void BootLogDisp(void)
{
	mprintf("\r\n*********** Start Program ***********\r\n");
	mprintf("[Product Information]\r\n");	
	mprintf("Product : %s\r\n", PRODUCT_NAME);
	mprintf("Project : %s\r\n", PROJECT_NAME);	
	mprintf("Version : %d.%02d\r\n", VERSION_MAJOR, VERSION_MINOR);
	mprintf("Date : %s %s\r\n", __DATE__, __TIME__);
	mprintf("BOARD MASTER ID = %d\r\n", g_board_master_id);
	mprintf("BOARD ID 0      = %d\r\n", g_board_board_id0);
	mprintf("BOARD ID 1      = %d\r\n", g_board_board_id1);	
	mprintf("\r\n");
}
/*---------------------------------------------------------------------------
|  FUNCTIONS     : UsrCmd_Parse_Input
|  BRIEF         : 
|  PARAMETERS    : 
|  RETURNS       : 
+----------------------------------------------------------------------------*/
eUsrCmdType	UsrCmd_Parse_Input(DATA08 pBuf[], CNT32 *pCnt, void (*Send)(DATA08 data[], SIZE32 size), void (*Printf)(const CHAR08 format[], ...))
{
	DATA08 			bufEcho[5];
    SIZE32 			sizeEcho = 0U;
	eUsrCmdType 	eInpType;

  /* Find Direction Arrow Key Code */
  if( (*pCnt > 2U) && 
	(pBuf[*pCnt - 3U] == 0x1BU) && 
	(pBuf[*pCnt - 2U] == 0x5BU))
  {
		eInpType = UsrCmd_Process_DirectionKey(pBuf, pCnt, Send, Printf, bufEcho, &sizeEcho);
  }
	else
	{
	  bufEcho[4] = pBuf[*pCnt - 1U];
		eInpType = UsrCmd_Process_LastChar(pBuf, pCnt, Send, Printf, bufEcho, &sizeEcho);
	}

	if(sizeEcho > 0U)
	{
		Send(bufEcho, sizeEcho);
	}

	return eInpType;
}

/*---------------------------------------------------------------------------
|  FUNCTIONS     : UsrCmd_Parse_Command
|  BRIEF         : ï¿½ï¿½ï¿½ï¿½ï¿?ï¿½ï¿½É¾ï¿?ï¿½ï¿½ï¿½Ú¿ï¿½ Ã³ï¿½ï¿½
|  PARAMETERS    : ï¿½ï¿½ï¿½ï¿½ï¿?ï¿½ï¿½É¾ï¿?ï¿½ï¿½ï¿½Ú¿ï¿½
|  RETURNS       : none
+----------------------------------------------------------------------------*/
void	UsrCmd_Parse_Command(DATA08 pBuf[], CNT32 cnt, void (*Printf)(const CHAR08 format[], ...))
{
	IDX32			idx;
	ATOZ			szNext = NULL;
	ATOZ			szCmd = NULL;

	NBR32		NbrOfCmd = (sizeof(UsrInpCMD) / sizeof(typeCMD));

	Memory08_Set(UsrInpCmd.buf[UsrInpCmd.inpCmd], 0, SizeOfUsrCmdBuf);
	Memory08_Copy(UsrInpCmd.buf[UsrInpCmd.inpCmd], pBuf, cnt);
	Memory08_Set(UsrInpCmd.bufTmp, 0, SizeOfUsrCmdBuf);
	Memory08_Copy(UsrInpCmd.bufTmp, pBuf, cnt);

	String_Cnvt_ToUpper((CHAR08*)&UsrInpCmd.bufTmp[0]);

	szCmd = String_Assort_Word((CHAR08*)&UsrInpCmd.bufTmp[0], &szNext);
	
	if(*szCmd != '\0')
	{
		for(idx = 0U; idx < NbrOfCmd; idx++)
		{
			//if((UsrInpCMD[idx].szCmd[0] != (char) NULL) && (UsrInpCMD[idx].pFuncCmd != (char) NULL))
			if((UsrInpCMD[idx].szCmd[0] != (char) '\0') && (UsrInpCMD[idx].pFuncCmd != NULL))
			{
				if(String_Cmpr_CaseInsens(&UsrInpCMD[idx].szCmd[0], szCmd) == 0)
				{
					UsrInpCmd.inpCmd++;
					if(UsrInpCmd.inpCmd >= NbrOfUsrCmdBuf)
					{
						UsrInpCmd.inpCmd = 0U;
					}
					UsrInpCmd.outCmd = UsrInpCmd.inpCmd;

					if(UsrInpCmd.nbrOfCurrCmd < NbrOfUsrCmdBuf)
					{
						UsrInpCmd.nbrOfCurrCmd++;
					}
					
					UsrInpCMD[idx].pFuncCmd(Printf, szNext);
					break;
				}
			}
		}

		if(idx == NbrOfCmd)
		{
			Printf("%s is not Command\r\n", szCmd);
		}
	}
	
	Printf("%s", szPrompt);
}
/*---------------------------------------------------------------------------
|  FUNCTIONS     : UsrCmd_Version
|  BRIEF         : S/W ï¿½ï¿½ï¿½ï¿½ ï¿½ï¿½ï¿?
|  PARAMETERS    : none
|  RETURNS       : none
+----------------------------------------------------------------------------*/
void UsrCmd_Version(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg)
{

	Printf("\r\n*********** Version Information START haha ***********\r\n");
	Printf("PROJECT ->  %s\r\n", PROJECT_NAME);
	Printf("PRODUCT -> %s\r\n", PRODUCT_NAME);
	Printf("VERSION -> %d.%02d\r\n", VERSION_MAJOR, VERSION_MINOR);
	Printf("BUILD DATE -> %s %s\r\n", BUILD_DATE, BUILD_TIME);
	Printf("BOARD MASTER ID = %d\r\n", g_board_master_id);
	Printf("BOARD ID 0      = %d\r\n", g_board_board_id0);
	Printf("BOARD ID 1      = %d\r\n", g_board_board_id1);
	
	Printf("\r\n*********** Version Information END haha ***********\r\n");
}
/*---------------------------------------------------------------------------
|  FUNCTIONS     : UsrCmd_History
|  BRIEF         : ï¿½ï¿½ï¿½ï¿½ï¿?ï¿½ï¿½É¾ï¿?ï¿½Ì·ï¿½ ï¿½ï¿½ï¿?
|  PARAMETERS    : none
|  RETURNS       : none
+----------------------------------------------------------------------------*/
void UsrCmd_History(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg)
{
	IDX32		idx;

	for(idx = 0U; idx < NbrOfUsrCmdBuf; idx++)
	{		
		Printf("%d : ", idx);
		Printf("%s\n", &UsrInpCmd.buf[idx][0]);
	}
	Printf("InputIndex = %d, OutputIndex = %d\n", UsrInpCmd.inpCmd, UsrInpCmd.outCmd);
}

/* Debug functions End -------------------------------------------------------*/
/* ------------------------------- Public functions End ----------------------*/
/* ------------------------------- Private functions -------------------------*/

uint8_t		dbg_save_flag = 0U;
uint8_t		dbg_save_spi1_disp = 0;
uint8_t		dbg_save_spi2_disp = 0;
uint8_t		dbg_save_spi4_disp = 0;
uint8_t		dbg_save_spi5_disp = 0;
uint16_t	dbg_save_dbg_flag = 0;
uint8_t 	dbg_save_dbg_log;
eONOFF		dbg_save_Log_Save_Msg = OFF;
eONOFF		dbg_save_DGNS_RxMon = OFF;
eONOFF		dbg_save_DGNS_TxMon = OFF;


/*---------------------------------------------------------------------------
|  FUNCTIONS     : UserCmd_DBG_Flag_Save
|  BRIEF         : ï¿½ï¿½ï¿½ï¿½ï¿?ï¿½Î±ï¿½ ï¿½ï¿½ï¿?ï¿½Ã·ï¿½ï¿½ï¿½ ï¿½ï¿½ï¿½ï¿½
|  PARAMETERS    : none
|  RETURNS       : none
+----------------------------------------------------------------------------*/
void UserCmd_DBG_Flag_Save(void)
{
#if 0
	dbg_save_spi1_disp = spi1_disp;
	dbg_save_spi2_disp = spi2_disp;
	dbg_save_spi4_disp = spi4_disp;
	dbg_save_spi5_disp = spi5_disp;
	dbg_save_dbg_flag  = dbg_flag;
	dbg_save_dbg_log   = dbg_log;
	dbg_save_Log_Save_Msg = Log_Save_Msg;
	dbg_save_DGNS_RxMon   = DGNS_RxMon;
	dbg_save_DGNS_TxMon   = DGNS_TxMon;
#endif
}
void	UserCmd_All_Clear(void)
{
#if 0
	spi1_disp = 0;
	spi2_disp = 0;
	spi4_disp = 0;
	spi5_disp = 0;

	dbg_flag = 0U;
	dbg_log = 0U;
	Log_Save_Msg = OFF;
	DGNS_RxMon = OFF;
	DGNS_TxMon = OFF;
#endif
}
void UserCmd_DBG_Flag_Restore(void)
{
#if 0
	spi1_disp = dbg_save_spi1_disp;
	spi2_disp = dbg_save_spi2_disp;
	spi4_disp = dbg_save_spi4_disp;
	spi5_disp = dbg_save_spi5_disp;
	dbg_flag  = dbg_save_dbg_flag;
	dbg_log   = dbg_save_dbg_log;
	Log_Save_Msg = dbg_save_Log_Save_Msg;
	DGNS_RxMon   = dbg_save_DGNS_RxMon;
	DGNS_TxMon   = dbg_save_DGNS_TxMon;
#endif
}

/*---------------------------------------------------------------------------
|  FUNCTIONS     : Send_ClearLine
|  BRIEF         :
|  PARAMETERS    : none
|  RETURNS       : none
+----------------------------------------------------------------------------*/
PRIVATE void Send_ClearLine(void (*Send)(DATA08 data[], SIZE32 size))
{
	DATA08 			bufEcho[5];
    SIZE32 			sizeEcho = 0U;

    bufEcho[0] = 0x1BU;
    bufEcho[1] = 0x5BU;
    bufEcho[2] = 0x32U;
    bufEcho[3] = 'K';
    sizeEcho = 4U;

	Send(bufEcho, sizeEcho);
}

/*---------------------------------------------------------------------------
|  FUNCTIONS     : Send_PrevCmdLine
|  BRIEF         :
|  PARAMETERS    : none
|  RETURNS       : none
+----------------------------------------------------------------------------*/
PRIVATE void Send_PrevCmdLine(void (*Send)(DATA08 data[], SIZE32 size),
				void (*Printf)(const CHAR08 format[], ...))
{
	Printf("\r");
	Send_ClearLine(Send);
	Printf("%s", szPrompt);	
	Printf("%s", UsrInpCmd.buf[UsrInpCmd.outCmd]);
}

/*---------------------------------------------------------------------------
|  FUNCTIONS     : UsrCmd_Process_DirectionKey
|  BRIEF         : Direction Key Processing
|  PARAMETERS    : none
|  RETURNS       : none
+----------------------------------------------------------------------------*/
PRIVATE eUsrCmdType UsrCmd_Process_DirectionKey(DATA08 pBuf[],
							CNT32 *pCnt,
							void (*Send)(DATA08 data[], SIZE32 size),
							void (*Printf)(const CHAR08 format[], ...),
							DATA08 bufEcho[],
							SIZE32 *psizeEcho)
{
	switch(pBuf[*pCnt - 1U])
	{
		/* Up Key */
		case (DATA08)DIRECTION_UP:
			*pCnt -= 3U;
			UsrCmd_Process_UpKey(pBuf, pCnt, Send, Printf, bufEcho);
			*psizeEcho = 0U;
			return ASCII_CHAR;
		/* Down Key */
		case (DATA08)DIRECTION_DN:
			*pCnt -= 3U;
			UsrCmd_Process_DownKey(pBuf, pCnt, Send, Printf, bufEcho);
			*psizeEcho = 0U;
			return ASCII_CHAR;
		case (DATA08)DIRECTION_RT:
		case (DATA08)DIRECTION_LT:
			bufEcho[0] = 0x1BU;
			bufEcho[1] = 0x5BU;
			bufEcho[2] = pBuf[*pCnt - 1U];
			*pCnt -= 3U;
			*psizeEcho = 3U;
			return KEY_CODE;
		default:
			break;
	}
	return KEY_CODE;
}

/*---------------------------------------------------------------------------
|  FUNCTIONS     : UsrCmd_Process_UpKey
|  BRIEF         : UP directional key processing
|  PARAMETERS    : none
|  RETURNS       : none
+----------------------------------------------------------------------------*/
PRIVATE void 
UsrCmd_Process_UpKey(DATA08 pBuf[], 
					CNT32 *pCnt, 
					void (*Send)(DATA08 data[], SIZE32 size), 
					void (*Printf)(const CHAR08 format[], ...), 
					DATA08 bufEcho [])
{
	/* If none of the commands are used?*/
	if(UsrInpCmd.nbrOfCurrCmd == 0U)
	{
		return;
	}

	/* Temporary saving of current input to buffer if Up Arrow key is pressed with current input present */
	if(UsrInpCmd.outCmd == UsrInpCmd.inpCmd)
	{
		if(*pCnt != 0U)
		{
			bufEcho[0] = 0U;
			pBuf[*pCnt] = bufEcho[0];
			(*pCnt)++;
			/* Copy the Rx input statement as it is to the user command buffer */
			Memory08_Copy(&UsrInpCmd.buf[UsrInpCmd.outCmd][0], &pBuf[0], *pCnt);
		}
	}
	
	if(UsrInpCmd.outCmd == 0U)
	{
		UsrInpCmd.outCmd = NbrOfUsrCmdBuf;
	}
	UsrInpCmd.outCmd--;

	if(UsrInpCmd.outCmd >= UsrInpCmd.nbrOfCurrCmd)
	{
		UsrInpCmd.outCmd++;
		if(UsrInpCmd.outCmd == NbrOfUsrCmdBuf)
		{
			UsrInpCmd.outCmd = 0U;
		}
		return;
	}

	if(UsrInpCmd.outCmd != UsrInpCmd.inpCmd)
	{
		Send_PrevCmdLine(Send, Printf);
		*pCnt = (CNT32)Memory08_Copy_TillZero(&pBuf[0], &UsrInpCmd.buf[UsrInpCmd.outCmd][0]);
	}
	else
	{
		UsrInpCmd.outCmd++;
		if(UsrInpCmd.outCmd == NbrOfUsrCmdBuf)
		{
			UsrInpCmd.outCmd = 0U;
		}
	}
}

/*---------------------------------------------------------------------------
|  FUNCTIONS     : UsrCmd_Process_DownKey
|  BRIEF         : DOWN direction key processing
|  PARAMETERS    : none
|  RETURNS       : none
+----------------------------------------------------------------------------*/
PRIVATE void 
UsrCmd_Process_DownKey(DATA08 pBuf[], 
						CNT32 *pCnt, 
						void (*Send)(DATA08 data[], SIZE32 size), 
						void (*Printf)(const CHAR08 format[], ...), 
						DATA08 bufEcho[])
{			
	IDX32			idx;
	IDX32			idxSrc = 0U;
	IDX32			idxDst = 0U;

	/* ï¿½ï¿½ï¿½ï¿½ï¿?ï¿½Ô·ï¿½ ï¿½ï¿½ï¿½ï¿½Æ®ï¿½ï¿½ ï¿½Ô·ï¿½ï¿½Îµï¿½ï¿½ï¿½ï¿½ï¿½ ï¿½ï¿½ï¿½ï¿½Îµï¿½ï¿½ï¿½ï¿½ï¿?ï¿½ï¿½ï¿½ï¿½ ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ */
	if(UsrInpCmd.outCmd != UsrInpCmd.inpCmd)
	{
		UsrInpCmd.outCmd++;
		if(UsrInpCmd.outCmd == NbrOfUsrCmdBuf)
		{
			UsrInpCmd.outCmd = 0U;
		}
		Send_PrevCmdLine(Send, Printf);
		idx = 0U;
		idxSrc = 0U;
		idxDst = 0U;
		while(UsrInpCmd.buf[UsrInpCmd.outCmd][idx] != 0U)
		{
			pBuf[idxDst] = UsrInpCmd.buf[UsrInpCmd.outCmd][idxSrc];
			idxSrc++;
			idxDst++;
			idx++;						
		}
		*pCnt = idx;
		if(UsrInpCmd.outCmd == UsrInpCmd.inpCmd)
		{
			idx = 0U;
			while(UsrInpCmd.buf[UsrInpCmd.outCmd][idx] != 0U)
			{
				UsrInpCmd.buf[UsrInpCmd.outCmd][idx] = 0U;
			}
		}
	}
}

/*---------------------------------------------------------------------------
|  FUNCTIONS     : UsrCmd_Process_LastChar
|  BRIEF         :
|  PARAMETERS    : none
|  RETURNS       : none
+----------------------------------------------------------------------------*/
PRIVATE eUsrCmdType	
UsrCmd_Process_LastChar(DATA08 pBuf[], 
						CNT32 *pCnt, 
						void (*Send)(DATA08 data[], SIZE32 size), 
						void (*Printf)(const CHAR08 format[], ...), 
						DATA08 bufEcho[], 
						SIZE32 *psizeEcho)
{
	switch(pBuf[*pCnt - 1U])
	{
		case (DATA08)ASCII_ETX:
			return ASCII_CTRL;
		case (DATA08)ASCII_BS:
		case (DATA08)ASCII_DEL:
			(*pCnt)--;
			if(*pCnt > 0U)
			{
				(*pCnt)--;
				bufEcho[0] = (DATA08)ASCII_BS;
				bufEcho[1] = (DATA08)ASCII_SPACE;
				bufEcho[2] = (DATA08)ASCII_BS;
				*psizeEcho = 3U;
			}
			return ASCII_CTRL;
		case (DATA08)ASCII_ESC:
			*pCnt = 0U;
			bufEcho[0] = (DATA08)ASCII_CR;
			bufEcho[1] = (DATA08)ASCII_LF;
			*psizeEcho = 2U;
			Send(bufEcho, *psizeEcho);
			*psizeEcho = 0U;
			Printf("%s", szPrompt);
			if (dbg_save_flag == 0U) {
				dbg_save_flag = 1U;
				UserCmd_DBG_Flag_Save();
			}
			UserCmd_All_Clear();
			return ASCII_CTRL;
		case (DATA08)ASCII_CR:
			pBuf[*pCnt - 1U] = 0U;
			bufEcho[0] = (DATA08)ASCII_CR;
			bufEcho[1] = (DATA08)ASCII_LF;
			*psizeEcho = 2U;
			if (dbg_save_flag == 1U) {
				dbg_save_flag = 0U;
				UserCmd_DBG_Flag_Restore();
			}
			return UsrCOMMAND;
		default:
			bufEcho[0] = pBuf[*pCnt - 1U];
			*psizeEcho = 1U;
			return ASCII_CHAR;
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS     : UsrCmd_DBG
|  BRIEF         : Set whether to output debug logs
|  PARAMETERS    : none
|  RETURNS       : none
+----------------------------------------------------------------------------*/
void UsrCmd_DBG(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg)
{
	CHAR08		*szName = NULL, *szNext = NULL;
	
	szName = String_Assort_Word(szArg, &szNext);
	
	if (0)
	{
	}
	else if(strcmp(szName, "ERROR") == 0)
	{
		if ((dbg_flag & DBG_FLAG_DEBUG_ERR) == DBG_FLAG_DEBUG_ERR)
		{
			Printf("[ERROR] debug print off\r\n");
			dbg_flag &= ~(DBG_FLAG_DEBUG_ERR);
		}
		else
		{
			Printf("[ERROR] debug print on\r\n");
			dbg_flag |= DBG_FLAG_DEBUG_ERR;
		}
	}
	else if(strcmp(szName, "422") == 0)
	{
		
		if ((dbg_flag & DBG_FLAG_RS422) == DBG_FLAG_RS422)
		{
			Printf("[RS-422] debug print off\r\n");
			dbg_flag &= ~(DBG_FLAG_RS422);
		}
		else
		{
			Printf("[RS-422] debug print on\r\n");
			dbg_flag |= DBG_FLAG_RS422;
		}
	}
	else if(strcmp(szName, "CAN") == 0)
	{
		
		if ((dbg_flag & DBG_FLAG_CAN) == DBG_FLAG_CAN)
		{
			Printf("[CAN] debug print off\r\n");
			dbg_flag &= ~(DBG_FLAG_CAN);
		}
		else
		{
			Printf("[CAN] debug print on\r\n");
			dbg_flag |= DBG_FLAG_CAN;
		}
	}
	else if(strcmp(szName, "SPI") == 0)
	{
		
		if ((dbg_flag & DBG_FLAG_SPI) == DBG_FLAG_SPI)
		{
			Printf("[SPI] debug print off\r\n");
			dbg_flag &= ~(DBG_FLAG_SPI);
		}
		else
		{
			Printf("[SPI] debug print on\r\n");
			dbg_flag |= DBG_FLAG_SPI;
		}
	}
	else if(strcmp(szName, "DGNS") == 0)
	{

		if ((dbg_flag & DBG_FLAG_DGNS) == DBG_FLAG_DGNS)
		{
			Printf("[DGNS] debug print off\r\n");
			dbg_flag &= ~(DBG_FLAG_DGNS);
		}
		else
		{
			Printf("[DGNS] debug print on\r\n");
			dbg_flag |= DBG_FLAG_DGNS;
		}
	}
	else if(strcmp(szName, "LOG") == 0)
	{

		if ((dbg_flag & DBG_FLAG_LOG) == DBG_FLAG_LOG)
		{
			Printf("[LOG] debug print off\r\n");
			dbg_flag &= ~(DBG_FLAG_LOG);
		}
		else
		{
			Printf("[LOG] debug print on\r\n");
			dbg_flag |= DBG_FLAG_LOG;
		}
	}	
	else
	{
		Printf("DBG Commend Retry..\r\n");
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS     : UsrCmd_DBG
|  BRIEF         : Set whether to output debug logs
|  PARAMETERS    : none
|  RETURNS       : none
+----------------------------------------------------------------------------*/
void UsrCmd_COM(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg)
{
	CHAR08		*szName = NULL, *szNext = NULL;
	szName = String_Assort_Word(szArg, &szNext);
	
	if (0)
	{
	}
	else if(strcmp(szName, "CANTX") == 0)
	{
		if ((com_flag & COM_FLAG_CAN_TX) == COM_FLAG_CAN_TX)
		{
			Printf("[CAN_TX] debug print off\r\n");
			com_flag &= ~(COM_FLAG_CAN_TX);
		}
		else
		{
			Printf("[CAN_TX] debug print on\r\n");
			com_flag |= COM_FLAG_CAN_TX;
		}
	}
	else if(strcmp(szName, "CANRX") == 0)
	{
		if ((com_flag & COM_FLAG_CAN_RX) == COM_FLAG_CAN_RX)
		{
			Printf("[CAN_RX] debug print off\r\n");
			com_flag &= ~(COM_FLAG_CAN_RX);
		}
		else
		{
			Printf("[CAN_RX] debug print on\r\n");
			com_flag |= COM_FLAG_CAN_RX;
		}
	}	
	else if(strcmp(szName, "422TX") == 0)
	{
		if ((com_flag & COM_FLAG_422_TX) == COM_FLAG_422_TX)
		{
			Printf("[422_TX] debug print off\r\n");
			com_flag &= ~(COM_FLAG_422_TX);
		}
		else
		{
			Printf("[422_TX] debug print on\r\n");
			com_flag |= COM_FLAG_422_TX;
		}
	}
	else if(strcmp(szName, "422RX") == 0)
	{
		if ((com_flag & COM_FLAG_422_RX) == COM_FLAG_422_RX)
		{
			Printf("[422_RX] debug print off\r\n");
			com_flag &= ~(COM_FLAG_422_RX);
		}
		else
		{
			Printf("[422_RX] debug print on\r\n");
			com_flag |= COM_FLAG_422_RX;
		}
	}
	else if(strcmp(szName, "SPITX") == 0)
	{
		if ((com_flag & COM_FLAG_SPI_TX) == COM_FLAG_SPI_TX)
		{
			Printf("[SPI_TX] debug print off\r\n");
			com_flag &= ~(COM_FLAG_SPI_TX);
		}
		else
		{
			Printf("[SPI_TX] debug print on\r\n");
			com_flag |= COM_FLAG_SPI_TX;
		}
	}
	else if(strcmp(szName, "SPIRX") == 0)
	{
		if ((com_flag & COM_FLAG_SPI_RX) == COM_FLAG_SPI_RX)
		{
			Printf("[SPI_RX] debug print off\r\n");
			com_flag &= ~(COM_FLAG_SPI_RX);
		}
		else
		{
			Printf("[SPI_RX] debug print on\r\n");
			com_flag |= COM_FLAG_SPI_RX;
		}
	}
	else if(strcmp(szName, "ETHTX") == 0)
	{
		if ((com_flag & COM_FLAG_DGNS_TX) == COM_FLAG_DGNS_TX)
		{
			Printf("[ETH_TX] debug print off\r\n");
			com_flag &= ~(COM_FLAG_DGNS_TX);
		}
		else
		{
			Printf("[ETH_TX] debug print on\r\n");
			com_flag |= COM_FLAG_DGNS_TX;
		}
	}	
	else if(strcmp(szName, "ETHRX") == 0)
	{
		if ((com_flag & COM_FLAG_DGNS_RX) == COM_FLAG_DGNS_RX)
		{
			Printf("[ETH_RX] debug print off\r\n");
			com_flag &= ~(COM_FLAG_DGNS_RX);
		}
		else
		{
			Printf("[ETH_RX] debug print on\r\n");
			com_flag |= COM_FLAG_DGNS_RX;
		}
	}
	else if(strcmp(szName, "LOG") == 0)
	{
		if ((com_flag & COM_FLAG_LOG) == COM_FLAG_LOG)
		{
			Printf("[LOG] debug COM_FLAG_LOG off\r\n");
			com_flag &= ~(COM_FLAG_LOG);
		}
		else
		{
			Printf("[LOG] debug print on\r\n");
			com_flag |= COM_FLAG_LOG;
		}
	}	
	else
	{
		Printf("COM Commend Retry..\r\n");
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS     : UsrCmd_BALISE
|  BRIEF         : Set whether to output debug logs
|  PARAMETERS    : none
|  RETURNS       : none
+----------------------------------------------------------------------------*/
void UsrCmd_BALISE(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg)
{
	CHAR08		*szName = NULL, *szNext = NULL;
	szName = String_Assort_Word(szArg, &szNext);

	if(strcmp(szName, "LOC") == 0)
	{
		if ((dbg_flag & DBG_FLAG_BALISE_LOC) == DBG_FLAG_BALISE_LOC)
		{
			Printf("[DBG_FLAG_BALISE_LOC] debug print off\r\n");
			dbg_flag &= ~(DBG_FLAG_BALISE_LOC);
		}
		else
		{
			Printf("[DBG_FLAG_BALISE_LOC] debug print on\r\n");
			dbg_flag |= DBG_FLAG_BALISE_LOC;
		}
	}
	else if(strcmp(szName, "CAN") == 0)
	{
		if ((dbg_flag & DBG_FLAG_BALISE_CAN) == DBG_FLAG_BALISE_CAN)
		{
			Printf("[DBG_FLAG_BALISE_CAN] debug print off\r\n");
			dbg_flag &= ~(DBG_FLAG_BALISE_CAN);
		}
		else
		{
			Printf("[DBG_FLAG_BALISE_CAN] debug print on\r\n");
			dbg_flag |= DBG_FLAG_BALISE_CAN;
		}
	}
	else if(strcmp(szName, "DBG") == 0)
	{
		if ((dbg_flag & DBG_FLAG_BALISE_DBG) == DBG_FLAG_BALISE_DBG)
		{
			Printf("[DBG_FLAG_BALISE_DBG] debug print off\r\n");
			dbg_flag &= ~(DBG_FLAG_BALISE_DBG);
		}
		else
		{
			Printf("[DBG_FLAG_BALISE_DBG] debug print on\r\n");
			dbg_flag |= DBG_FLAG_BALISE_DBG;
		}
	}
	else if(strcmp(szName, "SPI") == 0)
	{
	}	
	else
	{
		Printf("BALISE Commend Retry..\r\n");
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS     : UsrCmd_TEST
|  BRIEF         : Set whether to output debug Test
|  PARAMETERS    : none
|  RETURNS       : none
+----------------------------------------------------------------------------*/
void UsrCmd_TEST(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg)
{

	IDX32	idx = 0U;
	CHAR08	*szOptn, *szNext;
	PRIVATE typeCMD 	CMD_FPGA[] =
	{
		{"I2C",		&I2C_Cmd_Test},
		{"GPIO",	&GPIO_Cmd_Test},
	};
	
	PRIVATE NBR32		NbrOfCmd = (sizeof(CMD_FPGA) / sizeof(CMD_FPGA[0]));

	szOptn = String_Assort_Word(szArg, &szNext);
	if (*szOptn != '\0')
	{
		/* step2. ÀÏÄ¡ÇÏ´Â ¿É¼Ç ¹®ÀÚ¿­À» Ã£¾Æ °ü·Ã µð¹ö±× ÇÔ¼ö¸¦ ¼öÇàÇÏ°í Á¾·á */
		for (idx = 0U; idx < NbrOfCmd; idx++)
		{
			if (String_Cmpr_CaseInsens(&CMD_FPGA[idx].szCmd[0], szOptn) == (INTG32)SAME)
			{
				CMD_FPGA[idx].pFuncCmd(Printf, szNext);
				break;
			}
		}

		/* step3. ÀÏÄ¡ÇÏ´Â ¿É¼Ç ¹®ÀÚ¿­ÀÌ ¾ø´Ù¸é
					µµ¿ò¸»À» º¸¿©ÁÖ°í Á¾·á */
		if (idx == NbrOfCmd)
		{
			TestCmd_Help(Printf, szNext);
		}
	}
	else
	{
		TestCmd_Help(Printf, szNext);
	}

	return;
	/////////////////////////////////////////////////////////////////////////
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : UsrCmd_TASK_MON
|  BRIEF      : Task Monitering Function
|  PARAMETERS : *Printf, format[], szArg
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void UsrCmd_TASK_MON(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg)
{
	IDX32	idx = 0U;
	CHAR08	*szOptn, *szNext;
	PRIVATE typeCMD 	CMD_TASK[] =
	{
		{"STACK", 	&UsrCmd_TASK_Stack_Mon},
		{"STATUS",	&UsrCmd_TASK_Status_Mon},
	};
	
	PRIVATE NBR32		NbrOfCmd = (sizeof(CMD_TASK) / sizeof(CMD_TASK[0]));

	szOptn = String_Assort_Word(szArg, &szNext);
	if (*szOptn != '\0')
	{
		/* step2. ÀÏÄ¡ÇÏ´Â ¿É¼Ç ¹®ÀÚ¿­À» Ã£¾Æ °ü·Ã µð¹ö±× ÇÔ¼ö¸¦ ¼öÇàÇÏ°í Á¾·á */
		for (idx = 0U; idx < NbrOfCmd; idx++)
		{
			if (String_Cmpr_CaseInsens(&CMD_TASK[idx].szCmd[0], szOptn) == (INTG32)SAME)
			{
				CMD_TASK[idx].pFuncCmd(Printf, szNext);
				break;
			}
		}

		/* step3. ÀÏÄ¡ÇÏ´Â ¿É¼Ç ¹®ÀÚ¿­ÀÌ ¾ø´Ù¸é
					µµ¿ò¸»À» º¸¿©ÁÖ°í Á¾·á */
		if (idx == NbrOfCmd)
		{
			TaskCmd_Help(Printf, szNext);
		}
	}
	else
	{
		TaskCmd_Help(Printf, szNext);
	}

	return;
	/////////////////////////////////////////////////////////////////////////

}

/* ------------------------------- Private functions End ---------------------*/




