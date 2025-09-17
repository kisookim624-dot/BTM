/**
  ******************************************************************************
  * @file    App_Rtx.c 
  * @author  Ki Soo, Kim
  * @email	 kskim@csin.kr
  * @version V0.1
  * @date    9-Sep-2025
  * @brief   RTX App Init
  ******************************************************************************
  * @attention
  *		V0.1		initial version
  *
  ******************************************************************************
  */
/************************************************ Include Start ***********************************************/
#include "main.h"
#include "APP_Rtx.h"
#include "APP_Dbg.h"
#include "APP_Gpio.h"
#include "APP_Usart.h"
#include "APP_I2c.h"
#include "APP_Can.h"
#include "APP_Spi.h"
#include "APP_Ethernet.h"
#include "APP_EMMC.h"
/************************************************ Include End ***********************************************/
/************************************************ Variable Start ***********************************************/
/* Task Create */
static osThreadId_t Dbg_tsk_id;
const osThreadAttr_t Dbg_tsk_attr = {
	.name = "DBG",
	.attr_bits = osThreadDetached,
	.priority = osPriorityNormal,
	.stack_size = 1024,
};

static osThreadId_t Rs232_tsk_id;
const osThreadAttr_t Rs232_tsk_attr = {
	.name = "RS232",
	.attr_bits = osThreadDetached,
	.priority = osPriorityNormal,
	.stack_size = 1024,
};
static osThreadId_t Dec_Rs422_tsk_id;
const osThreadAttr_t Dec_Rs422_tsk_attr = {
	.name = "DEC_RS422",
	.attr_bits = osThreadDetached,
	.priority = osPriorityNormal,
	.stack_size = 1024,
};
#if 0
static osThreadId_t Spare_Rs422_tsk_id;
const osThreadAttr_t Spare_Rs422_tsk_attr = {
	.name = "SPARE_RS422",
	.attr_bits = osThreadDetached,
	.priority = osPriorityNormal,
	.stack_size = 1024,
};
#endif

static osThreadId_t Can1tx_tsk_id;
const osThreadAttr_t Can1tx_tsk_attr = {
	.name = "CAN1TX",
	.attr_bits = osThreadJoinable,
	.priority = osPriorityRealtime,
	.stack_size = 1024,
};
static osThreadId_t Can2tx_tsk_id;
const osThreadAttr_t Can2tx_tsk_attr = {
	.name = "CAN2TX",
	.attr_bits = osThreadJoinable,
	.priority = osPriorityRealtime,
	.stack_size = 1024,
};
static osThreadId_t Can1rx_tsk_id;
const osThreadAttr_t Can1rx_tsk_attr = {
	.name = "CAN1RX",
	.attr_bits = osThreadJoinable,
	.priority = osPriorityRealtime,
	.stack_size = 1024,
};
static osThreadId_t Can2rx_tsk_id;
const osThreadAttr_t Can2rx_tsk_attr = {
	.name = "CAN2RX",
	.attr_bits = osThreadJoinable,
	.priority = osPriorityRealtime,
	.stack_size = 1024,
};
#if 0
static osThreadId_t Spi1_tsk_id;
const osThreadAttr_t Spi1_tsk_attr = {
	.name = "SPI1",
	.attr_bits = osThreadJoinable,
	.priority = osPriorityRealtime,
	.stack_size = 1024,
};
#endif
static osThreadId_t Spi2_tsk_id;
const osThreadAttr_t Spi2_tsk_attr = {
	.name = "SPI2",
	.attr_bits = osThreadJoinable,
	.priority = osPriorityRealtime,
	.stack_size = 2048,
};
static osThreadId_t Spi4_tsk_id;
const osThreadAttr_t Spi4_tsk_attr = {
	.name = "SPI4",
	.attr_bits = osThreadJoinable,
	.priority = osPriorityRealtime,
	.stack_size = 2048,
};

