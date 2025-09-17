/************************************************ Include Start ***********************************************/
#include "main.h"
#include "rbuff.h"
#include "msg.h"
#include "APP_Rtx.h"
#include "APP_Usart.h"
#include "APP_Can.h"
#include "APP_Ethernet.h"
/************************************************ Variable Start ***********************************************/
/************************************************ Functions Start ***********************************************/
/************************************************ Message Queue Logic Start ***********************************************/
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Dec_Rs422_Tx_Msg_Put
|  BRIEF      : Packets received through RS-422 communication
|  PARAMETERS : RS-422 data
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Dec_Rs422_Tx_Msg_Put(uint8_t *msg_data)
{
	rbuf_put(&dec_rs422_rbuf, msg_data, DEC_RS422_TX_SIZE);
	//osMessageQueuePut(spi_ethMsgQueueHandle, msg_data, 0U, 0U);
	osEventFlagsSet(rs422_evtHandle, RS422_DEC_TX_TSK_ON);
	//osThreadYield();
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Spare_Rs422_Rx_Msg_Put
|  BRIEF      : Packets received through RS-422 communication
|               are delivered to the SPI buffer.
|  PARAMETERS : RS-422 data
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Spare_Rs422_Rx_Msg_Put(uint8_t *msg_data)
{
	rbuf_put(&spare_rs422_rbuf, msg_data, SPARE_RS422_RX_SIZE);
	//osMessageQueuePut(spi_ethMsgQueueHandle, msg_data, 0U, 0U);
	osEventFlagsSet(rs422_evtHandle, RS422_SPARE_RX_TSK_ON);
	//osThreadYield();
}

/*---------------------------------------------------------------------------
|  FUNCTIONS  : Spi_To_Can_MSG_Put
|  BRIEF      : Packets received through SPI communication
|               are delivered to the CAN buffer.
|  PARAMETERS : SPI data
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Spi_To_Can_MSG_Put(uint8_t *msg_data)
{
	osMessageQueuePut(can_MsgQueueHandle, msg_data, 0U, 0U);
	//osThreadYield();
}

/*---------------------------------------------------------------------------
|  FUNCTIONS  : Spi_To_Can2_MSG_Put
|  BRIEF      : Packets received through SPI communication
|               are delivered to the CAN buffer.
|  PARAMETERS : SPI data
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Spi_To_Can2_MSG_Put(uint8_t *msg_data)
{
	osMessageQueuePut(can2_MsgQueueHandle, msg_data, 0U, 0U);
	//osThreadYield();
}

/*---------------------------------------------------------------------------
|  FUNCTIONS  : PC_To_COM_MSG_Put
|  BRIEF      : Packets received through PC communication
|               are delivered to the COM buffer.
|  PARAMETERS : PC Data
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void PC_To_COM_MSG_Put(uint8_t *msg_data)
{
	osMessageQueuePut(dgns_MsgQueueHandle, msg_data, 0U, sizeof(PC_Request_Data));
	//osThreadYield();
}

