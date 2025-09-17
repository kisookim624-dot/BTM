/**
  ******************************************************************************
  * @file    APP_Usart.h 
  * @author  Ki Soo, Kim
  * @email	 kskim@csin.kr
  * @version V0.1
  * @date    9-Sep-2025
  * @brief   Usart Com BSP APP
  ******************************************************************************
  * @attention
  *		V0.1		initial version
  *
  ******************************************************************************
  */
#ifndef _APP_RS232_H_
#define _APP_RS232_H_
/************************************************ Include Start ***********************************************/
#include "project_def.h"
#include "CSIN_TYPE.h"
#include "cmsis_os2.h"
/************************************************ Include End ***********************************************/

/************************************************ Defines Start ***********************************************/
#define DEBUG

#ifdef DEBUG

#ifdef _USE_FW_UPDATE_BY_RS232

/* RS-422 Data SIZE */
#define DEC_RS422_TX_SIZE		    6
#define SPARE_RS422_TX_SIZE			255
#define DEC_RS422_RX_SIZE		    32
#define SPARE_RS422_RX_SIZE			255



#define CAN_MODE_MASK 0x81

#define PDT_ENABLE	  0x01
#define PDT_DISABLE	  0x00
#define RCV_ENABLE	  0x81
#define RCV_DISABLE   0x80


#define DEBUG_TSK_ON			 		 0x0001U
#define RS422_DEC_TX_TSK_ON			 	 0x0001U
#define RS422_SPARE_RX_TSK_ON			 0x0002U

#define UART_MAX_CHANNEL 	2

#define APP_UART_CH4		0
#define APP_UART_CH8		1

#define BALISE_ACTIVE		0x80
#define BALISE_TPC_ON		0x01

#define UART1_GET_BUF_MAX	2U*1024U  // uart rx buffer size


#define DEBUG_MODE     		0x01
#define UPDATE_MODE    		0x02
#define Update_Expire_Time	30000U
#define DBG_RX_CMPT_CNT		20U		/* ms */

#define MAIN_OP_SWVER       0x01 
#define MAIN_OP_UPDATE      0x02    	
#define MAIN_OP_RES_UPADTE 		 0x0F        
#define MAIN_OP_BLOCK_SIZE_ERR   0xFA        /* Block Size Error */
#define MAIN_OP_ID_ERR           0xFB        /* Network ID Error */
#define MAIN_OP_OPCODE_ERR       0xFC        /* Opcode or Sub-Opcode Error */
#define MAIN_OP_MEMORY_ERR       0xFD        /* Memory Read or Write Error */
#define MAIN_OP_CRC_ERR          0xFE        /* CRC Error */
#define MAIN_OP_SIZE_ERR         0xFF        /* Size Error */

#define SUB_OP_UPDATE_START      0x01
#define SUB_OP_UPDATE_PROCESS    0x02
#define SUB_OP_UPDATE_EXCEPTION  0x03
#define SUB_OP_UPDATE_STOP   	 0x04

#define BLOCK_RES_OK             0x01
#define BLOCK_RES_FAIL			 0x02

#define POS_NET_ID1				 0x00
#define POS_NET_ID2				 0x01
#define POS_NET_ID3              0x02
#define POS_NET_ID4				 0x03
#define POS_OP_CODE				 0x04
#define POS_SUB_OPCODE			 0x05
#define POS_LEN_LOW				 0x06
#define POS_LEN_HIGH			 0x07
/************************************************ Defines End ***********************************************/

#endif	// _USE_FW_UPDATE_BY_RS232

/************************************************ Struct Start ***********************************************/
/* Buffer size of debug Rx to use */
enum E_DBG_BUF_SIZE
{
#ifdef _USE_FW_UPDATE_BY_RS232
	SizeOfDBGRxBuf	= 1280U
#else
	SizeOfDBGRxBuf	= 256U
#endif
};

typedef enum eComBridgeMode_tag
{
	DBGToMCU	= 0,
	DBGToModem	= 1,
	DBGToGPS    = 2,
}eComBridgeMode;

#ifdef _USE_FW_UPDATE_BY_RS232
enum E_RS232_BUF_SIZE
{
	SizeOfRS232TxBuf	= 1280U,
	SizeOfRS232RxBuf	= 1280U
};
#endif

#ifdef _USE_FW_UPDATE_BY_RS232
typedef struct
{
  	uint8_t Code_C;
  	uint8_t Code_S;
    uint8_t Code_I;
    uint8_t Code_N;
	uint8_t OpCode;
	uint8_t Sub_OpCode;
  	uint8_t	length_L;
    uint8_t length_H;
}tUpdate_Head;


typedef struct
{
  	tUpdate_Head	head;
	uint8_t	    crc32[4];
}tUpdate_RxData_General;

typedef struct
{
  	tUpdate_Head	head;
	uint8_t 	curr_block_L;
	uint8_t 	curr_block_h;
	uint8_t 	total_block_L;
	uint8_t 	total_block_h;
	uint8_t     block_size_L;
	uint8_t	    block_size_h;
	uint8_t 	data[1024U];
	uint8_t	    crc32[4];
}tUpdate_RxData_Download;
typedef struct _sRingBufParm_tag
{
  DATA08 *DataBufp;
  DATA32 BufLen;	
  DATA32 WrIdx;
  DATA32 RdIdx;
  DATA32 GetTout;

  DATA32 WrCnt;
  DATA32 WrBusy;	
 
}sRingBufParm;

#endif	// _USE_FW_UPDATE_BY_RS232
/************************************************ Struct End ***********************************************/

/************************************************ External Variable Start ***********************************************/
extern sRingBufParm PrintfTxBuf;
extern sRingBufParm stUart1RxBuf;
extern uint16_t Update_Expire_Timer;
extern osEventFlagsId_t dbg_evtHandle;
extern osEventFlagsId_t rs422_evtHandle;
/************************************************ External Variable Start ***********************************************/


/************************************************ External Functions Start ***********************************************/
extern void mprintf_Init(void);
extern void mprintf(const char format[], ...);
extern void RS232_Task(void *arg);
extern void DEC_RS422_Task(void *arg);
extern void SPARE_RS422_Task(void *arg);

extern void DEBUG_Callback(void *argument);
#endif /* DEBUG */

#endif	// _APP_RS232_H_
/************************************************ External Functions End ***********************************************/




