/**
  ******************************************************************************
  * @file    APP_Usart.c 
  * @author  Ki Soo, Kim
  * @email	 kskim@csin.kr
  * @version V0.1
  * @date    9-Sep-2025
  * @brief   Usart Com App APP
  ******************************************************************************
  * @attention
  *		V0.1		initial version
  *
  ******************************************************************************
  */
/************************************************ Include Start ***********************************************/
#include "main.h"
#include "Crc.h"
#include "BSP_Usart.h"
#include "APP_Usart.h"
#include "APP_I2c.h"
#include "MemLib.h"
#include "CSIN_TYPE.h"
#include "UsrCmdlnp.h"
#include "rbuff.h"
#include "FW_Update.h"
#include "Board_Config.h"
/************************************************ Include End ***********************************************/

/************************************************ Defines Start ***********************************************/
#define DEBUG_MPRINTF_SEND_BUF_MAX	8U*1024U
/************************************************ Defines End ***********************************************/

/************************************************ Variable Start ***********************************************/
eComBridgeMode DBGBridgeMode = DBGToMCU;
sRingBufParm PrintfTxBuf;
static uint8_t bufTxPrint[DEBUG_MPRINTF_SEND_BUF_MAX];
static uint8_t gMprinfDisable = 0u;
static uint8_t bufTxTmp[384] = {0,};

PRIVATE CNT32	dbg_cntRx = 0U;
DATA08 dbg_bufRx[SizeOfDBGRxBuf];
DATA08 tMode = DEBUG_MODE;
uint16_t Update_Expire_Timer = 0;

uint8_t gUart1GetBuf[UART1_GET_BUF_MAX]; // dbg_fwdn // uart rx buffer
sRingBufParm stUart1RxBuf={
	(uint8_t *)&gUart1GetBuf[0], sizeof(gUart1GetBuf), 0u, 0u, 0u };

tUpdate_Head Update_Check_buf;
tUpdate_RxData_General	Update_General_RxData;
tUpdate_RxData_Download	Update_Download_RxData;
/************************************************ Variable End***********************************************/

/************************************************ Functions Start ***********************************************/
static uint8_t DBGRevData(uint8_t *ch);
static void SetDBGBridgeMode(eComBridgeMode mode);
static eComBridgeMode GetDBGBridgeMode(void);
static void DBGInitRevData(void);
static void DBGRevTimeOut(void);
static void UART_PKT_Verify(uint8_t ch, uint8_t data[], uint8_t size);
static void DEC_RS422_Data_Create(uint8_t* pVal);
static uint8_t  ATP_Rcv_Mode_Set(uint8_t rx_flag);

static void Update_Data_Copy(CNT32 cntRx);
static void bufferClear(void);
static void updateCommandProcess(unsigned int cntRx, void(*Send)(unsigned char data[], unsigned int size));
void Update_MakeTxHeader(uint8_t *pTxbuf, tUpdate_Head *pRxdata);
/************************************************ Functions End ***********************************************/


/************************************************ APP RS-232(Debugging) Control Logic Start ***********************************************/
/*---------------------------------------------------------------------------
|  FUNCTIONS  : RS232_Task
|  BRIEF      : RS-232 Task
|  PARAMETERS : *arg
|  RETURNS    : None
+----------------------------------------------------------------------------*/

