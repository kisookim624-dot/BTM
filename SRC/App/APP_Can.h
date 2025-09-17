/**
  ******************************************************************************
  * @file    APP_Can.h
  * @author  Ki Soo, Kim
  * @email	 kskim@csin.kr
  * @version V0.1
  * @date    9-Sep-2025
  * @brief   APP CAN 
  ******************************************************************************
  * @attention
  *		V0.1		initial version
  *
  ******************************************************************************
  */
/************************************************ include Start ***********************************************/
#include "CSIN_TYPE.H"
/************************************************ include End ***********************************************/

/************************************************ Define Start ***********************************************/
#define COM_TO_ATP1_DATA_SIZE		8
#define CAN_TX_SUCCESS				1
#define CAN_TX_FAIL					0
#define CAN_RX_COMPLETE				1

/* CAN_PACKET DEFINITION */
#define	CAN_PKT_SUCCESS	1U
#define CAN_PKT_FAIL	0U

#define CAN_RX_MAX				((uint8_t)(128U))
#define CAN_RX_Next(index) 		(((index) + 1U) % (uint8_t)CAN_RX_MAX)
#define CAN_DATA_SIZE   		((uint8_t)8U)

/* TOTAL Packet */
#define BTM_TO_ATP_TOTAL_PACKET		15
#define ATP_TO_BTM_TOTAL_PACKET		3

/* TOTAL Size */
#define BTM_TO_ATP_SIZE		(BTM_TO_ATP_TOTAL_PACKET  * 8)
#define ATP_TO_BTM_SIZE		(ATP_TO_BTM_TOTAL_PACKET  * 8)

/* BTM_COM CAN Frame */
#define CAN_RX_START_FRAME  0
#define CAN_RX_ATP_BTPM_END_FRAME	(ATP_TO_BTM_TOTAL_PACKET)

/* ATP COM -> BTM COM CAN Frame */
#define ATP1_TO_BTM1_F1		0x400
#define ATP1_TO_BTM1_F2		0x401
#define ATP1_TO_BTM1_F3		0x402

#define ATP1_TO_BTM2_F1		0x410
#define ATP1_TO_BTM2_F2		0x411
#define ATP1_TO_BTM2_F3		0x412

#define ATP2_TO_BTM1_F1		0x408
#define ATP2_TO_BTM1_F2		0x409
#define ATP2_TO_BTM1_F3		0x410

#define ATP2_TO_BTM2_F1		0x418
#define ATP2_TO_BTM2_F2		0x419
#define ATP2_TO_BTM2_F3		0x420


/* BTM COM -> ATOP COM CAN Frame */
/* BTM1 -> ATP1 CAN ID */
#define BTM1_TO_ATP1_F1		0x100
#define BTM1_TO_ATP1_F15	0x10E
/* BTM1 -> ATP2 CAN ID */
#define BTM1_TO_ATP2_F1		0x200
#define BTM1_TO_ATP2_F15	0x20E
/* BTM2 -> ATP1 CAN ID */
#define BTM2_TO_ATP1_F1		0x110
#define BTM2_TO_ATP1_F15	0x11E
/* BTM2 -> ATP1 CAN ID */
#define BTM2_TO_ATP2_F1		0x210
#define BTM2_TO_ATP2_F15	0x21E

/* Can Sequence */
#define CAN_SEQ_NUM	256

/* CAN Event */
#define TOTAL_CAN_EVT	0x000FU
#define CAN_CH1_TXEVT	0x0001U
#define CAN_CH2_TXEVT	0x0002U
#define CAN_CH1_RXEVT	0x0004U
#define CAN_CH2_RXEVT	0x0008U

/* Balise 관련 Define */
#define BALISE_CONVER_MS	1000 /* CM/s -> CM/ms 변환 */
#define BALISE_RCV_RANGE	70   /* 발리스 수신 유효 범위 */

#define TELEGRAM_LONG		0x01
#define TELEGRAM_SHORT		0x02

#define BALISE_NUM			10 /* Balise buf 갯수 */


