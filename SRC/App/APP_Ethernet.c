/**
  ******************************************************************************
  * @file    APP_Ethernet.c 
  * @author  Ki Soo, Kim
  * @email	 kskim@csin.kr
  * @version V0.1
  * @date    9-Sep-2025
  * @brief   Ethernet Com App APP
  ******************************************************************************
  * @attention
  *		V0.1		initial version
  *
  ******************************************************************************
  */
/************************************************ Include Start ***********************************************/
#include "main.h"
#include "BSP_Ethernet.h"
#include "APP_Ethernet.h"
#include "StrLib.h"
#include "UsrCmdlnp.h"
#include "APP_I2c.h"
#include "MemLib.h"
#include "rbuff.h"
#include "msg.h"
#include "Crc.h"
#include "APP_EMMC.h"
#include "BSP_EMMC.h"
/************************************************ Variable Start ***********************************************/
static uint8_t eth_init_completeflag = 0;
static uint8_t eth_group_ip[4] = {0,};
/************************************************ Functions Start ***********************************************/
static void PC_To_COM_ETH_RX_Proc(NET_INFO_T *p_net_h);
static DGNS_ERR_T Dgns_Recv_Proc(NET_INFO_T *p_net_h, uint8_t* buf);
static uint8_t ETH_PktVerify(uint8_t verify_data[]);
static uint8_t OP_CODE_CHECK(uint8_t pVal[]);
static void Com_To_Pc_SD_Proc(NET_INFO_T *p_net_h, uint8_t rcv_buf[], uint8_t opcode);
static void Log_Table_Data_Setting(uint8_t* table_data);
static void Log_EVT_Data_Setting(NET_INFO_T *p_net_h, uint8_t rcv_buf[]);
static void Log_Delete_Data_Setting(uint8_t rcv_buf[], uint8_t* delete_data);

static void Dgns_SD_Data_Send(NET_INFO_T *p_net_h, uint8_t *dgns_data, uint16_t size);

