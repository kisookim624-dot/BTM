/**
  ******************************************************************************
  * @file    APP_Can.c 
  * @author  Ki Soo, Kim
  * @email	 kskim@csin.kr
  * @version V0.1
  * @date    9-Sep-2025
  * @brief   CAN 통신 APP
  ******************************************************************************
  * @attention
  *		V0.1		initial version
  *
  ******************************************************************************
  */
/************************************************ Include Start ***********************************************/
#include "main.h"
#include "BSP_Can.h"
#include "APP_Can.h"
#include "StrLib.h"
#include "UsrCmdlnp.h"
#include "APP_I2c.h"
#include "MemLib.h"
#include "Crc.h"
#include "msg.h"
#include "rbuff.h"
#include "APP_EMMC.h"
#include "APP_Rtx.h"
#include "APP_Spi.h"
#include <math.h>
/************************************************ Include End ***********************************************/

/************************************************ Variable Start ***********************************************/
typeCAN_BTM_TO_ATP	BTM_to_ATP1_Buf = {0,};		/* CAN_TX ATC_TO_ATC_Type */
static CAN_RX_BUFFER CAN1_Rx_Buffer; /* CAN1 Ring Buffer */
static CAN_RX_BUFFER CAN2_Rx_Buffer; /* CAN2 Ring Buffer */
static CAN_RX_BUFFER CAN3_Rx_Buffer; /* CAN3 Ring Buffer */
static CAN_RX_BUFFER atp1_to_btm_data  = {0,};
static CAN_RX_BUFFER atp2_to_btm_data  = {0,};

static uint8_t atp1_to_btm_Ctl_buf[256] = {0,};
static uint8_t atp2_to_btm_Ctl_buf[256] = {0,};

uint8_t Can1_Startflag = 0;
uint8_t Can2_Startflag = 0;

void* btm_to_atp_send_soc;

static uint32_t can_sid[TOTAL_FD_CAN_CH] = {BTM1_TO_ATP1_F1, BTM1_TO_ATP2_F1};	/* CAN TX ID */
static uint32_t can_sid_idx[TOTAL_FD_CAN_CH] = {0,}; /* CAN TX ID Number Index */

uint8_t can2_tx_data[256] = {0,};

/* Balise Calc Variable */
static uint32_t Balise_Time_Loc_u32 = 0;
static uint32_t Balise_Distance_Loc_u32 = 0;

/* Balise Data Can Tx Buffer */
uint8_t Balise_Can1_buf[BALISE_NUM][256];
uint8_t Balise_Can2_buf[BALISE_NUM][256];

static uint8_t Balise_100ms_Ch1_Send = 0;
static uint8_t ATP_Balise_Ack = 0; /* ATP -> BTM Balise Ack 2Bytes BIT1 */
uint8_t Balise_Buf_flag = 0;
uint8_t Balise_Buf_chk = 0;
uint8_t Balise_Buf_init = 0;