void RS232_Task(void *arg)
{

  osStatus_t evt;
  void 	(*Send)(uint8_t *data, uint32_t size);
  void 	(*Printf)(const CHAR08 *format, ...);
  SIZE32	nDBGRxBufSize = (SIZE32)SizeOfDBGRxBuf;

  for(;;)
  {
	evt = osEventFlagsWait(dbg_evtHandle, 0x0001U, osFlagsWaitAny, osWaitForever);
			Send = &Bsp_USART1_Send;
			Printf = &mprintf;

			while(DBGRevData(&dbg_bufRx[dbg_cntRx])!= 0u)
			{
				dbg_cntRx++;
			}
			
			if(dbg_cntRx <= (CNT32)SizeOfDBGRxBuf)
			{
				memcpy(&Update_Check_buf, &dbg_bufRx[0], sizeof(tUpdate_Head));
			}
			
			if(((char)Update_Check_buf.Code_C == 'C') && ((char)Update_Check_buf.Code_S == 'S')
				&& ((char)Update_Check_buf.Code_I == 'I') && ((char)Update_Check_buf.Code_N == 'N'))
			{
				tMode = UPDATE_MODE;
				Update_Expire_Timer = Update_Expire_Time;			
			}
			else
			{
				if(Update_Expire_Timer == 0U)
				{
					tMode = DEBUG_MODE;
				}
			}
			
		    if((Update_Expire_Timer == 0U) && (tMode == UPDATE_MODE))
			{
				tMode = DEBUG_MODE;
			}
			
            switch(tMode)
            {
                case DEBUG_MODE:
        			if ((dbg_cntRx > 0U) && (dbg_cntRx < (CNT32)SizeOfDBGRxBuf))
        			{
        				
        				if(UsrCmd_Parse_Input(dbg_bufRx, &dbg_cntRx, Send, Printf) == UsrCOMMAND)
        				{
        					UsrCmd_Parse_Command(dbg_bufRx, dbg_cntRx, Printf);
        					dbg_cntRx = 0U;
        					Memory08_Set(&dbg_bufRx[0], 0, nDBGRxBufSize);
        				}
        			}
                    break;
				case UPDATE_MODE:
					Update_Data_Copy(dbg_cntRx);
					updateCommandProcess(dbg_cntRx, Send);

					/*버퍼 초기화*/
					bufferClear();
					dbg_cntRx = 0U;
					break;

				default:
					break;
					
            }
#ifdef RING_BUFF_DISABLE
			DBGInitRevData();
#endif
    	 }
 	 }