/************************************************ APP Ethernet Logic Start ***********************************************/
/*---------------------------------------------------------------------------
|  FUNCTIONS  : PC_TO_COM_ETHERNET_TASK
|  BRIEF      : PC -> COM Ethernet Task(Ethernet Rx)
|  PARAMETERS : *arg
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void PC_TO_COM_ETHERNET_TASK(void *arg)
{
	/* Ethernet Init */
	eth_init_completeflag = bsp_eth_init();
	if(eth_init_completeflag == 1)
	{
		mprintf("Ethernet Init Success\n");
	}
	else
	{
		mprintf("Ethernet Init Fail\n");
	}
	UNUSED(arg);	
	
	osDelay(RTX_DELAY(200U));

	for(;;)
	{
		PC_To_COM_ETH_RX_Proc(pNETINFO_3_DGNS);
		osDelay(RTX_DELAY(10U));
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : COM_TO_PC_ETHERNET_TASK
|  BRIEF      : COM -> PC Ethernet Task(Ethernet Tx)
|  PARAMETERS : *arg
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void COM_TO_PC_ETHERNET_TASK(void *arg)
{
	osStatus_t status;
	uint8_t dgns_buf[256] = {0,}; /* PC로부터 수신받은 Ethernet Rx Buffer */
	uint8_t verify = 0;
	uint8_t op_code_check = 0;
	UNUSED(arg);
	osDelay(RTX_DELAY(200U));
	
	for(;;)
	{
		if(eth_init_completeflag == 1U)	/* Ethernet Init Complete */
		{
		   status = osMessageQueueGet(dgns_MsgQueueHandle, &dgns_buf, NULL, osWaitForever); /* CPU_SD Data Wait */
		   
		   if(status == osOK)
		   {
			   /* Ethernet Rx Packet Verify */
		   	   verify  = ETH_PktVerify(dgns_buf);
		   	   
		   	   if(verify == ETH_PKT_SUCCESS)
		   	   {
		   	   		/* OP_CODE Check */
					op_code_check = OP_CODE_CHECK(dgns_buf);
					
					if(op_code_check != OPCODE_NONE)
					{
						/* OPCODE 확인 시 응답 데이터 전송 */
						Com_To_Pc_SD_Proc(pNETINFO_3_DGNS, dgns_buf, op_code_check);
					}
		   	   }
		   }
		   else
		   {
			   osDelay(1);
		   }
		}
		else	/* Ethernet Init Wait !! */
		{
			osDelay(10);
		}
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : PC_To_COM_ETH_RX_Proc
|  BRIEF      : PC -> COM Ethernet Rx Function
|  PARAMETERS : *p_net_h
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void PC_To_COM_ETH_RX_Proc(NET_INFO_T *p_net_h)
{
	int	 fn_r = 1;
	void* pv = (void*) p_net_h->p_rx_buffer[DGNS_W5300_SOCKET_NUMBER];
	PC_Request_Data*	pc_com_PVal = (PC_Request_Data*) pv;
	
	if (NULL == p_net_h)
	{
		PRINTF_ERROR("[DGNS_RX] PARAM ERROR\r\n");	/* Dgns Parameter Error.. */		
		fn_r = 0;
	}
	else
	{
		/* READ DATA FROM W5300 */
		if(Dgns_Recv_Proc(p_net_h, (uint8_t *) p_net_h->p_rx_buffer[DGNS_W5300_SOCKET_NUMBER]) != DGNS_NO_ERR)
		{
			fn_r = 0;
			PRINTF_ERROR("[DGNS_RX] recv error ...\r\n");
		}
		else if (p_net_h->w5300.socket[DGNS_W5300_SOCKET_NUMBER].recv_size == 0u)	/* Receive -> 0... */
		{
			fn_r = 0;
		}
		else if (p_net_h->w5300.socket[DGNS_W5300_SOCKET_NUMBER].recv_size < sizeof(PC_Request_Data))	/* Receive < Packet Size */
		{
			PRINTF_ERROR("[DGNS_RX] PKT Size Error\r\n");
			fn_r = 1;
		}
		else
		{			
			/* Ethrnet_Receive Logic */
			PC_To_COM_MSG_Put((uint8_t *)pc_com_PVal);
			
			/* Debugging */
			HEXA_VIEW_ETH_RX((uint8_t *)pc_com_PVal, sizeof(PC_Request_Data), 8);
			PRINTF_DGNS_DBG("[DGNS_RX] DGNS Data Rcv OK -> ETH_TX Msg Put\r\n");			
		}
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Dgns_Recv_Proc
|  BRIEF      : Dgns  W5300 Chip Receive Function
|  PARAMETERS : p_net_h, buf
|  RETURNS    : fn_r
+----------------------------------------------------------------------------*/
DGNS_ERR_T Dgns_Recv_Proc(NET_INFO_T *p_net_h, uint8_t* buf)
{
	DGNS_ERR_T		fn_r = DGNS_NO_ERR;
	SOCKET_INFO_T*	p_socket_h;
	int32_t 		ret = 0;
	uint16_t		w5300_rx_data_size = 0;
	uint16_t		recv_size;
	uint8_t			s_status;
	uint8_t			mc_group_mac[6];
	uint8_t			rcv_ip[4] = {192,168,0,152};
	uint16_t		udp_port = PC_COM_UDP_PORT;

	if((p_net_h == NULL) || (buf == NULL))
	{
		PRINTF_ERROR("[DGNS_RX] DGNS PARAM ERROR\r\n");
		fn_r = DGNS_ERR_PARAM;
	}
	else
	{
		p_socket_h = &(p_net_h->socket);
		p_net_h->w5300.socket[DGNS_W5300_SOCKET_NUMBER].recv_size = 0u;
		
		s_status = MW_Get_Sn_SR(p_net_h->io_base_addr, DGNS_W5300_SOCKET_NUMBER);
		
		switch(s_status) 
		{
			case SOCK_UDP:
					/* GET RX DATA LENGTH */
					w5300_rx_data_size = (uint16_t) MW_Get_Sn_RX_RSR(p_socket_h, DGNS_W5300_SOCKET_NUMBER);
					recv_size = w5300_rx_data_size;
		
					/* If the received data is smaller than the data that should be received normally... */
					if (w5300_rx_data_size < sizeof(PC_Request_Data))
					{
						fn_r = DGNS_NO_ERR;
						/* What if the size is a few bytes less than zero? */
						if(w5300_rx_data_size != 0U)
						{
							PRINTF_ERROR("[DGNS_RX] What is This Case??? What should i do??? Nothing??? : SDR Rcv Size is %d\n", w5300_rx_data_size);
						}
					}
					/* If the received data is larger than or equal to the data that should be received normally.. */
					else
					{
						if (TRDP_ETH_DATA_BUF_SIZE < recv_size)
						{
							recv_size = TRDP_ETH_DATA_BUF_SIZE;
						}		
						/* READ W5300 H/W RX DATA */
						ret = MW_recvfrom(p_socket_h, DGNS_W5300_SOCKET_NUMBER, buf, recv_size, rcv_ip, (uint16_t *)&udp_port);
						memcpy(&eth_group_ip[0], &rcv_ip[0], 4U);	/* W5300 Data Receive -> receive ip -> group_ip IP Copy.. */
						
						if (SOCK_BUSY == ret)
						{						
							MW_close(p_socket_h, DGNS_W5300_SOCKET_NUMBER);
							p_net_h->w5300.socket[DGNS_W5300_SOCKET_NUMBER].rx_busy_cnt ++;
							fn_r = DGNS_ERR_SOCKET_BUSY;
							PRINTF_ERROR("[DGNS_RX] Rcv SOCK_BUSY\r\n");
						}
						else if (ret < 0)
						{
							MW_close(p_socket_h, DGNS_W5300_SOCKET_NUMBER);
							fn_r = DGNS_ERR_SOCKET_RECEIVE;
							PRINTF_ERROR("[DGNS_RX] RCV ret < 0 \r\n");
						}
						else if (ret == ((int32_t) w5300_rx_data_size))
						{						
							MW_close(p_socket_h, DGNS_W5300_SOCKET_NUMBER);
							fn_r = DGNS_ERR_SOCKET_RECEIVE;
							PRINTF_ERROR("[DGNS_RX] Rcv ret == rx_data_size %02x\r\n", ret);
						}
						/* CHECK PACKET SIZE */
						else if (ret < ((int32_t) sizeof(PC_Request_Data)))
						{
							fn_r = DGNS_ERR_SOCKET_RECEIVE;
							PRINTF_ERROR("[DGNS_RX] ret < DGNS_SDR Size -> %02x\r\n", ret);
						}
						else
						{
							p_net_h->w5300.socket[DGNS_W5300_SOCKET_NUMBER].recv_size = (uint16_t) ret;
							PRINTF_DGNS_DBG("[DGNS_RX] Rcv Ok ret -> %d\r\n", ret);
						}
					}
					break;
				case SOCK_CLOSED:
					mc_group_mac[0] = 0x01U;
					mc_group_mac[1] = 0x00U;
					mc_group_mac[2] = 0x5EU;
					mc_group_mac[3] = rcv_ip[1] & 0x7FU;
					mc_group_mac[4] = rcv_ip[2];
					mc_group_mac[5] = rcv_ip[3];
					
					ret = MW_socket(p_socket_h, DGNS_W5300_SOCKET_NUMBER, Sn_MR_UDP, udp_port, 0x00);
					if (ret != (int32_t) DGNS_W5300_SOCKET_NUMBER)
					{
						//PRINTF_ERROR("U%d:"TRDP_LOG_TAG_ATC_SDR":SOCKET CREATE ERROR: error=%d,sn=%d\n",p_net_h->w5300_id, ret, TRDP_SOC_NUM_PD_SD);
						fn_r = DGNS_ERR_SOCKET_CREATE;
					}
					else
					{
						uint8_t dhar[6];
						MW_Get_Sn_DHAR(p_net_h->io_base_addr, DGNS_W5300_SOCKET_NUMBER, dhar);				
					}
					break;

				default :
					break;
				}
	}	
	return fn_r;
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : ETH_PktVerify
|  BRIEF      : Ethernet Rx Packet Verify Function
|  PARAMETERS : verify_data[]
|  RETURNS    : Verify
+----------------------------------------------------------------------------*/
uint8_t ETH_PktVerify(uint8_t verify_data[])
{
	uint8_t pkt_Verify = ETH_PKT_SUCCESS;;
	
	
	return pkt_Verify;
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : OP_CODE_CHECK
|  BRIEF      : OP_CODE Check Function
|  PARAMETERS : pVal[]
|  RETURNS    : opcode
+----------------------------------------------------------------------------*/
uint8_t OP_CODE_CHECK(uint8_t pVal[])
{
	uint8_t opcode = OPCODE_NONE;

	/* PC로부터 수신받은 OPCODE 값이 0x05가 아닐경우 None 처리 */
	if(pVal[OPCODE] != OPCODE_LOG)
	{
		opcode = OPCODE_NONE;		
		PRINTF_DGNS_DBG("Opcode None..\n", pVal[OPCODE]);
	}
	else
	{
		/* OP CODE Value 값이 해당하는 값일 경우에만 값 대입 */
		if((pVal[OPCODE_VALUE] >= OPCODE_LOG_TABLE) && (pVal[OPCODE_VALUE] <= OPCODE_LOG_ALL_DELETE))
		{
			opcode = pVal[OPCODE_VALUE];
			PRINTF_DGNS_DBG("Opcode Setting Success -> %d\n", opcode);
		}
		else
		{
			opcode = OPCODE_NONE;
			PRINTF_DGNS_DBG("Opcode Value None -> %d..\n", pVal[OPCODE_VALUE]);
		}
	}
	return opcode;
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Com_To_Pc_SD_Proc
|  BRIEF      : COM -> PC SD Data Send Function
|  PARAMETERS : p_net_h, rcv_buf, opcode
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Com_To_Pc_SD_Proc(NET_INFO_T *p_net_h, uint8_t rcv_buf[], uint8_t opcode)
{
	int	 fn_r = 1;
	uint8_t eth_tx_buf[EMMC_SECTOR_SIZE] = {0,};
	uint16_t sd_data_size = 0;
	
	switch(opcode)
	{
		/* LOG Table 요청 */
		case OPCODE_LOG_TABLE :
										Log_Table_Data_Setting(&eth_tx_buf[0]);
										sd_data_size = LOG_TABLE_SD_SIZE; /* size 330 */
										break;
		/* LOG Data 요청 */
		case OPCODE_LOG_DATA_REQUEST :	
										Log_EVT_Data_Setting(p_net_h, rcv_buf);
										break;
		/* LOG Delete 요청 */
		case OPCODE_LOG_ALL_DELETE :
										Log_Delete_Data_Setting(rcv_buf, &eth_tx_buf[0]);
										sd_data_size = LOG_DELETE_SD_SIZE; /* size 12 */
										break;
		default :
					break;
	}
	/* COM SD Ethernet Tx */
	if(opcode != OPCODE_LOG_DATA_REQUEST)
	{
		Dgns_SD_Data_Send(p_net_h, eth_tx_buf, sd_data_size);
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Log_Table_Data_Setting
|  BRIEF      : Log Table SD Data Setting Function
|  PARAMETERS : table_data[]
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Log_Table_Data_Setting(uint8_t* table_data)
{
	uint8_t log_table_buf[EMMC_SECTOR_SIZE] = {0,};
	/* LOG_Table 정보 Read */
	//Bsp_EMMC_Read(&log_table_buf[0], (uint32_t)EMMC_BLOCK_INFO_ADDR, 1U);

	memcpy(&table_data[0], &log_table_buf, EMMC_SECTOR_SIZE);
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Log_EVT_Data_Setting
|  BRIEF      : Log Evt 데이터 생성
|  PARAMETERS : evt_data[]
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Log_EVT_Data_Setting(NET_INFO_T *p_net_h, uint8_t rcv_buf[])
{
	uint8_t log_evt_buf[EMMC_SECTOR_SIZE] = {0,};
	uint32_t sector_addr = 0;
	uint32_t total_req_cnt = 0;
	uint32_t send_req_cnt = 0;
	uint32_t idx = 0;
	
	/* PC로부터 수신받은 Sector Addr 확인 */
	sector_addr   = *(uint32_t *)&rcv_buf[SECTOR_ADDR];
	/* Data Req Cnt Check */
	total_req_cnt = *(uint32_t *)&rcv_buf[REQ_CNT];
	
	/* PC가 받는 요청 카운트 최대 50회이기에 이에 맞게 설정 함. */
	if(total_req_cnt <= LOG_DATA_RQ_CNT_MAX)
	{
		send_req_cnt = total_req_cnt;
	}
	else
	{
		send_req_cnt = LOG_DATA_RQ_CNT_MAX;
	}
	
	/* 첫번 째 수신 시 -> PC에서 열차정보를 확인 하기 위함 */
	if((sector_addr == 0) && (total_req_cnt == 0))
	{
		/* LOG Data Read */
		Bsp_EMMC_Read(&log_evt_buf[0], (uint32_t)sector_addr + total_req_cnt, 1U);
		
		/* PC 로그데이터 응답 전송 */
		Dgns_SD_Data_Send(p_net_h, log_evt_buf, EMMC_SECTOR_SIZE);
	}
	/* 로그데이터 전송 */
	else
	{
		for(idx = 0; idx < send_req_cnt; idx++)
		{
			/* LOG Data Read */
			Bsp_EMMC_Read(&log_evt_buf[0], (uint32_t)sector_addr + idx, 1U);
		
			/* PC 로그데이터 응답 전송 */
			Dgns_SD_Data_Send(p_net_h, log_evt_buf, EMMC_SECTOR_SIZE);			
		}
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Log_Delete_Data_Setting
|  BRIEF      : 로그 삭제 응답 데이터 생성
|  PARAMETERS : delete_data[]
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Log_Delete_Data_Setting(uint8_t rcv_buf[], uint8_t* delete_data)
{
	uint32_t crc32_Val = 0;

	/* LOG 전체 Selector 삭제 */
	Erase_log(EMMC_LOG_TABLE_ADDR, (EMMC_BLOCK_END_ADDR - 1U));
	
	/* NET ID ~ Sub Code PC로부터 수신받은 데이터 복사 */
	memcpy(&delete_data[NETWORK_ID], &rcv_buf[NETWORK_ID], 6U);
	
	/* Size 복사 */	
	delete_data[LENGTH] = LOG_DELETE_SD_SIZE;

	/* CRC 계산 */
	crc32_Val = CalculateCRC32(delete_data, LOG_DELETE_SD_SIZE - 4U);
	crc32_Val = BYTE_Reverse32(crc32_Val);

	delete_data[LOG_DELETE_SD_SIZE - 4U]   = (crc32_Val & 0xFF000000) >> 24;
	delete_data[LOG_DELETE_SD_SIZE - 3U]   = (crc32_Val & 0xFF0000) >> 16;
	delete_data[LOG_DELETE_SD_SIZE - 2U]   = (crc32_Val & 0xFF00) >> 8;
	delete_data[LOG_DELETE_SD_SIZE - 1U]   =  crc32_Val & 0xFF;

	PRINTF_DGNS_TX("LOG Delete SD Data \n");
	HEXA_VIEW_ETH_TX(&delete_data[0], LOG_DELETE_SD_SIZE, 8);
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Dgns_SD_Data_Send
|  BRIEF      : CPU_SD Data -> PC(DGNS) Ethernet Tx W5300 Function
|  PARAMETERS : p_net_h, dgns_data, size
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Dgns_SD_Data_Send(NET_INFO_T *p_net_h, uint8_t *dgns_data, uint16_t size)
{
	int32_t 		ret;
	SOCKET_INFO_T*	p_socket_h;
	uint8_t			send_ip[4] = {0U,};
	
	DATA08 		mc_group_mac[6];
	DATA16		sentsize;
	DATA16		udp_port = 0U;
	p_socket_h = &(p_net_h->socket);

	udp_port = COM_PC_UDP_PORT;
	memcpy(&send_ip[0], &eth_group_ip[0], 4U);	/* Receive IP -> Send IP Copy */

	switch(MW_Get_Sn_SR(p_net_h->io_base_addr, DGNS_W5300_SOCKET_NUMBER))
	{
		case SOCK_UDP :
							sentsize = 0U;

							while(sentsize != size)
							{
								/* Ethernet Send */
								ret = MW_sendto(p_socket_h, DGNS_W5300_SOCKET_NUMBER, (uint8_t *) &dgns_data[0], (size - sentsize), send_ip, udp_port);
								if(ret < 0)
								{
									PRINTF_ERROR("[DGNS_TX] TRDP_SEND ERROR\r\n");
									break;
								}
								else
								{
									HEXA_VIEW_ETH_TX(&dgns_data[0], size, 8);
									PRINTF_DGNS_DBG("[DGNS_TX] CPU_SDR Data DGNS TX OK\r\n");
								}
								sentsize += (uint16_t) ret; // Don't care SOCKERR_BUSY, because it is zero.
							}
							if (ret >= 0)
							{
							
							}
							break;

		case SOCK_CLOSED:
							mc_group_mac[0] = 0x01U;
							mc_group_mac[1] = 0x00U;
							mc_group_mac[2] = 0x5EU;
							mc_group_mac[3] = send_ip[1] & 0x7FU;
							mc_group_mac[4] = send_ip[2];
							mc_group_mac[5] = send_ip[3];
				
							/* We send UDP packets to the address */
							ret = MW_socket(p_socket_h, DGNS_W5300_SOCKET_NUMBER, Sn_MR_UDP, udp_port, 0x00U);

							if (ret != (int32_t) DGNS_W5300_SOCKET_NUMBER)
							{
								PRINTF_ERROR("[DGNS_TX] TRDP_SOCKET CREATE ERROR\r\n");
							}
							else
							{
								uint8_t dhar[6];
								MW_Get_Sn_DHAR(p_net_h->io_base_addr, DGNS_W5300_SOCKET_NUMBER, dhar);
								PRINTF_DGNS_DBG("[DGNS_TX] TRDP_SOCKET OPEND\r\n");
							}
							break;
		default :
						break;
	}						
}
/************************************************ APP Ethernet DBG Logic Start ***********************************************/
/*---------------------------------------------------------------------------
|  FUNCTIONS  : UsrCmd_NET_INFO
|  BRIEF      : Net Information Cmd Function
|  PARAMETERS : *Printf, format[], szArg
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void UsrCmd_NET_INFO(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg)
{
	wiz_NetInfo net;
	MW_wizchip_getnetinfo(pNETINFO_3_DGNS->io_base_addr, &net);
	
	mprintf("===========NET INFO===========\r\n");
	mprintf("MAC: %02X:%02X:%02X:%02X:%02X:%02X\r\n",net.mac[0],net.mac[1],net.mac[2],
		  											 net.mac[3],net.mac[4],net.mac[5]);
	mprintf("SIP: %d.%d.%d.%d\r\n", net.ip[0],net.ip[1],net.ip[2],net.ip[3]);
	mprintf("GAR: %d.%d.%d.%d\r\n", net.gw[0],net.gw[1],net.gw[2],net.gw[3]);
	mprintf("SUB: %d.%d.%d.%d\r\n", net.sn[0],net.sn[1],net.sn[2],net.sn[3]);
	mprintf("============ NET INFO END ==========\r\n");
}