static Current_Time_Information g_last_time  = {0,};
/************************************************ Variable End ***********************************************/
/************************************************ Functions Start ***********************************************/
static void BTM_TO_ATP_Setting_Proc(uint8_t *com_setting, uint8_t can_ch);
static void CAN_Frame1_Data_Create(BTM_SPI_Packet* setting_data);
static void Can_Id_Setting_Proc(uint8_t can_ch, uint8_t id_idx[]);
static void BTM1_ATP_Id_Set(uint8_t can_ch, uint8_t id_idx[]);
static void BTM2_ATP_Id_Set(uint8_t can_ch, uint8_t id_idx[]);
static void CAN_Tx_Fault_Check(uint8_t check, uint8_t can_ch, uint8_t* send_cnt);
static uint8_t ATP1_CAN_Rx_Buf_Proc(uint8_t* pVal, uint32_t can_id);
static uint8_t ATP2_CAN_Rx_Buf_Proc(uint8_t* pVal, uint32_t can_id);
static void CAN_DATA_Copy(uint8_t can_ch);
static uint8_t CAN_PktVerify(uint8_t *verify_data);
static void CAN_RX_Load(uint8_t can, uint32_t* id, uint8_t* rxdata);
static uint8_t CAN_RX_Empty(uint8_t can);
static uint8_t CAN_RX_Full(uint8_t can);
static void Balise_Loc_Data_Set(uint16_t* spd, uint32_t* time, uint32_t* dis, uint8_t *can_data);
static void Balise_ATP_Ack_Check(uint8_t *can_data);
static void Realtime_Update(uint8_t* data);
static uint8_t* Balise_ATP_Ack_Get(void);
static void Balise_Spd_Dis_Update(uint16_t* spd, uint32_t* time, uint32_t* dis);
static void Balise_Loc_Calc(uint16_t* spd, uint32_t* time, uint32_t* dis);
static void Balise_Buffer_Loc_Set(uint8_t* buf_flag, uint8_t* buf_init);
static void Balise_Rcv_Buf_Clear(uint8_t* b_send_flag, uint8_t* buf_flag, uint8_t* buf_chk);
static void Balise_First_Send(uint8_t* buf_init);
static void Balise_dis_time_Info_Update(void);
/************************************************ Functions End ***********************************************/
/************************************************ APP CAN Logic Start ***********************************************/
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Balise_Buffer_Loc_Set
|  BRIEF      : 발리스 수신 시, 다음 발리스 데이터를 전송하기 위해 Buffer 위치 변경 함수
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Balise_Buffer_Loc_Set(uint8_t* buf_flag, uint8_t* buf_init)
{
	if(*buf_init == 1) *buf_init = 0;
	(*buf_flag)++;
	*buf_flag %= (uint8_t)BALISE_NUM;
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Balise_Rcv_Buf_Clear
|  BRIEF      : 발리스 데이터 전송 중, 100ms 동안 발리스 데이터가 수신 되지 않을 경우 1초 
|				주기로 ND 상태로 전송할수 있도록 클리어하는 함수
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Balise_Rcv_Buf_Clear(uint8_t* b_send_flag, uint8_t* buf_flag, uint8_t* buf_chk)
{
	*b_send_flag = 0;
	*buf_chk = 0;
	*buf_flag = 0;
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Balise_First_Send
|  BRIEF      : 대기 상태 -> 발리스 수신 즉시 CAN 데이터 전송하기위한 함수
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Balise_First_Send(uint8_t* buf_init)
{
	osTimerStop(BALISE_timerHandle);
	
	/* 발리스 데이터 최초 수신 시 버퍼 관리를 위하여 해당 플래그 Setting */
	if(*buf_init == 0) *buf_init = 1;
	
	if(Can1_Startflag == 0)
	{
		Can1_Startflag = 1U;
		CAN_Data_Send_Proc(Balise_Can1_buf[Balise_Buf_chk], FD_CAN_CH1);
	}
	osTimerStart(BALISE_timerHandle, RTX_TIMER(100));
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : BALISE_Callback
|  BRIEF      : 
|  PARAMETERS : *argument
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void BALISE_Callback(void *argument)
{
	static uint8_t balise_nd_timer = 0;
	
	/* 발리스 수신 시, 100ms 주기로 CAN 데이터 전송 */
	if(Balise_100ms_Ch1_Send == 1)
	{
		/* 100ms 이내로 다른 발리스 데이터 수신 시 */
		if(Balise_Buf_chk != Balise_Buf_flag)
		{
			PRINTF_BALISE_DBG("[%d]Callback Check -> %d Buf -> %d\n", HAL_GetTick(), Balise_Buf_chk, Balise_Buf_flag);
			if(Can1_Startflag == 0)
			{
				Can1_Startflag = 1U;
				CAN_Data_Send_Proc(Balise_Can1_buf[Balise_Buf_flag], FD_CAN_CH1);
			}
		}
		else
		{
			/* 100ms Callback 동안 다른 발리스 데이터가 수신 안될경우 해당 데이터 클리어 */
			Balise_Rcv_Buf_Clear(&Balise_100ms_Ch1_Send, &Balise_Buf_flag, &Balise_Buf_chk);
			PRINTF_BALISE_DBG("Balise 100ms after\n");
			PRINTF_BALISE_DBG("[%d]Callback Clear %d\n", HAL_GetTick(), Balise_Buf_chk, Balise_Buf_flag);
		}		
		balise_nd_timer = 2; /* 100ms Callback에 맞춤.. */
	}
	/* 발리스 미수신(PDT ND 모드)일 경우 1초 주기로 CAN데이터 전송*/
	else 
	{
		if(balise_nd_timer >= 10)
		{
			if(Can1_Startflag == 0)
			{
				Can1_Startflag = 1U;	/* SPI_RX Msg put Ok -> Can1_Starflag Seetting */
				CAN_Data_Send_Proc(Balise_Can1_buf[Balise_Buf_chk], FD_CAN_CH1);
				balise_nd_timer = 0;
			}			
			PRINTF_BALISE_DBG("[%d]Balise Rcv -> ND Mode Set Time\n", HAL_GetTick());
		}
		balise_nd_timer++;
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : COM_TO_ATP1_CANTX_Task
|  BRIEF      : ATP1 COM Tx CAN CH1 Function
|			    FPGA(DEC)#A -> BTM COM -> CAN CH1 TX
|  PARAMETERS : *arg
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void COM_TO_ATP1_CANTX_Task(void *arg)
{
	static uint8_t can_ch = FD_CAN_CH1;
	osStatus_t status;
	uint8_t can1_tx_data[256] = {0,};
	UNUSED(arg);
	osDelay(RTX_DELAY(200U));

	for(;;)
	{
		status = osMessageQueueGet(can_MsgQueueHandle, &can1_tx_data, NULL, 0U);
		if(status == osOK)
		{	
			memcpy(&Balise_Can1_buf[Balise_Buf_chk][0], &can1_tx_data[0], 256U);

			/* 발리스 데이터 수신 시 */		
			if((Balise_Can1_buf[Balise_Buf_chk][1] == TELEGRAM_LONG) || (Balise_Can1_buf[Balise_Buf_chk][1] == TELEGRAM_SHORT))
			{
				if(Balise_100ms_Ch1_Send == 0)
				{
					Balise_100ms_Ch1_Send = 1;
					/* 발리스 수신 시 최초 전송 함수 */
					Balise_First_Send(&Balise_Buf_init);
				}
				/* 발리스 버퍼 인덱스 증가  */
				Balise_Buf_chk++;
				Balise_Buf_chk %= (uint8_t)BALISE_NUM;

				PRINTF_CAN_DBG("[%d_CAN]Telegram Data Set!!\n", HAL_GetTick());
			}
			else
			{
				PRINTF_CAN_DBG("[%d]CAN_TD : %d\n", HAL_GetTick(), Balise_Can1_buf[Balise_Buf_chk][1]);
			}
		}
		else
		{
			osDelay(RTX_DELAY(1U));
		}
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : COM_TO_ATP2_CANTX_Task
|  BRIEF      : ATP2 COM Tx CAN CH2 Function
|			    FPGA(DEC)#B -> BTM COM -> CAN CH2 TX
|  PARAMETERS : *arg
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void COM_TO_ATP2_CANTX_Task(void *arg)
{
	static uint8_t can_ch = FD_CAN_CH2;
	osStatus_t status;
	
	UNUSED(arg);
	osDelay(RTX_DELAY(200U));

	for(;;)
	{
		if((Can1_Startflag == 0) && (Can2_Startflag == 0))
		{
			status = osMessageQueueGet(can2_MsgQueueHandle, &can2_tx_data, NULL, 0U);
			if(status == osOK)
			{
				Can2_Startflag = 1U;	/* SPI_RX Msg put Ok -> Can1_Starflag Seetting */
				CAN_Data_Send_Proc(can2_tx_data, FD_CAN_CH2);
			}
			else
			{
				osDelay(RTX_DELAY(1U));
			}
		}
		else
		{
			osDelay(RTX_DELAY(1U));
		}
	}
}

/*---------------------------------------------------------------------------
|  FUNCTIONS  : ATP1_TO_COM_CANRX_Task
|  BRIEF      : ATP1 COM Rx CAN CH1 Function
|  PARAMETERS : *arg
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void ATP1_TO_COM_CANRX_Task(void *arg)
{
	static uint8_t can_ch = FD_CAN_CH1;

	uint32_t id;
	uint8_t can_rx_data[8] = {0, };
	uint8_t can_rx_complete_flag = 0U;
	uint8_t packet_verify = 0;
	uint16_t train_spd_u16 = 0;
	uint32_t sensor_time_u32 = 0;
	uint32_t mov_distance_u32 = 0;
	
	UNUSED(arg);
	osDelay(RTX_DELAY(200U));

	for(;;)
	{
		/* Receive buffer is not empty */
		if(CAN_RX_Empty(can_ch) == 0U)
		{
		   /* Load data from the receive buffer */
		   CAN_RX_Load(can_ch, &id, can_rx_data);
//		   PRINTF_CAN_DBG("[CAN CH1] Data OK\r\n");
		   /* CAN ID 확인후 데이터 복사 */
		   can_rx_complete_flag = ATP1_CAN_Rx_Buf_Proc(can_rx_data, id);
		   /* 데이터 수신 완료 시 */
		   if(can_rx_complete_flag == CAN_RX_COMPLETE)
		   {
		   		/* 사용할 데이터 복사 */
				CAN_DATA_Copy(can_ch);
				
				/* CAN Packet 검사 */
				packet_verify = CAN_PktVerify(atp1_to_btm_Ctl_buf);

				if(packet_verify == CAN_PKT_SUCCESS)
				{
					I2C_LED_ON_OFF_Timer(I2C_LOC1, I2C_CANFD1_RX, 30);

					Dec_Rs422_Tx_Msg_Put(&atp1_to_btm_Ctl_buf[8]);
					/* Balise Loc Data Setting */
					Balise_Loc_Data_Set(&train_spd_u16, &sensor_time_u32, &mov_distance_u32, &atp1_to_btm_Ctl_buf[8]);

					/* Balise Ack Check */
					Balise_ATP_Ack_Check(&atp1_to_btm_Ctl_buf[8]);

					/* Real Time Update */
					Realtime_Update(&atp1_to_btm_Ctl_buf[0]);
					
//					PRINTF_CAN_DBG("[CAN CH %d] Rx Success\r\n", can_ch + 1);
				}
				
			    HEXA_VIEW_CAN_RX(atp1_to_btm_Ctl_buf, ATP_TO_BTM_SIZE, 8);
		   }
		}
		else
		{
//			Balise_Spd_Dis_Update(&train_spd_u16, &sensor_time_u32, &mov_distance_u32);
			osDelay(RTX_DELAY(1U));
		}
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : ATP2_TO_COM_CANRX_Task
|  BRIEF      : ATP2 COM Rx CAN CH2 Function
|  PARAMETERS : *arg
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void ATP2_TO_COM_CANRX_Task(void *arg)
{
	static uint8_t can_ch = FD_CAN_CH2;
	
	uint32_t id;
	uint8_t can_rx_data[8] = {0, };
	uint8_t can_rx_complete_flag = 0U;
	uint8_t packet_verify = 0;	
	UNUSED(arg);
	osDelay(RTX_DELAY(200U));

	for(;;)
	{
		/* Receive buffer is not empty */
		if(CAN_RX_Empty(can_ch) == 0U)
		{
		   /* Load data from the receive buffer */
		   CAN_RX_Load(can_ch, &id, can_rx_data);
		   PRINTF_CAN_DBG("[CAN CH2] Data OK\r\n");
		   /* CAN ID 확인후 데이터 복사 */
		   can_rx_complete_flag = ATP2_CAN_Rx_Buf_Proc(can_rx_data, id);
		   /* 데이터 수신 완료 시 */
		   if(can_rx_complete_flag == CAN_RX_COMPLETE)
		   {
		   		/* 사용할 데이터 복사 */		   
				CAN_DATA_Copy(can_ch);
				
				/* CAN Packet 검사 */
				packet_verify = CAN_PktVerify(atp2_to_btm_Ctl_buf);

				if(packet_verify == CAN_PKT_SUCCESS)
				{					
					I2C_LED_ON_OFF_Timer(I2C_LOC1, I2C_CANFD2_RX, 30);
					PRINTF_CAN_DBG("[CAN CH %d] Rx Success\r\n", can_ch + 1);
				}				
			    HEXA_VIEW_CAN_RX(atp2_to_btm_Ctl_buf, ATP_TO_BTM_SIZE, 8);
		   }
		}
		else
		{
			osDelay(RTX_DELAY(1U));
		}
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : SPARE_CAN3_Task
|  BRIEF      : Com tx, Spare COM Rx CAN CH3 Function
|  PARAMETERS : *arg
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void SPARE_CAN3_Task(void *arg)
{
	static FDCAN_HandleTypeDef *phcan = &fd_hcan3;	
	static uint8_t can_ch = FD_CAN_CH3;
	static uint32_t can_sid = 0x000;
	uint8_t can_data[256] = {0,};

	UNUSED(arg);	
	osDelay(RTX_DELAY(200U));

	for(;;)
	{
		osDelay(RTX_DELAY(500U));
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Balise_Spd_Dis_Update
|  BRIEF      : Balise Speed, Distance Update Function
|  PARAMETERS : *spd, *time, *dis
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Balise_Spd_Dis_Update(uint16_t* spd, uint32_t* time, uint32_t* dis)
{
	/* 1ms주기로 시간 업데이트 */
	Balise_Loc_Calc(spd, time, dis);
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Balise_Loc_Data_Set
|  BRIEF      : ATP CPU -> BTM COM Alise Location Info Set Function
|  PARAMETERS : *spd, *time, *dis, *can_data
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Balise_Loc_Data_Set(uint16_t* spd, uint32_t* time, uint32_t* dis, uint8_t *can_data)
{
	*spd  = 0;
	*time = 0;
	*dis  = 0;
	
	/* Speed Set. */
	*spd |= *(can_data + 2);
	*spd |= *(can_data + 3) << 8U;

	/* Time Set. */
	*time |= *(can_data + 4);
	*time |= *(can_data + 5) << 8U;
	*time |= *(can_data + 6) << 16U;	
	*time |= *(can_data + 7) << 24U;

	/* Distance Set. */
	*dis |= *(can_data + 8);
	*dis |= *(can_data + 9)  << 8U;
	*dis |= *(can_data + 10) << 16U;	
	*dis |= *(can_data + 11) << 24U;

	Balise_Loc_Calc(spd, time, dis);

	PRINTF_BALISE_LOC("Blise Loc\t Spd -> %dcm time -> %dms Dis -> %ucm\n", *spd, *time, *dis);
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Balise_ATP_Ack_Check
|  BRIEF      : ATP CPU -> BTM COM Balise Ack Check
|  PARAMETERS : *can_data
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Balise_ATP_Ack_Check(uint8_t *can_data)
{
	/* ATP 장치로부터 Balise 신호 수신 Ack가 왔을때.. */
	if((*(can_data + 1) &  ATP_BALISE_ACK) == ATP_BALISE_ACK)
	{
		ATP_Balise_Ack = 1U;
		PRINTF_BALISE_DBG("ATP Ack Rcv\n");
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Realtime_Update
|  BRIEF      : ATP CPU -> BTM COM Balise Ack Check
|  PARAMETERS : *data(Can Rx Data)
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Realtime_Update(uint8_t* data)
{
	memcpy(&g_last_time, data, sizeof(Current_Time_Information));
	
//	PRINTF_CAN_DBG(" - RTC TIME : %d/%02d/%02d %02d:%02d:%02d\n", g_last_time.year + 1900, g_last_time.month, g_last_time.date, 
//																  g_last_time.hour, g_last_time.minute, g_last_time.second);
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Real_Time_Value_Get
|  BRIEF      : 실시간 시간 Get
|  PARAMETERS : None
|  RETURNS    : 실시간 시간
+----------------------------------------------------------------------------*/
Current_Time_Information* Real_Time_Value_Get(void)
{
	return &g_last_time;
}


/*---------------------------------------------------------------------------
|  FUNCTIONS  : Balise_ATP_Ack_Get
|  BRIEF      : ATP CPU -> BTM COM Balise Ack Data Get
|  PARAMETERS : None
|  RETURNS    : ATP_Balise_Ack
+----------------------------------------------------------------------------*/
uint8_t* Balise_ATP_Ack_Get(void)
{
	return &ATP_Balise_Ack;
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Balise_Loc_Calc
|  BRIEF      : 발리스 중심점 위치 계산함수(시간, 거리)
|  PARAMETERS : *spd, *time, *dis
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Balise_Loc_Calc(uint16_t* spd, uint32_t* time, uint32_t* dis)
{
	float balise_1ms_movdis = 0;
	float balise_pass_time = 0;
	float balise_center_pass = 0;
	float balise_loc_time = 0; 	   /* ATP로 보내는 발리스 중심점 시간 */
	float balise_loc_distance = 0; /* ATP로 보내는 발리스 중심점 거리 */

	/* 1. 1ms 이동거리 -> 현재속도를 1000으로 나눈다.(1ms마다 거리 값에 더해준다.) */
	if(*spd > 0)
	{
		balise_1ms_movdis = (float)*spd / BALISE_CONVER_MS;		
		PRINTF_BALISE_LOC("1ms Move -> %fcm\n", balise_1ms_movdis);
	}
	/* 속도가 0 이하일 경우 계산 수행 없이 함수 탈출 */
	else
	{
		return;
	}

#if 0
	*dis  += (uint32_t)balise_1ms_movdis;/* 1ms주기로 거리정보 갱신 */
	*time += 1; /* 1ms주기로 시간값 업데이트 */
#endif

	/* 2. 유효범위 통과 시간 -> 70cm를 1ms 이동거리로 나눈다. */
	balise_pass_time = (float)BALISE_RCV_RANGE / balise_1ms_movdis;
	balise_pass_time = round(balise_pass_time); /* round 함수 사용하여 변수값 반올림 처리. */
	PRINTF_BALISE_LOC("Time to pass the effective range -> %fms\n", balise_pass_time);
	
	/* 3. 중심점 통과 시간 -> 발리스 통과 시간을 2로 나눈다 */
	balise_center_pass = (balise_pass_time / 2) - 2;
	PRINTF_BALISE_LOC("Center Pass Time -> %fms\n", balise_center_pass);

	/* 4. 중심점 통과 시간 -> 최초 검출 시점 */
	balise_loc_time = (*time + 2) + balise_center_pass;
	PRINTF_BALISE_LOC("Balise Pass Time -> %fms\n", balise_loc_time);

	/* 5. ATP로 전송되는 발리스 중심점 위치 시간 */
	Balise_Time_Loc_u32 = (uint32_t)balise_loc_time;
	PRINTF_BALISE_LOC("ATP Balise Location Time -> %dms\n", Balise_Time_Loc_u32);

	/* 6. 중심점 통과 거리 시간 + 중심점 통과시간(/2) + 1ms 이동거리 + 2ms 이동거리 -> 보정 */
	balise_loc_distance = *time + (balise_center_pass * balise_1ms_movdis) + (balise_1ms_movdis * 2);
	PRINTF_BALISE_LOC("Balise Pass Distance -> %fms\n", balise_loc_distance);

	/* 7. ATP로 전송되는 발리스 중심점 위치 거리 */
	Balise_Distance_Loc_u32 = (uint32_t)balise_loc_distance;
	PRINTF_BALISE_LOC("ATP Balise Location Distance -> %dms\n\n", Balise_Distance_Loc_u32);
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : CAN_Data_Send_Proc
|  BRIEF      : CAN Data Create, BSP Send Function
|  PARAMETERS : *can_data
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void CAN_Data_Send_Proc(uint8_t *can_data, uint8_t can_ch)
{
	static uint8_t frame_send_time = 0;
	static uint8_t frame_send_count[TOTAL_FD_CAN_CH] = {0,};
	static uint8_t can_tx_check = CAN_TX_SUCCESS;
	static uint8_t atp2_tx_start[TOTAL_FD_CAN_CH] = {0,}; /* ATP2로 보내기 위한 변수 설정 */
	void *send_src;
	
	/* CAN TX 해당 Frame 데이터 전송을 위한 데이터 생성 */
	frame_send_time = (uint8_t)(sizeof(typeCAN_BTM_TO_ATP) / (unsigned int)8);

	if(frame_send_count[can_ch] == 0)
	{
		if(atp2_tx_start[can_ch] == 0)
		{
			BTM_TO_ATP_Setting_Proc(can_data, can_ch);
		}
		send_src = btm_to_atp_send_soc;
	}
	else
	{
		send_src = (uint8_t *)&BTM_to_ATP1_Buf + (frame_send_count[can_ch] * (uint8_t)8);
	}
	/* CAN ID Setting */
	Can_Id_Setting_Proc(can_ch, atp2_tx_start);

	/* BSP CAN Send */
	can_tx_check = BSP_CAN_send(can_sid[can_ch], send_src, FDCAN_DLC_BYTES_8, can_ch);

	if(can_tx_check == CAN_TX_SUCCESS)
	{
		/* CAN TX 전송 성공 시, 다음 패킷 count로 이동 */
		frame_send_count[can_ch]++;
	}
	else	/* CAN_TX Fail */
	{
		/* 전송 실패 시,  다음 CAN TX 이벤트 수신 때 까지 대기 상태로 변경 */
		CAN_Tx_Fault_Check(can_tx_check, can_ch, &frame_send_count[can_ch]);
		PRINTF_CAN_DBG("[CAN_TX CH %d] TX Fail\r\n", can_ch+1);
	}
	
	/* CAN_Send data Frame ok.. */
	if(frame_send_count[can_ch] == frame_send_time)
	{
		frame_send_count[can_ch] = 0;
		/* CAN CH1이 모든 데이터 송신 완료 했을 때 */
		if(can_ch == FD_CAN_CH1)
		{
#if 1
			/* Balise 수신 데이터 전송 시 버퍼 위치 Setting(ATP로부터 ACK 올때만..) */
			if(Balise_100ms_Ch1_Send == 1U)
			{
				memset(&Balise_Can1_buf[Balise_Buf_flag][0], 0, 256U);
				Balise_Buffer_Loc_Set(&Balise_Buf_flag, &Balise_Buf_init);
			}
			else
			{
				/* 전송 완료 후 Ack 없을 시 카운트 추가해서 같은 데이터 보낼수 있도록.. */
			}
#else
			if(atp2_tx_start[FD_CAN_CH1] == 0)
			{
				atp2_tx_start[FD_CAN_CH1] = 1;
			}
			else
			{
				atp2_tx_start[FD_CAN_CH1] = 0;
				Can1_Startflag = 0U;	/* CAN_CH1 Start Flag Clear.. */
			}
#endif			
			Can1_Startflag = 0U;	/* CAN_CH1 Start Flag Clear.. */
			I2C_LED_ON_OFF_Timer(I2C_LOC1, I2C_CANFD1_TX, 30);
		}
		/* CAN CH2이 모든 데이터 송신 완료 했을 때 */
		else if(can_ch == FD_CAN_CH2)
		{
#if 1
			Can2_Startflag = 0U;	/* CAN_CH2 Start Flag Clear.. */
#else
			if(atp2_tx_start[FD_CAN_CH2] == 0)
			{
				atp2_tx_start[FD_CAN_CH2] = 1;
			}
			else
			{
				atp2_tx_start[FD_CAN_CH2] = 0;
				Can2_Startflag = 0U;	/* CAN_CH2 Start Flag Clear.. */
			}
#endif			
			I2C_LED_ON_OFF_Timer(I2C_LOC1, I2C_CANFD2_TX, 30);

			/* CAN CH1, CH2 Tx 전송 완료 후 로그저장 이벤트 Set */
//			osEventFlagsSet(log_evtHandle, TOTAL_LOG_EVT);
		}

		/* Data Debugging */
//		PRINTF_CAN_DBG("[CAN CH %d] Tx Success\r\n", can_ch + 1);
		PRINTF_CAN_TX("%d\n", HAL_GetTick());
		HEXA_VIEW_CAN_TX((uint8_t *)&BTM_to_ATP1_Buf, sizeof(typeCAN_BTM_TO_ATP), 8);
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : BTM_TO_ATP_Setting_Proc
|  BRIEF      : BTM to ATP CAN Tx Data Setting Function
|  PARAMETERS : *com_setting, can_ch
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void BTM_TO_ATP_Setting_Proc(uint8_t *com_setting, uint8_t can_ch)
{
	static uint8_t btm_atp_wd_cnt[TOTAL_FD_CAN_CH] = {0,};
	uint8_t idx = 0;
	uint8_t offset_flag = 0U;

	BTM_SPI_Packet* setting_data = (BTM_SPI_Packet *)com_setting;

	
	/* update packet  Create*/
	btm_to_atp_send_soc = &BTM_to_ATP1_Buf;
	
	/* ATC_COM_TO_ATC_COM TX Sequence Number */
	btm_atp_wd_cnt[can_ch]++;
	btm_atp_wd_cnt[can_ch] %= CAN_SEQ_NUM;
	BTM_to_ATP1_Buf.frame1.seq_num = btm_atp_wd_cnt[can_ch];

	/* Frame 1 Data */
	CAN_Frame1_Data_Create(setting_data);

	for(idx = 0U; idx < (BTM_TO_ATP_TOTAL_PACKET - 3U); idx++)
	{
		memcpy(BTM_to_ATP1_Buf.frame_data[idx].data, &setting_data->balise_data[offset_flag + 5], 8);

		offset_flag = (offset_flag + 8U);
	}
	BTM_to_ATP1_Buf.frame_balise.data[0] = setting_data->balise_data[101];
	BTM_to_ATP1_Buf.frame_balise.data[1] = setting_data->balise_data[102];
	BTM_to_ATP1_Buf.frame_balise.data[2] = setting_data->balise_data[103];

	Balise_dis_time_Info_Update();
	
	/* CRC32 Cal */
	BTM_to_ATP1_Buf.frame_last.crc32val = CalculateCRC32((uint8_t *)btm_to_atp_send_soc, sizeof(typeCAN_BTM_TO_ATP) - (uint32_t)5);
	BTM_to_ATP1_Buf.frame_last.recv_level = setting_data->rcv_lev;
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : CAN_Frame1_Data_Create
|  BRIEF      : Can Frame Data Create Function
|  PARAMETERS : *setting_data
|  RETURNS    : None
+----------------------------------------------------------------------------*/
static void CAN_Frame1_Data_Create(BTM_SPI_Packet* setting_data)
{
	uint8_t idx = 0;

	/* Telegram Data LONG -> 0x01, SHORT -> 0x02, ND -> 0x10 */
	BTM_to_ATP1_Buf.frame1.telegram    = setting_data->telegram;
	BTM_to_ATP1_Buf.frame1.status_info = setting_data->status_info;
	for(idx = 0; idx < 5; idx++)
	{
		BTM_to_ATP1_Buf.frame1.data[idx] = setting_data->balise_data[idx];
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Balise_dis_time_info_update
|  BRIEF      : ATC Can Tx Balise Info Update
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Balise_dis_time_Info_Update(void)
{
	/* 발리스 데이터가 LONG or SHORT일 경우 발리스 위치정보 갱신 */
	if((BTM_to_ATP1_Buf.frame1.telegram == TELEGRAM_LONG) || (BTM_to_ATP1_Buf.frame1.telegram == TELEGRAM_SHORT))
	{
		/* Balise Time Locatin Data Setting */
		BTM_to_ATP1_Buf.frame_balise.balise_time_loc = Balise_Time_Loc_u32;
		/* Balise Distance Location Data Setting */
		BTM_to_ATP1_Buf.frame_balise.balise_dis_loc_1 = (uint8_t)(Balise_Distance_Loc_u32 & 0xFF);
		BTM_to_ATP1_Buf.frame_last.balise_dis_loc_2[0] = (uint8_t)((Balise_Distance_Loc_u32 & 0xFF00) >> 8);
		BTM_to_ATP1_Buf.frame_last.balise_dis_loc_2[1] = (uint8_t)((Balise_Distance_Loc_u32 & 0xFF0000) >> 16);
		BTM_to_ATP1_Buf.frame_last.balise_dis_loc_2[2] = (uint8_t)((Balise_Distance_Loc_u32 & 0xFF000000) >> 24);	
	}
	else
	{
		BTM_to_ATP1_Buf.frame_balise.balise_time_loc   = 0;
		BTM_to_ATP1_Buf.frame_balise.balise_dis_loc_1  = 0;
		BTM_to_ATP1_Buf.frame_last.balise_dis_loc_2[0] = 0;
		BTM_to_ATP1_Buf.frame_last.balise_dis_loc_2[1] = 0;
		BTM_to_ATP1_Buf.frame_last.balise_dis_loc_2[2] = 0;
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Can_Id_Setting_Proc
|  BRIEF      : Can_Id Setting Function
|  PARAMETERS : can_ch, id_idx[]
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Can_Id_Setting_Proc(uint8_t can_ch, uint8_t id_idx[])
{
	if(g_board_master_id == 0)	/* COM#1 일때 */
	{
		BTM1_ATP_Id_Set(can_ch, id_idx);
	}
	else /* COM#2 일때 */
	{
		BTM2_ATP_Id_Set(can_ch, id_idx);
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : BTM1_ATP_Id_Set
|  BRIEF      : BTM1 -> ATP Id Setting Function
|  PARAMETERS : can_ch, id_idx[]
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void BTM1_ATP_Id_Set(uint8_t can_ch, uint8_t id_idx[])
{
	/* ID Index가 0일때.. */
	if(id_idx[can_ch] == 0)
	{
		/* 마지막 Farme 전송 시, 초기 Frame값 Setting */
		if(can_sid[can_ch] == BTM1_TO_ATP1_F15)
		{
			can_sid[can_ch] = BTM1_TO_ATP1_F1;
		}
		else
		{
			can_sid[can_ch] = BTM1_TO_ATP1_F1  + can_sid_idx[can_ch];
		}
	}
	else
	{
		if(can_sid[can_ch] == BTM1_TO_ATP2_F15)
		{
			can_sid[can_ch] = BTM1_TO_ATP2_F1;
		}
		else
		{
			can_sid[can_ch] = BTM1_TO_ATP2_F1  + can_sid_idx[can_ch];
		}
	}
	/* CAN ID Index Increase */
	can_sid_idx[can_ch]++;
	if((can_sid_idx[can_ch] %= BTM_TO_ATP_TOTAL_PACKET) == BTM_TO_ATP_TOTAL_PACKET)
	{
		can_sid_idx[can_ch] = 0;
	}
//	PRINTF_CAN_DBG("CAN Send ID -> %d\n", can_sid[can_ch]);
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : BTM2_ATP_Id_Set
|  BRIEF      : BTM2 -> ATP Id Setting Function
|  PARAMETERS : can_ch, id_idx[]
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void BTM2_ATP_Id_Set(uint8_t can_ch, uint8_t id_idx[])
{
	if(id_idx[can_ch] == 0)
	{
		/* 마지막 Farme 전송 시, 초기 Frame값 Setting */
		if(can_sid[can_ch] == BTM2_TO_ATP1_F15)
		{
			can_sid[can_ch] = BTM2_TO_ATP1_F1;
		}
		else
		{
			can_sid[can_ch] = BTM2_TO_ATP1_F1  + can_sid_idx[can_ch];
		}
	}
	else
	{
		if(can_sid[can_ch] == BTM2_TO_ATP2_F15)
		{
			can_sid[can_ch] = BTM2_TO_ATP2_F1;
		}
		else
		{
			can_sid[can_ch] = BTM2_TO_ATP2_F1  + can_sid_idx[can_ch];
		}
	}
	/* CAN ID Index Increase */
	can_sid_idx[can_ch]++;
	if((can_sid_idx[can_ch] %= BTM_TO_ATP_TOTAL_PACKET) == BTM_TO_ATP_TOTAL_PACKET)
	{
		can_sid_idx[can_ch] = 0;
	}
	PRINTF_CAN_DBG("CAN Send ID -> %d\n", can_sid[can_ch]);
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : CAN_Tx_Fault_Check
|  BRIEF      : CAN Tx Fault Check Function
|  PARAMETERS : check, can_ch, *send_cnt
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void CAN_Tx_Fault_Check(uint8_t check, uint8_t can_ch, uint8_t* send_cnt)
{
	static uint8_t can_fault_chk[TOTAL_FD_CAN_CH] = {0,};
	uint8_t can_fault = CAN_TX_SUCCESS;
	
	if(check == CAN_TX_FAIL)
	{
		if(can_fault_chk[can_ch] < 3)
		{	
			can_fault_chk[can_ch]++;
			
		}
		/* TX Fault가 4회 이상일 경우 CAN TX 대기상태로 변경 */
		else
		{
			/* CAN TX CH1 Error */
			if(can_ch == FD_CAN_CH1)
			{	
				Can1_Startflag = 0U;
				can_sid[can_ch] = 0x100;
			}			
			/* CAN TX CH2 Error */
			else if(can_ch == FD_CAN_CH2)
			{
				Can2_Startflag = 0U;
				can_sid[can_ch] = 0x100;
			}
			can_sid_idx[can_ch] = 0;
			*send_cnt = 0;
			
			can_fault_chk[can_ch] = 0;
			can_fault = CAN_TX_FAIL;
			mprintf("CAN TX CH %d Fault\r\n", can_ch + 1);
		}
	}
	/* CAN TX 정상일 경우 */
	else
	{
		can_fault_chk[can_ch] = 0;
	}	
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : ATP1_CAN_Rx_Buf_Proc
|  BRIEF      : ATP1 CAN_RX Buffer Control Function
|  PARAMETERS : *pVal, can_id
|  RETURNS    : None
+----------------------------------------------------------------------------*/
uint8_t ATP1_CAN_Rx_Buf_Proc(uint8_t* pVal, uint32_t can_id)
{
	uint8_t rx_complete = 0;
	static uint8_t can1_id_step = 0;
	
	switch(can_id)
	{
		case ATP1_TO_BTM1_F1  :
								if(can1_id_step == 0)
								{
									memcpy(atp1_to_btm_data.rxmsg[atp1_to_btm_data.head].data, pVal, 8);
									atp1_to_btm_data.head++;
									can1_id_step = 1;
								}
								break;
		case ATP1_TO_BTM1_F2  :
								if(can1_id_step == 1)
								{
									memcpy(atp1_to_btm_data.rxmsg[atp1_to_btm_data.head].data, pVal, 8);
									atp1_to_btm_data.head++;
									can1_id_step = 2;
								}
								break;
		case ATP1_TO_BTM1_F3  :
								if(can1_id_step == 2)
								{
									memcpy(atp1_to_btm_data.rxmsg[atp1_to_btm_data.head].data, pVal, 8);
									atp1_to_btm_data.head++;
									/* Can Frame Buffer End -> Head Value Clear */
									if(atp1_to_btm_data.head == ATP_TO_BTM_TOTAL_PACKET)
									{
										atp1_to_btm_data.head = CAN_RX_START_FRAME; /* CAN_DATA Head Init */
										rx_complete = CAN_RX_COMPLETE;	/* CAN_RX Device Select */
//										PRINTF_CAN_DBG("[CAN1_RX] ATP to BTM Rx Complete\r\n"); 			
									}
									can1_id_step = 0;
								}
								break;

		default				  :
								break;
	}
	return rx_complete;
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : ATP2_CAN_Rx_Buf_Proc
|  BRIEF      : ATP2 CAN_RX Buffer Control Function
|  PARAMETERS : *pVal, can_id
|  RETURNS    : None
+----------------------------------------------------------------------------*/
uint8_t ATP2_CAN_Rx_Buf_Proc(uint8_t* pVal, uint32_t can_id)
{
	uint8_t rx_complete = 0;
	static uint8_t can2_id_step = 0;
	
	switch(can_id)
	{
		case ATP2_TO_BTM1_F1  :	
								if(can2_id_step == 0)
								{
									memcpy(atp2_to_btm_data.rxmsg[atp2_to_btm_data.head].data, pVal, 8);
									atp2_to_btm_data.head++;
									can2_id_step = 1;
								}
								break;
		case ATP2_TO_BTM1_F2  :
								if(can2_id_step == 1)
								{
									memcpy(atp2_to_btm_data.rxmsg[atp2_to_btm_data.head].data, pVal, 8);
									atp2_to_btm_data.head++;
									/* Can Frame Buffer End -> Head Value Clear */
									if(atp2_to_btm_data.head == ATP_TO_BTM_TOTAL_PACKET)
									{
										atp2_to_btm_data.head = CAN_RX_START_FRAME;	/* CAN_DATA Head Init */
										rx_complete = CAN_RX_COMPLETE;	/* CAN_RX Device Select */
										PRINTF_CAN_DBG("[CAN2_RX] ATP to BTM Rx Complete\r\n");	
									}
									can2_id_step = 0;
								}
								break;

		default				  :
								break;
	}
	return rx_complete;
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : CAN_DATA_Copy
|  BRIEF      : CAN Rx Data Copy
|  PARAMETERS : can_ch
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void CAN_DATA_Copy(uint8_t can_ch)
{
	uint8_t   rx_idx = 0;		/* CAN_RX Packet For index */
	uint8_t   offset = 0x00;
	uint8_t   offset_pos = 0;
	uint8_t	  can_copy_buf[256] = {0,};
	
	memset(&atp1_to_btm_Ctl_buf, 0, 256); /* CAN_RX Buffer 0 Setting */
	/* CAN Frame Memory Copy.. */
	for(rx_idx = CAN_RX_START_FRAME; rx_idx< CAN_RX_ATP_BTPM_END_FRAME; rx_idx++)
	{
		offset_pos = (offset * 8U);
		if(can_ch == FD_CAN_CH1)
		{
			memcpy(&atp1_to_btm_Ctl_buf[offset_pos], atp1_to_btm_data.rxmsg[rx_idx].data, 8);
		}
		else if(can_ch == FD_CAN_CH2)
		{
			memcpy(&atp2_to_btm_Ctl_buf[offset_pos], atp2_to_btm_data.rxmsg[rx_idx].data, 8);

		}
		offset++;
	}	
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : CAN_PktVerify
|  BRIEF      : CAN_RX Packet Verity Function
|  PARAMETERS : verify_data
|  RETURNS    : pkt_result(0 : Verify Fail, 1: Verify Success)
+----------------------------------------------------------------------------*/
uint8_t CAN_PktVerify(uint8_t *verify_data)
{
	uint8_t	  pkt_result  = CAN_PKT_SUCCESS;
	static uint8_t   verify_seq[TOTAL_FD_CAN_CH] = {0,};
	uint32_t  calc_crc = 0;
	uint32_t  rcv_crc = 0;
	// CRC Packet Verify Logic
#if 0	
	/* CRC Check */
	memcpy(&rcv_crc, (verify_data + 12), 4U);
	calc_crc =  CalculateCRC32(verify_data, 12U);

	if(rcv_crc != calc_crc)
	{
		mprintf("CRC Mismatch rcv -> 0x%08x calc -> 0x%08x\n", rcv_crc, calc_crc);		
		pkt_result = CAN_PKT_FAIL;
	}
#endif
	return pkt_result;
}
/********** CAN Ring Buffer Logic *************/
/*---------------------------------------------------------------------------
|  FUNCTIONS  : CAN_RX_Full
|  BRIEF      : Checks if the receive buffer is full
|  PARAMETERS : can    : CAN Channel
|				id	   : CAN ID
|				rxdata : Pointer to received CAN Rx message structure
|  RETURNS    : 0: Not full, 1: Full
+----------------------------------------------------------------------------*/   
uint8_t CAN_RX_Full(uint8_t can)
{	
	CAN_RX_BUFFER *queue;
	
	uint8_t full = 0;

	/* CAN Channel Select */
	if(can == (uint8_t)FD_CAN_CH1)
	{
		queue = &CAN1_Rx_Buffer;
	}
	if(can == (uint8_t)FD_CAN_CH2)
	{
		queue = &CAN2_Rx_Buffer;
	}
	else
	{
		queue = &CAN3_Rx_Buffer;
	}

	/* RX Queue Buffer Full Check */
	if (CAN_RX_Next((queue->tail)) == queue->head)
	{
		full = 1;
	}

	return full;
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : CAN_RX_Save
|  BRIEF      : Saves received CAN data in the receive buffer
|  PARAMETERS : can    : CAN Channel
|				id	   : CAN ID
|				rxdata : Pointer to received CAN Rx message structure
|  RETURNS    : None
+----------------------------------------------------------------------------*/  
void CAN_RX_Save(uint8_t can, uint32_t id, uint8_t* rxdata)
{

	CAN_RX_BUFFER *queue;

	/* CAN Channel Select */
	if(can == (uint8_t)FD_CAN_CH1)
	{
		queue = &CAN1_Rx_Buffer;
	}
	if(can == (uint8_t)FD_CAN_CH2)
	{
		queue = &CAN2_Rx_Buffer;
	}
	else
	{
		queue = &CAN3_Rx_Buffer;
	}
		
	/* RX Queue Buffer Full Check */
	if (CAN_RX_Full(can) != 1U)
	{
		queue->rxmsg[queue->tail].id = id; /* Save CAN ID */
		memcpy(&(queue->rxmsg[queue->tail].data), rxdata, CAN_DATA_SIZE); /* Save CAN data 8Byte */
		queue->tail = (uint16_t)CAN_RX_Next((queue->tail));
	}
	else
	{
		/* RX Queue Buffer Full Debug Message Display */
		mprintf("[CAN_RX] FULL\r\n");
	}
	
	return;
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : CAN_RX_Load
|  BRIEF      : Loads CAN data from the receive buffer
|  PARAMETERS : can    : CAN Channel
|				id	   : CAN ID
|				rxdata : Pointer to received CAN Rx message structure
|  RETURNS    : None
+----------------------------------------------------------------------------*/   
void CAN_RX_Load(uint8_t can, uint32_t* id, uint8_t* rxdata)
{
	CAN_RX_BUFFER *queue;

	/* CAN Channel Select */
	if(can == (uint8_t)FD_CAN_CH1)
	{
		queue = &CAN1_Rx_Buffer;
	}
	if(can == (uint8_t)FD_CAN_CH2)
	{
		queue = &CAN2_Rx_Buffer;
	}
	else
	{
		queue = &CAN3_Rx_Buffer;
	}

	/* RX Queue Buffer Empty Check */
	if (CAN_RX_Empty(can) != 1U)
	{
		*id = queue->rxmsg[queue->head].id; /* Load CAN ID */
		memcpy(rxdata, &(queue->rxmsg[queue->head].data), CAN_DATA_SIZE); /* Load data CAN 8Byte */
		queue->head = (uint16_t)CAN_RX_Next((queue->head));
	}
	else
	{
		/* RX Queue Buffer Empty Debug Message Display */
		mprintf("CAN RX EMPTY\r\n");
	}

	return;
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : CAN_RX_Empty
|  BRIEF      : CAN_RX Empty Check Function
|  PARAMETERS : can 	:CAN Channel
|  RETURNS    : 0 -> Not Empty,	1 -> Empty
+----------------------------------------------------------------------------*/     
uint8_t CAN_RX_Empty(uint8_t can)
{
	CAN_RX_BUFFER *queue;
	uint8_t empty = 0;

	/* CAN Channel Select */
	if(can == (uint8_t)FD_CAN_CH1)
	{
		queue = &CAN1_Rx_Buffer;
	}
	if(can == (uint8_t)FD_CAN_CH2)
	{
		queue = &CAN2_Rx_Buffer;
	}
	else
	{
		queue = &CAN3_Rx_Buffer;
	}

	/* RX Queue Buffer Empty Check */
	if (queue->tail == queue->head)
	{
		empty = 1;
	}

	return empty;
}
/************************************************ APP CAN Logic End ***********************************************/