#if 0
static osThreadId_t Can3_tsk_id;
const osThreadAttr_t Can3_tsk_attr = {
	.name = "CAN3",
	.attr_bits = osThreadJoinable,
	.priority = osPriorityRealtime,
	.stack_size = 1024,
};
#endif
static osThreadId_t ethernet_rx_tsk_id;
const osThreadAttr_t ethernet_rx_tsk_attr = {
	.name = "ETHERNETRX",
	.attr_bits = osThreadDetached,
	.priority = osPriorityNormal,
	.stack_size = 2048,
};
static osThreadId_t ethernet_tx_tsk_id;
const osThreadAttr_t ethernet_tx_tsk_attr = {
	.name = "ETHERNETTX",
	.attr_bits = osThreadDetached,
	.priority = osPriorityNormal,
	.stack_size = 2048,
};

static osThreadId_t log_tsk_id;
const osThreadAttr_t log_tsk_attr = {
	.name = "LOG",
	.attr_bits = osThreadDetached,
	.priority = osPriorityNormal,
	.stack_size = 2048,
};
static osThreadId_t I2c_tsk_id;
const osThreadAttr_t I2c_tsk_attr = {
	.name = "I2C",
	.attr_bits = osThreadJoinable,
	.priority = osPriorityNormal,
	.stack_size = 1024,
};

/* Timer Create */
/* Definitions for WDT_100ms_timer */
osTimerId_t WDT_100ms_timerHandle;
const osTimerAttr_t WDT_100ms_timer_attributes = {
  .name = "WDT_100ms_timer"
};
/* Definitions for WDT_100ms_timer */
osTimerId_t DBG_timerHandle;
const osTimerAttr_t DBG_timer_attributes = {
  .name = "DBG_timer"
};

/* Definitions for POWER_MON_100ms_timer */
osTimerId_t POWER_MON_timerHandle;
const osTimerAttr_t POWER_MON_timer_attributes = {
  .name = "POWER_MON_timer"
};

/* Definitions for BALISE_100ms_timer */
osTimerId_t BALISE_100ms_timerHandle;
const osTimerAttr_t BALISE_100ms_timer_attributes = {
  .name = "BALISE_100ms_timer"
};
/* Definitions for BALISE_1s_timer */
osTimerId_t BALISE_timerHandle;
const osTimerAttr_t BALISE_timer_attributes = {
  .name = "BALISE_timer"
};

/* Event create */
/* Definitions for dbg_evt */
osEventFlagsId_t dbg_evtHandle;
const osEventFlagsAttr_t dbg_evt_attributes = {
  .name = "dbg_evt"
};

/* Definitions for RS_422_evt */
osEventFlagsId_t rs422_evtHandle;
const osEventFlagsAttr_t rs422_evt_attributes = {
  .name = "rs422_evt"
};

/* Definitions for spi_evt */
osEventFlagsId_t spi_evtHandle;
const osEventFlagsAttr_t spi_evt_attributes = {
  .name = "spi_evt"
};

/* Definitions for log_evt */
osEventFlagsId_t log_evtHandle;
const osEventFlagsAttr_t log_evt_attributes = {
  .name = "log_evt"
};

osMessageQueueId_t can_MsgQueueHandle;
const osMessageQueueAttr_t can_MsgQueue_attributes = {
  .name = "can_MsgQueue"
};
osMessageQueueId_t can2_MsgQueueHandle;
const osMessageQueueAttr_t can2_MsgQueue_attributes = {
  .name = "can2_MsgQueue"
};

/* Definitions for dgns_MsgQueue */
osMessageQueueId_t dgns_MsgQueueHandle;
const osMessageQueueAttr_t dgns_MsgQueue_attributes = {
  .name = "dgns_MsgQueue"
};
/************************************************ Variable End ***********************************************/
/************************************************ Functions Start ***********************************************/
void WDT_100ms_Callback(void *argument);
void Event_OS_Start(void);
/************************************************ Functions Start ***********************************************/
/************************************************ APP RTX5 Logic Start ***********************************************/