/*---------------------------------------------------------------------------
|  FUNCTIONS  : DEBUG_Callback
|  BRIEF      : DEBUG_Callback Function
|  PARAMETERS : *argument
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void DEBUG_Callback(void *argument)
{
	DBGRevTimeOut();
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : DBGRevTimeOut
|  BRIEF      : DBGRevTimeOut Function
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void DBGRevTimeOut(void)
{
	if(BUF_CalTimeOut(&stUart1RxBuf) == 1u)
	{
		osEventFlagsSet(dbg_evtHandle, DEBUG_TSK_ON);
	}
}

/*---------------------------------------------------------------------------
|  FUNCTIONS  : SetDBGBridgeMode
|  BRIEF      : SetDBGBridgeMode Function
|  PARAMETERS : mode
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void SetDBGBridgeMode(eComBridgeMode mode)
{
	DBGBridgeMode = mode;
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : GetDBGBridgeMode
|  BRIEF      : GetDBGBridgeMode Function
|  PARAMETERS : None
|  RETURNS    : DBGBridgeMode
+----------------------------------------------------------------------------*/
eComBridgeMode GetDBGBridgeMode(void)
{
	return (DBGBridgeMode);
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : DBGRevData
|  BRIEF      : DBGRevData Function
|  PARAMETERS : *ch
|  RETURNS    : None
+----------------------------------------------------------------------------*/
uint8_t DBGRevData(uint8_t *ch)
{
	return((uint8_t)BUF_GetData(&stUart1RxBuf, ch));
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : DBGInitRevData
|  BRIEF      : DBGInitRevData Function
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void DBGInitRevData(void)
{
	BUF_InitCount(&stUart1RxBuf);
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : mprintf_Init
|  BRIEF      : 
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void mprintf_Init(void)
{
	PrintfTxBuf.DataBufp = (uint8_t*)bufTxPrint;
	PrintfTxBuf.BufLen = DEBUG_MPRINTF_SEND_BUF_MAX;
	PrintfTxBuf.WrIdx = 0U;
	PrintfTxBuf.RdIdx = 0U;
	PrintfTxBuf.GetTout = 0U;
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : mprintf
|  BRIEF      : mprintf Function
|  PARAMETERS : format[], ...
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void mprintf(const char format[], ...)
{
	uint32_t	idx = 0U , len = 0U, ret = 0U;
	__va_list	arglist = {0, };
	
	if(gMprinfDisable == 0U)
	{
		//for test
		memset(bufTxTmp, 0x00, sizeof(bufTxTmp));

		va_start(arglist, format);
		vsnprintf((char *)bufTxTmp,sizeof(bufTxTmp), (char *)format, arglist);
		va_end(arglist);

		len = strlen((const char *)bufTxTmp);
		if( len != 0U )
		{
#ifdef RING_BUFF_DISABLE
			if(PrintfTxBuf.WrCnt >= 4096U)
			{
				BUF_InitCount(&PrintfTxBuf);
			}
#endif
			for( idx = 0 ; idx <  len; idx++ )
			{
				uint8_t tmpAscii = (uint8_t)'\n';

				if( bufTxTmp[idx] == tmpAscii )
				{
					tmpAscii = (uint8_t)'\r';
					ret = BUF_SetData(&PrintfTxBuf,tmpAscii,0);
					if(ret == 0U)
					{
						break;
					}
				}
				
				ret = BUF_SetData(&PrintfTxBuf,bufTxTmp[idx],0);
				if(ret == 0U)
				{
					break;
				}
				
			}
			
			if(bufReady == 0U)
			{
				/* Enable TX interrupt */
				__HAL_UART_ENABLE_IT(&huart1,UART_IT_TXE);
			}
		}
	}
}
/************************************************ APP RS-422 Control Logic Start ***********************************************/
/*---------------------------------------------------------------------------
|  FUNCTIONS  : DEC_RS422_Task
|  BRIEF      : DEC RS-422 Tx Function(UART4)
|  PARAMETERS : *arg
|  RETURNS    : None
|  NOTES	  : DEC Tx RS-422 Function
+----------------------------------------------------------------------------*/
void DEC_RS422_Task(void *arg)
{
	UNUSED(arg);
	uint8_t dec_rs422_buf[256] = {0,};
	osStatus_t evt;
	rbuf_init(&dec_rs422_rbuf);
	
	osDelay(RTX_DELAY(200U));
	
	for(;;)
	{
		evt = osEventFlagsWait(rs422_evtHandle, RS422_DEC_TX_TSK_ON, osFlagsWaitAny, osWaitForever);

		if(EVENT_CHECK(evt, RS422_DEC_TX_TSK_ON))
		{
			while(rbuf_isin(&dec_rs422_rbuf))
			{
				memset(dec_rs422_buf, 0U, DEC_RS422_TX_SIZE);				
				/* Ring Buffer Data Get */
				rbuf_get(&dec_rs422_rbuf, dec_rs422_buf, DEC_RS422_TX_SIZE);
				
				/* COM -> DEC RS-422 Tx Data Create */
				DEC_RS422_Data_Create(dec_rs422_buf);
				/* BSP UART Data Send */
				BSP_USART_SendData(&huart4, dec_rs422_buf, DEC_RS422_TX_SIZE);
				
				HEXA_VIEW_RS422_TX(dec_rs422_buf, DEC_RS422_TX_SIZE, 8);
			}
		}		
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : SPARE_RS422_Task
|  BRIEF      : Spare RS-422 Function(UART8)
|  PARAMETERS : *arg
|  RETURNS    : None
|  NOTES	  : DEC Tx RS-422 Function
+----------------------------------------------------------------------------*/
void SPARE_RS422_Task(void *arg)
{
/* 보드 내, RS-422 Spare 통신 부분 소자들이 없는 관계로 테스크만 생성 */
#if 1
	UNUSED(arg);
	for(;;)
	{
		osDelay(RTX_DELAY(500U));
	}
#else
	osStatus_t evt;
	uint8_t spare_rs422_buf[256] = {0,};
	rbuf_init(&spare_rs422_rbuf);
	
	UNUSED(arg);
	osDelay(RTX_DELAY(200U));
	
	for(;;)
	{
		evt = osEventFlagsWait(rs422_evtHandle, RS422_SPARE_RX_TSK_ON, osFlagsWaitAny, osWaitForever);
		if(EVENT_CHECK(evt, RS422_SPARE_RX_TSK_ON))
		{
			while(rbuf_isin(&spare_rs422_rbuf))
			{
				memset(spare_rs422_buf, 0U, SPARE_RS422_RX_SIZE);				
				/* Ring Buffer Data Get */
				rbuf_get(&spare_rs422_rbuf, spare_rs422_buf, SPARE_RS422_RX_SIZE);
				
				/* UART Rx Packet Verfiy */
				UART_PKT_Verify(APP_UART_CH4, spare_rs422_buf, SPARE_RS422_RX_SIZE);
				
				/* LED Control */
	 	        I2C_Led_Toggle_Proc(I2C_LOC2, I2C_RS422_RX1);	
			}
		}
	}
#endif	
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : UART_PKT_Verify
|  BRIEF      : UART Packet Verify Function
|  PARAMETERS : ch, data[], size
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void UART_PKT_Verify(uint8_t ch, uint8_t data[], uint8_t size)
{
	static uint8_t prev_seq[UART_MAX_CHANNEL] = {0,};
	uint32_t cal_crc32, rcv_crc32 = 0;
	
	prev_seq[ch]++;

	/* 시퀀스 검사 */
	if(prev_seq[ch] != data[0])
	{	
		PRINTF_RS_422_DBG("[UART CH%d RX] prev seq = %d but current seq = %d\n\n", (ch == 0) ? 4 : 8, prev_seq[ch], data[0]);
		prev_seq[ch] = data[0];
	}
	/* CRC 검사 */
	else
	{		
		memcpy(&rcv_crc32, &data[size - 4U], 4U);
		cal_crc32 = CalculateCRC32(&data[0], (size - 4U));
		cal_crc32 = BYTE_Reverse32(cal_crc32);
		
		if(rcv_crc32 != cal_crc32)	/* CRC 일치하지 않을경우.. */
		{
			PRINTF_RS_422_DBG("[UART CH%d RX] Cal = %d Recv = %d\n", (ch == 0) ? 4 : 8, cal_crc32, rcv_crc32);
		}
		else
		{
		}
	}
	/* UART RX Data Debugging */
	HEXA_VIEW_RS422_RX(data, DEC_RS422_RX_SIZE, 8);
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : DEC_RS422_Data_Create
|  BRIEF      : BTM COM -> FPGA(DEC) Data Create Function
|  PARAMETERS : *pVal
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void DEC_RS422_Data_Create(uint8_t* pVal)
{
	uint32_t crc32_Val = 0;
	
	/* Sequence Inc ATP로 전달받은 시퀀스 그대로 Send하기위해 주석 처리 */
//	(*(pVal+0))++;
//	if((*(pVal+0)) == 255) *(pVal+0) = 1;

	/* ATP 장치로 부터 수신되는 Mode 설정, Tx Enable 신호를 RS-422 통신에 맞게 데이터 가공.. */
	uint8_t can_mode_rx = *(pVal + 1);
	
	PRINTF_RS_422_DBG("CAN_TRM_Mode -> %02x\n", *(pVal + 1));
	
	*(pVal + 1) = ATP_Rcv_Mode_Set(can_mode_rx);
	
	PRINTF_RS_422_DBG("422_TRM_Mode -> %02x\n", *(pVal + 1));

	/* CRC Cal */
	crc32_Val = CalculateCRC32(pVal, DEC_RS422_TX_SIZE - 4U);

	*(pVal + (DEC_RS422_TX_SIZE - 4U)) = (crc32_Val & 0xFF000000) >> 24;
	*(pVal + (DEC_RS422_TX_SIZE - 3U)) = (crc32_Val & 0xFF0000) >> 16;
	*(pVal + (DEC_RS422_TX_SIZE - 2U)) = (crc32_Val & 0xFF00) >> 8;
	*(pVal + (DEC_RS422_TX_SIZE - 1U)) =  crc32_Val & 0xFF;	
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : ATP_Rcv_Mode_Set
|  BRIEF      : ATP CAN Rx Mode Flag Setting Function
|  PARAMETERS : rx_flag
|  RETURNS    : RS-422 변환 값
+----------------------------------------------------------------------------*/
uint8_t  ATP_Rcv_Mode_Set(uint8_t rx_flag)
{
	uint8_t can_to_422_mode = 0U;

	rx_flag &= CAN_MODE_MASK; /* Bit 0,7만 사용 */
	
	switch (rx_flag)
	{
		case PDT_ENABLE : 
							can_to_422_mode = 0x11;
							break;
		case PDT_DISABLE : 
							can_to_422_mode = 0x01;
							break;
		case RCV_ENABLE : 
							can_to_422_mode = 0x10;
							break;
		case RCV_DISABLE : 
							can_to_422_mode = 0x00;
							break;
		default			:
							
							break;
	}
	
	return can_to_422_mode;
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Update_Data_Copy
|  BRIEF      : 업데이트 데이터 카피 함수
|  PARAMETERS : cntRx
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Update_Data_Copy(CNT32 cntRx)
{
	/* 수신받은 RX버퍼의 사이즈를 검사 */
	/* 수신받은 사이즈가 최대 버퍼 사이즈를 초과 했다면... */
    if ((cntRx) > (CNT32)SizeOfDBGRxBuf)
    {
    	
		/* 버퍼 초기화 */
		memset(&Update_Check_buf, 0, sizeof(tUpdate_Head));
        memset(&Update_General_RxData, 0, sizeof(tUpdate_RxData_General));
		memset(&Update_Download_RxData, 0, sizeof(tUpdate_RxData_Download));
    }
	/* 수신받은 사이즈가 최대 버퍼 사이즈를 초과 하지 않았다면... */
    else
    {
		/* 명령어 종류를 확인 */
		/* 소프트웨어 업데이트 커맨드이면.... */
		if((Update_Check_buf.OpCode == MAIN_OP_UPDATE) && (Update_Check_buf.Sub_OpCode == SUB_OP_UPDATE_PROCESS))
		{
			if(cntRx > sizeof(tUpdate_RxData_Download))
			{

				memset(&Update_Check_buf, 0, sizeof(tUpdate_Head));
				memset(&Update_Download_RxData, 0, sizeof(tUpdate_RxData_Download));
			}
			else
			{
				/* 수신받은 데이터를 복사. */
				memcpy(&Update_Download_RxData, &dbg_bufRx[0], cntRx);
			}
		}
		/* 일반 커맨드이면.... */
		else
		{
			if(cntRx > sizeof(tUpdate_RxData_General))
			{
				memset(&Update_Check_buf, 0, sizeof(tUpdate_Head));
				memset(&Update_General_RxData, 0, sizeof(tUpdate_RxData_General));
			}
			else
			{
				memcpy(&Update_General_RxData, &dbg_bufRx[0], cntRx);
			}
		}
    }
}



static void updateCommandProcess(unsigned int cntRx, void(*Send)(unsigned char data[], unsigned int size))
{
	uint8_t 		idx = 0U;
	uint16_t		tx_length=0U;
	uint32_t 		cal_crc32 = 0U;
	uint16_t 		block_num = 0U;
	uint16_t 		block_size = 0U;
	eRESULT 		result = FAILED;
	PRIVATE CNT32   update_cntTx;
	PRIVATE DATA08 Update_TX_Buf[SizeOfRS232TxBuf];


	switch(Update_Check_buf.OpCode)
	{
		case MAIN_OP_UPDATE:
			
			if(Update_Check_buf.Sub_OpCode == SUB_OP_UPDATE_START)
			{
				/* 수신받은 데이터 검증(CRC 및 데이터 사이즈) */
				result = General_Data_Verify(&Update_General_RxData);
//				Set_GPIO(WDG_HOLD);
				
				/*전송 데이터 HEADER 생성*/
				Update_MakeTxHeader(Update_TX_Buf, &Update_Check_buf);
				update_cntTx = 8U;
				
				/* 데이터가 정상이면... */
				if(result == SUCCEEDED)
				{	
					/* 다운로드 준비 후 */
					if(fwUpdate_ready() == False)
					{
						
						Update_TX_Buf[POS_OP_CODE] = MAIN_OP_MEMORY_ERR;
						Update_TX_Buf[POS_SUB_OPCODE] = 0x00U;
					}
				}
				else
				{
					/* Opcode CRC Error Load */
					Update_TX_Buf[POS_OP_CODE] = MAIN_OP_CRC_ERR;
					Update_TX_Buf[POS_SUB_OPCODE] = 0x00U;
				}


				/* Length Load */
				tx_length = (uint16_t)(update_cntTx + 4U);
				Update_TX_Buf[POS_LEN_LOW] = (DATA08)(tx_length);
				Update_TX_Buf[POS_LEN_HIGH] = (DATA08)((tx_length >> 8U) & 0xFFU);


				cal_crc32 = CRC_Get_CRC32(0xFFFFFFFFU, (uint8_t *)Update_TX_Buf, update_cntTx);				
				Update_TX_Buf[update_cntTx++] = (uint8_t) (cal_crc32        & 0xFFU);
				Update_TX_Buf[update_cntTx++] = (uint8_t)((cal_crc32 >> 8 ) & 0xFFU);
				Update_TX_Buf[update_cntTx++] = (uint8_t)((cal_crc32 >> 16) & 0xFFU);
				Update_TX_Buf[update_cntTx++] = (uint8_t)((cal_crc32 >> 24) & 0xFFU);

				
				Send(Update_TX_Buf, update_cntTx);
			}
			else if(Update_Check_buf.Sub_OpCode == SUB_OP_UPDATE_PROCESS)
			{
				result = Download_Data_Verify(&Update_Download_RxData);
//				Set_GPIO(WDG_HOLD);
				/*전송 데이터 header 생성*/
				Update_MakeTxHeader(Update_TX_Buf, &Update_Check_buf);
				update_cntTx = 8U;
	

				if(result == SUCCEEDED)
				{
					Update_TX_Buf[update_cntTx++] = Update_Download_RxData.curr_block_L;
					Update_TX_Buf[update_cntTx++] = Update_Download_RxData.curr_block_h;
					Update_TX_Buf[update_cntTx++] = Update_Download_RxData.total_block_L;
					Update_TX_Buf[update_cntTx++] = Update_Download_RxData.total_block_h;

					block_num   = (uint16_t) Update_Download_RxData.curr_block_h;
					block_num <<= 8;
					block_num  += Update_Download_RxData.curr_block_L;

					block_size   = (uint16_t) Update_Download_RxData.head.length_H;
					block_size <<= 8;
					block_size  += Update_Download_RxData.head.length_L;
					block_size  -= 18U;

					result = fwUpdate_stack(Update_Download_RxData.data, (SIZE32) block_size, (OFFSET32) block_num * 1024U);

					if(result == SUCCEEDED)
					{
						Update_TX_Buf[update_cntTx++] = BLOCK_RES_OK;
					}
					else
					{
						/* 수신 데이터 NG 플래그 */
						Update_TX_Buf[update_cntTx++] = BLOCK_RES_FAIL;
					}
				}
				else
				{					
					/* Opcode CRC Error Load */
					Update_TX_Buf[POS_OP_CODE] = MAIN_OP_CRC_ERR;
					Update_TX_Buf[POS_SUB_OPCODE] = 0x00U;
				}
				
				/* Length Load */
				tx_length = (uint16_t)(update_cntTx + 4U);
				Update_TX_Buf[POS_LEN_LOW] = (DATA08)(tx_length);
				Update_TX_Buf[POS_LEN_HIGH] = (DATA08)((tx_length >> 8U) & 0xFFU);

				cal_crc32 = CRC_Get_CRC32(0xFFFFFFFFU, (uint8_t *)Update_TX_Buf, update_cntTx);
				Update_TX_Buf[update_cntTx++] = (uint8_t) (cal_crc32        & 0xFFU);
				Update_TX_Buf[update_cntTx++] = (uint8_t)((cal_crc32 >> 8 ) & 0xFFU);
				Update_TX_Buf[update_cntTx++] = (uint8_t)((cal_crc32 >> 16) & 0xFFU);
				Update_TX_Buf[update_cntTx++] = (uint8_t)((cal_crc32 >> 24) & 0xFFU);

				Send(Update_TX_Buf, update_cntTx);
				
			}
			else if(Update_Check_buf.Sub_OpCode == SUB_OP_UPDATE_EXCEPTION)
			{
				/* 수신받은 데이터 검증(CRC 및 데이터 사이즈) */
				result = General_Data_Verify(&Update_General_RxData);
				
//				Set_GPIO(WDG_HOLD);			
				Update_MakeTxHeader(Update_TX_Buf, &Update_Check_buf);
				update_cntTx = 8U;


				if(result == FAILED)
				{
					
					/* Opcode CRC Error Load */
					Update_TX_Buf[POS_OP_CODE] = MAIN_OP_CRC_ERR;
					Update_TX_Buf[POS_SUB_OPCODE] = 0x00U;
				}
				else
				{
					tMode = DEBUG_MODE;
				}
				
				/* Length Load */
				tx_length = (uint16_t)(update_cntTx + 4U);
				Update_TX_Buf[POS_LEN_LOW] = (DATA08)(tx_length);
				Update_TX_Buf[POS_LEN_HIGH] = (DATA08)((tx_length >> 8U) & 0xFFU);


				/* CRC 계산 및 TxBuff Load */
				cal_crc32 = CRC_Get_CRC32(0xFFFFFFFFU, (uint8_t *)Update_TX_Buf, update_cntTx);
				Update_TX_Buf[update_cntTx++] = (uint8_t) (cal_crc32        & 0xFFU);
				Update_TX_Buf[update_cntTx++] = (uint8_t)((cal_crc32 >> 8 ) & 0xFFU);
				Update_TX_Buf[update_cntTx++] = (uint8_t)((cal_crc32 >> 16) & 0xFFU);
				Update_TX_Buf[update_cntTx++] = (uint8_t)((cal_crc32 >> 24) & 0xFFU);

				Send(Update_TX_Buf, update_cntTx);
				
			}
			else if(Update_Check_buf.Sub_OpCode == SUB_OP_UPDATE_STOP)
			{				
				/* 수신받은 데이터 검증(CRC 및 데이터 사이즈) */
				result = General_Data_Verify(&Update_General_RxData);
				
//				Set_GPIO(WDG_HOLD);
				Update_MakeTxHeader(Update_TX_Buf, &Update_Check_buf);
				update_cntTx = 8U;

				if(result == FAILED)
				{
					/* Opcode CRC Error Load */
					Update_TX_Buf[POS_OP_CODE] = MAIN_OP_CRC_ERR;
					Update_TX_Buf[POS_SUB_OPCODE] = 0x00U;
				}
				
				tx_length = (uint16_t)(update_cntTx + 4U);
				Update_TX_Buf[POS_LEN_LOW] = (DATA08)(tx_length);
				Update_TX_Buf[POS_LEN_HIGH] = (DATA08)((tx_length >> 8U) & 0xFFU);

				/* CRC 계산 및 TxBuff Load */
				cal_crc32 = CRC_Get_CRC32(0xFFFFFFFFU, (uint8_t *)Update_TX_Buf, update_cntTx);
				Update_TX_Buf[update_cntTx++] = (uint8_t) (cal_crc32        & 0xFFU);
				Update_TX_Buf[update_cntTx++] = (uint8_t)((cal_crc32 >> 8 ) & 0xFFU);
				Update_TX_Buf[update_cntTx++] = (uint8_t)((cal_crc32 >> 16) & 0xFFU);
				Update_TX_Buf[update_cntTx++] = (uint8_t)((cal_crc32 >> 24) & 0xFFU);

				Send(Update_TX_Buf, update_cntTx);
				HAL_Delay(20U);

				__disable_irq();
				HAL_NVIC_DisableIRQ(TIM3_IRQn);
				HAL_NVIC_DisableIRQ(SysTick_IRQn);

				
				fw_Update((uint32_t)0x40000U);
							
			}
			break;
			
		case MAIN_OP_SWVER: // sw 버전 정보 확인
			
			/*전송 데이터 header 생성*/
			Update_MakeTxHeader(Update_TX_Buf, &Update_Check_buf);		

			update_cntTx = 8;

			/* CheckSum Infomation 4Byte 정의 후 추가해야함*/
				Update_TX_Buf[update_cntTx++] = (uint8_t)( calc_crc        & 0xFFU);
				Update_TX_Buf[update_cntTx++] = (uint8_t)((calc_crc >>  8) & 0xFFU);
				Update_TX_Buf[update_cntTx++] = (uint8_t)((calc_crc >> 16) & 0xFFU);
				Update_TX_Buf[update_cntTx++] = (uint8_t)((calc_crc >> 24) & 0xFFU);

				/* Unit Information 64Byte Load*/
				for(idx = 0U; idx < START_MARK_SIZE; idx++)
				{
					Update_TX_Buf[update_cntTx++]  = (uint8_t)Start_Mark[idx];
				}

				for(idx = 0U; idx < PROJECT_CODE_SIZE; idx++)
				{
					Update_TX_Buf[update_cntTx++]  = (uint8_t)Project_Code[idx];
				}

				for(idx = 0U; idx < BOARD_KIND_SIZE; idx++)
				{
					Update_TX_Buf[update_cntTx++]  = (uint8_t)Board_Kind[idx];
				}

				Update_TX_Buf[update_cntTx++]  = Version_Major;
				Update_TX_Buf[update_cntTx++]  = Version_Minor;

				for(idx = 0U; idx < BUILD_DATE_SIZE; idx++)
				{
					Update_TX_Buf[update_cntTx++]  = (uint8_t)build_date[idx];
				}

				for(idx = 0U; idx < BUILD_DATA_RES_SIZE; idx++)
				{
					Update_TX_Buf[update_cntTx++]  = (uint8_t)build_res_date[idx];
				}

				for(idx = 0U; idx < BUILD_TIME_SIZE; idx++)
				{
					Update_TX_Buf[update_cntTx++]  = (uint8_t)build_time[idx];
				}

				for(idx = 0U; idx < BUILD_TIME_RES_SIZE; idx++)
				{
					Update_TX_Buf[update_cntTx++]  = (uint8_t)build_res_time[idx];
				}

				Update_TX_Buf[update_cntTx++]  = Reserved_Data1;
				Update_TX_Buf[update_cntTx++]  = Reserved_Data2;
				Update_TX_Buf[update_cntTx++]  = Reserved_Data3;

				for(idx = 0U; idx < END_MARK_SIZE; idx++)
				{
					Update_TX_Buf[update_cntTx++]  = (uint8_t)End_Mark[idx];
				}

				/* Length Load */
				tx_length = (uint16_t)(update_cntTx + 4U);
				Update_TX_Buf[POS_LEN_LOW] = (DATA08)(tx_length);
				Update_TX_Buf[POS_LEN_HIGH] = (DATA08)((tx_length >> 8U) & 0xFFU);

				/* CRC 계산 및 TxBuff Load */
				cal_crc32 = CRC_Get_CRC32(0xFFFFFFFFU, (uint8_t *)Update_TX_Buf, update_cntTx);
				Update_TX_Buf[update_cntTx++] = (uint8_t) (cal_crc32        & 0xFFU);
				Update_TX_Buf[update_cntTx++] = (uint8_t)((cal_crc32 >> 8 ) & 0xFFU);
				Update_TX_Buf[update_cntTx++] = (uint8_t)((cal_crc32 >> 16) & 0xFFU);
				Update_TX_Buf[update_cntTx++] = (uint8_t)((cal_crc32 >> 24) & 0xFFU);

				Send(Update_TX_Buf, update_cntTx);
				break;
				
			default:
				break;
	}
}




void Update_MakeTxHeader(uint8_t *pTxbuf, tUpdate_Head *pRxdata)
{
	pTxbuf[POS_NET_ID1] = pRxdata->Code_C;
	pTxbuf[POS_NET_ID2] = pRxdata->Code_S;
	pTxbuf[POS_NET_ID3] = pRxdata->Code_I;
	pTxbuf[POS_NET_ID4] = pRxdata->Code_N;

	pTxbuf[POS_OP_CODE]    = pRxdata->OpCode;
	pTxbuf[POS_SUB_OPCODE] = pRxdata->Sub_OpCode;
	pTxbuf[POS_LEN_LOW]    = 0x00U;
	pTxbuf[POS_LEN_HIGH]   = 0x00U;
}


static void bufferClear(void)
{
	memset(&Update_Check_buf, 0, sizeof(tUpdate_Head));
	memset(&Update_General_RxData, 0, sizeof(tUpdate_RxData_General));
	memset(&Update_Download_RxData, 0, sizeof(tUpdate_RxData_Download));
	memset(dbg_bufRx, 0, sizeof(dbg_bufRx));
}
/************************************************ APP RS-232(Debugging) Control Logic End ***********************************************/