#define ATP_BALISE_ACK		(0x02)
/************************************************ Define End ***********************************************/

/************************************************ Struct Start ***********************************************/
typedef struct
{
	uint32_t id;
	uint8_t  data[8];
} CAN_RX_MSG;

typedef struct
{
	CAN_RX_MSG rxmsg[CAN_RX_MAX];
	uint16_t head;
	uint16_t tail;
} CAN_RX_BUFFER;

/* CAN_Frame1 Data */
typedef struct{
	uint8_t	seq_num;
	uint8_t	status_info;
	uint8_t	telegram;
	uint8_t	data[5];
}Can_Tx_First_Frame;

typedef struct{
	uint8_t data[8];
}Can_Tx_Data_Fromat;

/* CAN_Frame Last Data */
typedef struct{
	uint8_t   data[3];
	uint32_t  balise_time_loc;
	uint8_t   balise_dis_loc_1;
}__attribute__((packed))  Can_Tx_Balise_Frame;

/* CAN_Frame Last Data */
typedef struct{
	uint8_t  balise_dis_loc_2[3];
	uint32_t crc32val;
	uint8_t  recv_level;
}__attribute__((packed))  Can_Tx_Last_Frame;

typedef struct typeCAN_BTM_TO_ATP_tag
{
	/* frame 1 */
	Can_Tx_First_Frame	frame1;
	/* frame 2 ~  -> SPI_RX Data Packet */
	Can_Tx_Data_Fromat	frame_data[BTM_TO_ATP_TOTAL_PACKET-3U];
	/* frame balise */	
	Can_Tx_Balise_Frame frame_balise;
	/* frame Last */
	Can_Tx_Last_Frame	frame_last;
}typeCAN_BTM_TO_ATP;

/* CAN_Frame Last Data */
typedef struct{
	/* frame 1 */
	uint8_t year;
	uint8_t month;
	uint8_t date;
	uint8_t hour;
	uint8_t minute;
	uint8_t second;
	uint8_t spare[2];
	
	/* frame 2 */
	uint8_t seq;
	uint8_t mode;
	uint16_t odd; /* 열차 속도 */
	uint32_t time; /*최종 센서 입력 예상시간 */
	
	/* frame 3 */
	uint32_t distance;
	uint32_t crc32;
}__attribute__((packed))  ATP_CAN_RX_DATA;


typedef struct
{
   uint8_t year;
   uint8_t month;
   uint8_t date;
   uint8_t hour;
   uint8_t minute;
   uint8_t second;
} __attribute__((packed)) Current_Time_Information;
/************************************************ Struct End ***********************************************/

/************************************************ External Variable Start ***********************************************/
extern osMessageQueueId_t can_MsgQueueHandle;
extern osMessageQueueId_t can2_MsgQueueHandle;
extern osTimerId_t BALISE_timerHandle;

extern uint8_t can2_tx_data[256];
extern uint8_t Can1_Startflag;
extern uint8_t Can2_Startflag;

extern uint8_t Balise_Can1_buf[BALISE_NUM][256];
extern uint8_t Balise_Buf_flag;
extern uint8_t Balise_Buf_chk;
extern uint8_t Balise_Buf_init;
/************************************************ External Variable End ***********************************************/

/************************************************ External Functions Start ***********************************************/
extern void COM_TO_ATP1_CANTX_Task(void *arg);
extern void COM_TO_ATP2_CANTX_Task(void *arg);
extern void ATP1_TO_COM_CANRX_Task(void *arg);
extern void ATP2_TO_COM_CANRX_Task(void *arg);
extern void SPARE_CAN3_Task(void *arg);
extern void CAN_RX_Save(uint8_t can, uint32_t id, uint8_t* rxdata);
extern void CAN_Data_Send_Proc(uint8_t *can_data ,uint8_t can_ch);
extern void BALISE_Callback(void *argument);
extern Current_Time_Information* Real_Time_Value_Get(void);
/************************************************ External Functions End ***********************************************/