/*---------------------------------------------------------------------------
|  FUNCTIONS  : RTX5_Init_Proc
|  BRIEF      : RTX5 OS Function Init
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void RTX5_Init_Proc(void)
{
	
	/****** Task Create ******/
	mprintf("\t- Task Create Start-\n");
	/* Debugging Task */
	Dbg_tsk_id = osThreadNew(DBG_Task, NULL, &Dbg_tsk_attr);
	
	if(Dbg_tsk_id == NULL)
	{
		/* Task Null... */
		if (osEventFlagsDelete(Dbg_tsk_id) != osOK)
		{
			/* Fail.. */
		}
		else
		{

		}
	}
	else
	{
		mprintf("\t[DBG_Task] Create Sucess!!\r\n");
	}
	/* RS-232 Task */
	Rs232_tsk_id = osThreadNew(RS232_Task, NULL, &Rs232_tsk_attr);
	
	if(Rs232_tsk_id == NULL)
	{
		/* Task Null... */
		if (osEventFlagsDelete(Rs232_tsk_id) != osOK)
		{
			/* Fail.. */
		}
		else
		{

		}
	}
	else
	{
		mprintf("\t[RS-232_Task] Create Sucess!!\r\n");
	}
	/* DEC RS-422 Task */
	Dec_Rs422_tsk_id = osThreadNew(DEC_RS422_Task, NULL, &Dec_Rs422_tsk_attr);
	
	if(Dec_Rs422_tsk_id == NULL)
	{
		/* Task Null... */
		if (osEventFlagsDelete(Dec_Rs422_tsk_id) != osOK)
		{
			/* Fail.. */
		}
		else
		{

		}
	}
	else
	{
		mprintf("\t[DEC_RS422_Task] Create Sucess!!\r\n");
	}
#if 0	
	/* SPARE RS-422 Task */
	Spare_Rs422_tsk_id = osThreadNew(SPARE_RS422_Task, NULL, &Spare_Rs422_tsk_attr);
	
	if(Spare_Rs422_tsk_id == NULL)
	{
		/* Task Null... */
		if (osEventFlagsDelete(Spare_Rs422_tsk_id) != osOK)
		{
			/* Fail.. */
		}
		else
		{

		}
	}
	else
	{
		mprintf("\t[SPARE_RS422_Task] Create Sucess!!\r\n");
	}
#endif	
	/* CAN CH1 TX Task */
	Can1tx_tsk_id = osThreadNew(COM_TO_ATP1_CANTX_Task, NULL, &Can1tx_tsk_attr);
	
	if(Can1tx_tsk_id == NULL)
	{
		/* Task Null... */
		if (osEventFlagsDelete(Can1tx_tsk_id) != osOK)
		{
			/* Fail.. */
		}
		else
		{

		}
	}
	else
	{
		mprintf("\t[COM_TO_ATP1_CAN1 TX Task] Create Sucess!!\r\n");
	}
	/* CAN CH2 TX Task */
	Can2tx_tsk_id = osThreadNew(COM_TO_ATP2_CANTX_Task, NULL, &Can2tx_tsk_attr);
	
	if(Can2tx_tsk_id == NULL)
	{
		/* Task Null... */
		if (osEventFlagsDelete(Can2tx_tsk_id) != osOK)
		{
			/* Fail.. */
		}
		else
		{

		}
	}
	else
	{
		mprintf("\t[COM_TO_ATP2_CAN2 TX Task] Create Sucess!!\r\n");
	}
	/* CAN CH1 RX Task */
	Can1rx_tsk_id = osThreadNew(ATP1_TO_COM_CANRX_Task, NULL, &Can1rx_tsk_attr);
	
	if(Can1rx_tsk_id == NULL)
	{
		/* Task Null... */
		if (osEventFlagsDelete(Can1rx_tsk_id) != osOK)
		{
			/* Fail.. */
		}
		else
		{

		}
	}
	else
	{
		mprintf("\t[COM_TO_ATP1_CAN1 RX Task] Create Sucess!!\r\n");
	}
	/* CAN CH2 RX Task */
	Can2rx_tsk_id = osThreadNew(ATP2_TO_COM_CANRX_Task, NULL, &Can2rx_tsk_attr);
	
	if(Can2rx_tsk_id == NULL)
	{
		/* Task Null... */
		if (osEventFlagsDelete(Can2rx_tsk_id) != osOK)
		{
			/* Fail.. */
		}
		else
		{

		}
	}
	else
	{
		mprintf("\t[COM_TO_ATP2_CAN2 RX Task] Create Sucess!!\r\n");
	}
	/* SPI CH1 Task */
	#if 0
	Spi1_tsk_id = osThreadNew(SPARE_SPI1_Task, NULL, &Spi1_tsk_attr);
	
	if(Spi1_tsk_id == NULL)
	{
		/* Task Null... */
		if (osEventFlagsDelete(Spi1_tsk_id) != osOK)
		{
			/* Fail.. */
		}
		else
		{

		}
	}
	else
	{
		mprintf("\t[SPI CH1 Task] Create Sucess!!\r\n");
	}
	#endif
	
	/* SPI CH2 Task */
	Spi2_tsk_id = osThreadNew(TRM_TO_COM_SPI2_Task, NULL, &Spi2_tsk_attr);
	
	if(Spi2_tsk_id == NULL)
	{
		/* Task Null... */
		if (osEventFlagsDelete(Spi2_tsk_id) != osOK)
		{
			/* Fail.. */
		}
		else
		{

		}
	}
	else
	{
		mprintf("\t[SPI CH2 Task] Create Sucess!!\r\n");
	}
#if 0	/* SPI CH2에서 비교에러만 Check하면 되기 떄문에 CH4 막음 */	
	/* SPI CH4 Task */
	Spi4_tsk_id = osThreadNew(TRM_TO_COM_SPI4_Task, NULL, &Spi4_tsk_attr);
	
	if(Spi4_tsk_id == NULL)
	{
		/* Task Null... */
		if (osEventFlagsDelete(Spi4_tsk_id) != osOK)
		{
			/* Fail.. */
		}
		else
		{

		}
	}
	else
	{
		mprintf("\t[SPI CH4 Task] Create Sucess!!\r\n");
	}

	/* CAN CH3 Task */
	Can3_tsk_id = osThreadNew(SPARE_CAN3_Task, NULL, &Can3_tsk_attr);
	
	if(Can3_tsk_id == NULL)
	{
		/* Task Null... */
		if (osEventFlagsDelete(Can3_tsk_id) != osOK)
		{
			/* Fail.. */
		}
		else
		{

		}
	}
	else
	{
		mprintf("\t[SPARE CAN3 Task] Create Sucess!!\r\n");
	}
#endif	
	/* Ethernet Rx Task */
	ethernet_rx_tsk_id = osThreadNew(PC_TO_COM_ETHERNET_TASK, NULL, &ethernet_rx_tsk_attr);
	
	if(ethernet_rx_tsk_id == NULL)
	{
		/* Task Null... */
		if (osEventFlagsDelete(ethernet_rx_tsk_id) != osOK)
		{
			/* Fail.. */
		}
		else
		{

		}
	}
	else
	{
		mprintf("\t[ETHERNET_RX_TASK] Create Sucess!!\r\n");
	}
	/* Ethernet Tx Task */
	ethernet_tx_tsk_id = osThreadNew(COM_TO_PC_ETHERNET_TASK, NULL, &ethernet_tx_tsk_attr);
	
	if(ethernet_tx_tsk_id == NULL)
	{
		/* Task Null... */
		if (osEventFlagsDelete(ethernet_tx_tsk_id) != osOK)
		{
			/* Fail.. */
		}
		else
		{

		}
	}
	else
	{
		mprintf("\t[ETHERNET_TX_TASK] Create Sucess!!\r\n");
	}
	/* LOG Task */
	log_tsk_id = osThreadNew(LOG_MANAGE_TASK, NULL, &log_tsk_attr);
	
	if(log_tsk_id == NULL)
	{
		/* Task Null... */
		if (osEventFlagsDelete(log_tsk_id) != osOK)
		{
			/* Fail.. */
		}
		else
		{

		}
	}
	else
	{
		mprintf("\t[LOG_TASK] Create Sucess!!\r\n");
	}
	
	/* I2C Task */
	I2c_tsk_id = osThreadNew(I2C_TASK, NULL, &I2c_tsk_attr);
	
	if(I2c_tsk_id == NULL)
	{
		/* Task Null... */
		if (osEventFlagsDelete(I2c_tsk_id) != osOK)
		{
			/* Fail.. */
		}
		else
		{

		}
	}
	else
	{
		mprintf("\t[I2C_TASK] Create Sucess!!\r\n");
	}

	mprintf("\t- Task Create End-\n");
	/* Event OS Start Function */
	Event_OS_Start();
	
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Timer_OS_Start
|  BRIEF      : Timer Start Function
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Timer_OS_Start(void)
{
	osStatus_t status;
	
	/* WDT Create */
	WDT_100ms_timerHandle = osTimerNew(WDT_100ms_Callback, osTimerPeriodic, NULL, &WDT_100ms_timer_attributes);

	/* start timers, add new ones, ... */
	status = osTimerStart(WDT_100ms_timerHandle, RTX_TIMER(100));
	if(status != osOK)
	{
		/* Timer Start Fail.. */
		mprintf("WDT Timer Create Fail\r\n");
	}
	
	/* DBG Create */
	DBG_timerHandle = osTimerNew(DEBUG_Callback, osTimerPeriodic, NULL, &DBG_timer_attributes);

	/* start timers, add new ones, ... */
	status = osTimerStart(DBG_timerHandle, RTX_TIMER(1));
	if(status != osOK)
	{
		/* Timer Start Fail.. */
		mprintf("DBG Timer Create Fail\r\n");
	}
	
	/* Power Mon Create */
	POWER_MON_timerHandle = osTimerNew(POWER_MON_100ms_Callback, osTimerPeriodic, NULL, &DBG_timer_attributes);

	/* start timers, add new ones, ... */
	status = osTimerStart(POWER_MON_timerHandle, RTX_TIMER(100));
	if(status != osOK)
	{
		/* Timer Start Fail.. */
		mprintf("POWER MON Timer Create Fail\r\n");
	}
	/* Balise Create */
	BALISE_timerHandle = osTimerNew(BALISE_Callback, osTimerPeriodic, NULL, &BALISE_timer_attributes);

	/* start timers, add new ones, ... */
	status = osTimerStart(BALISE_timerHandle, RTX_TIMER(100));
	if(status != osOK)
	{
		/* Timer Start Fail.. */
		mprintf("Balise 1sec Timer Create Fail\r\n");
	}

	
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Event_OS_Start
|  BRIEF      : Event Start Function
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Event_OS_Start(void)
{
	/* creation of dbg_evt */
	dbg_evtHandle = osEventFlagsNew(&dbg_evt_attributes);

	/* creation of rs422_evt */
	rs422_evtHandle = osEventFlagsNew(&rs422_evt_attributes);
	
	/* creation of spi_evt */
	spi_evtHandle = osEventFlagsNew(&spi_evt_attributes);
	
	/* creation of log_evt */
	log_evtHandle = osEventFlagsNew(&log_evt_attributes);
	
	/* creation of can Msg Queue */
	can_MsgQueueHandle = osMessageQueueNew (4, 256, &can_MsgQueue_attributes);
	
	can2_MsgQueueHandle = osMessageQueueNew (4, 256, &can2_MsgQueue_attributes);

	dgns_MsgQueueHandle = osMessageQueueNew (4, 256, &dgns_MsgQueue_attributes);
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : WDT_100ms_Callback
|  BRIEF      : Watch Dog Callback Function
|  PARAMETERS : *argument
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void WDT_100ms_Callback(void *argument)
{
  /* CPU_RUN LED, WDI GPIO Toggle */
  HAL_GPIO_TogglePin(CPU_RUN_LED_PORT, CPU_RUN_LED_PIN);
  HAL_GPIO_TogglePin(WDI_PORT, WDI_PIN);
}
/************************************************ APP RTX5 Logic End ***********************************************/
/************************************************ APP RTX Command Start ***********************************************/
/*---------------------------------------------------------------------------
|  FUNCTIONS  : UsrCmd_TASK_Stack_Mon
|  BRIEF      : Task Stack Monitering Function
|  PARAMETERS : *Printf, format[], szArg
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void UsrCmd_TASK_Stack_Mon(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg)
{
	Printf("\r\n*********** Task Stack Size Information START ***********\r\n");
	
	Printf("[Debug]Remaining stack space : %d\r\n"			, osThreadGetStackSpace(Dbg_tsk_id));
	Printf("[Rs-232]Remaining stack space : %d\r\n"			, osThreadGetStackSpace(Rs232_tsk_id));
	Printf("[DEC RS-422]Remaining stack space : %d\r\n"		, osThreadGetStackSpace(Dec_Rs422_tsk_id));
	Printf("[CAN TX_CH1]Remaining stack space : %d\r\n"		, osThreadGetStackSpace(Can1tx_tsk_id));
	Printf("[CAN TX_CH2]Remaining stack space : %d\r\n"		, osThreadGetStackSpace(Can2tx_tsk_id));
	Printf("[CAN RX_CH1]Remaining stack space : %d\r\n"		, osThreadGetStackSpace(Can1rx_tsk_id));
	Printf("[CAN RX_CH2]Remaining stack space : %d\r\n"		, osThreadGetStackSpace(Can2rx_tsk_id));
	Printf("[SPI CH2]Remaining stack space : %d\r\n"		, osThreadGetStackSpace(Spi2_tsk_id));
	//Printf("[SPI CH4]Remaining stack space : %d\r\n"		, osThreadGetStackSpace(Spi4_tsk_id));
	Printf("[I2C]Remaining stack space : %d\r\n"			, osThreadGetStackSpace(I2c_tsk_id));

	Printf("\r\n*********** Task Stack Size Information END ***********\r\n");
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : UsrCmd_TASK_Status_Mon
|  BRIEF      : Task Status Function
|  PARAMETERS : *Printf, format[], szArg
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void UsrCmd_TASK_Status_Mon(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg)
{
	Printf("\r\n*********** Task Status Information START ***********\r\n");
	
	Printf("[Debug]Remaining Status : %d\r\n"			, osThreadGetState(Dbg_tsk_id));
	Printf("[Rs-232]Remaining Status  : %d\r\n"			, osThreadGetState(Rs232_tsk_id));
	Printf("[DEC RS-422]Remaining Status  : %d\r\n"		, osThreadGetState(Dec_Rs422_tsk_id));
	Printf("[CAN TX_CH1]Remaining Status  : %d\r\n"		, osThreadGetState(Can1tx_tsk_id));
	Printf("[CAN TX_CH2]Remaining Status  : %d\r\n"		, osThreadGetState(Can2tx_tsk_id));
	Printf("[CAN RX_CH1]Remaining Status  : %d\r\n"		, osThreadGetState(Can1rx_tsk_id));
	Printf("[CAN RX_CH2]Remaining Status  : %d\r\n"		, osThreadGetState(Can2rx_tsk_id));
	Printf("[SPI CH2]Remaining Status  : %d\r\n"		, osThreadGetState(Spi2_tsk_id));
	Printf("[SPI CH4]Remaining Status  : %d\r\n"		, osThreadGetState(Spi4_tsk_id));
	Printf("[I2C]Remaining Status : %d\r\n"				, osThreadGetState(I2c_tsk_id));

	Printf("\r\n*********** Task Status Size Information END ***********\r\n");

}
/*---------------------------------------------------------------------------
|  FUNCTIONS     : TaskCmd_Help
|  BRIEF         : 
|  PARAMETERS    : None
|  RETURNS       : None
+----------------------------------------------------------------------------*/
void TaskCmd_Help(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg)
{
	Printf("\r\n*********** Task Help Information START haha ***********");
	
	Printf("\n--Test Command List :\n");	
	Printf("1) STATCK\r\n");
	Printf("2) STATUS\r\n");

	Printf("*********** Test Help Information END haha ***********\r\n");
}
/************************************************ APP RTX Command End ***********************************************/

