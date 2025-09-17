/************************************************ Include Start ***********************************************/
#include "main.h"
#include "BSP_Init.h"
#include "BSP_Ethernet.h"
#include "APP_Ethernet.h"
#include "msg.h"
#include "rbuff.h"
#include "StrLib.h"
#include "MemLib.h"
#include "MW_w5300.h"
#include "MW_socket.h"
#include "MW_wizchip_conf.h"
/************************************************ Variable Start ***********************************************/
SRAM_HandleTypeDef hsram1; // ethernet

osSemaphoreId_t g_wizchip_semaphore_id;
const osSemaphoreAttr_t g_wizchip_bsem_attr = {
  .name = "wizchip_w5300_bsem"
};


wiz_NetInfo gWIZNETINFO_U15 = {
    {0, 12, 67, 85, 91, 23}, //mac
    {192, 168,   0, 105}, // IP
    {255, 255, 255,   0}, // SN
    {192, 168,   0,   1}, // GW
    {168, 126,  63,   1 }, // DNS
    NETINFO_STATIC
};
NET_INFO_T		gNETINFO[NET_INFO_IDX_W5300_CNT];
wiz_NetInfo*	pWIZNETINFO_3_DGNS = &gWIZNETINFO_U15;
NET_INFO_T*		pNETINFO_3_DGNS = &gNETINFO[NET_INFO_IDX_3_DGNS];

#if (_USE_EXTSRAM_FOR_DGNS_ETH)
uint8_t 			ethTransBuffer[MAX_ETH_WRITE_SIZE]	__attribute__ ((section(".EXTSRAM")));
uint8_t				ethReadBuffer[MAX_ETH_READ_SIZE]    __attribute__ ((section(".EXTSRAM")));
#else
uint8_t 			ethTransBuffer[MAX_ETH_WRITE_SIZE];
uint8_t				ethReadBuffer[MAX_ETH_READ_SIZE];
#endif
/************************************************ Functions Start ***********************************************/
static void FSMC_GPIO_Init(void);
static void FSMC_Config_Init(void);
static void dgns_ethernet_init(void);
static void wizchip_init(void *p_bsp_net_h_param);
static void dgns_net_init(void);
static void wizchip_cris_create(void);
static void wizchip_cris_enter(void);
static void wizchip_cris_exit(void);
static void dgns_w5300_reset(void);
static void dgns_w5300_init(void);
static int8_t ethernet_init(void);

/************************************************ BSP Ethernet Logic Start ***********************************************/
/*---------------------------------------------------------------------------
|  FUNCTIONS  : BSP_FSMC_Initialize
|  BRIEF      : BSP Fsmc Init Function
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void BSP_FSMC_Initialize(void)
{
	//FSMC_GPIO_Init();
	FSMC_Config_Init();
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : FSMC_GPIO_Init
|  BRIEF      : BSP Fsmc GPIO Init Function
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void FSMC_GPIO_Init(void)
{
	/* FSMC GPIO Configuration 
	   PF0 -----> FMC A0
	   PF1 -----> FMC A1 
	   PF2 -----> FMC A2
	   PF3 -----> FMC A3
	   PF4 -----> FMC A4
	   PF5 -----> FMC A5
	   PF12 ----> FMC A6
	   PF13 ----> FMC A7
	   PF14 ----> FMC A8

	   PD14 ----> FMC D0
	   PD15 ----> FMC D1
	   PD0 -----> FMC D2
	   PD1 -----> FMC D3
	   PE7 -----> FMC D4
	   PE8 -----> FMC D5
	   PE9 -----> FMC D6
	   PE10 ----> FMC D7
	   PE11 ----> FMC D8
	   PE12 ----> FMC D9
	   PE13 ----> FMC D10
	   PE14 ----> FMC D11
	   PE15 ----> FMC D12
	   PD8 -----> FMC D13
	   PD9 -----> FMC D14
	   PD10 ----> FMC D15
	
	   PG12 ----> ETHER-CSn-1
	
	   PD4 -----> FMC_NOE
	   PD5 -----> FMC_NWE
	   */

	GPIO_InitTypeDef GPIO_InitStruct = { 0, };
	__HAL_RCC_FMC_CLK_ENABLE();
	
    GPIO_InitStruct.Pin = GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_8 | GPIO_PIN_9 | GPIO_PIN_10 |
    					  GPIO_PIN_14 | GPIO_PIN_15;
	GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
	GPIO_InitStruct.Alternate = GPIO_AF12_FMC;  
    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_7 | GPIO_PIN_8 | GPIO_PIN_9 | GPIO_PIN_10 | GPIO_PIN_11 | GPIO_PIN_12 |
    					  GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15;
	GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
	GPIO_InitStruct.Alternate = GPIO_AF12_FMC;      					  
    HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);
   
	GPIO_InitStruct.Pin = GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_2 | GPIO_PIN_3 | GPIO_PIN_4 | GPIO_PIN_5 | 
						  GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14;
	GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
	GPIO_InitStruct.Alternate = GPIO_AF12_FMC;
	
	HAL_GPIO_Init(GPIOF, &GPIO_InitStruct);

}
void HAL_SRAM_MspInit(SRAM_HandleTypeDef* sramHandle)
{
	FSMC_GPIO_Init();
}

/*---------------------------------------------------------------------------
|  FUNCTIONS  : FSMC_Config_Init
|  BRIEF      : BSP Fsmc Config Init Function
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void FSMC_Config_Init(void)
{
	SRAM_HandleTypeDef HandleStruct = { 0, };
	FMC_NORSRAM_TimingTypeDef TimingStruct = { 0, };
	FMC_NORSRAM_TimingTypeDef TimingExtend = { 0, };
	
	TimingStruct.AddressSetupTime      = 2;
	TimingStruct.AddressHoldTime       = 2;
	TimingStruct.DataSetupTime         = 20;
	TimingStruct.BusTurnAroundDuration = 8;
	TimingStruct.CLKDivision           = 2;
	TimingStruct.DataLatency           = 2;
	TimingStruct.AccessMode            = FMC_ACCESS_MODE_D;
	
	TimingExtend.AddressSetupTime      = 4;
	TimingExtend.AddressHoldTime       = 2;
	TimingExtend.DataSetupTime         = 15;
	TimingExtend.BusTurnAroundDuration = 8;
	TimingExtend.CLKDivision           = 2;
	TimingExtend.DataLatency           = 2;
	TimingExtend.AccessMode            = FMC_ACCESS_MODE_D;
	
	HandleStruct.Instance                = FMC_NORSRAM_DEVICE;
	HandleStruct.Extended                = FMC_NORSRAM_EXTENDED_DEVICE;
	HandleStruct.Init.NSBank             = FMC_NORSRAM_BANK3;
	HandleStruct.Init.DataAddressMux     = FMC_DATA_ADDRESS_MUX_DISABLE;
	HandleStruct.Init.MemoryType         = FMC_MEMORY_TYPE_NOR;
	HandleStruct.Init.MemoryDataWidth    = FMC_NORSRAM_MEM_BUS_WIDTH_16;
	HandleStruct.Init.BurstAccessMode    = FMC_BURST_ACCESS_MODE_DISABLE;
	HandleStruct.Init.WaitSignalPolarity = FMC_WAIT_SIGNAL_POLARITY_LOW;
	HandleStruct.Init.WaitSignalActive   = FMC_WAIT_TIMING_BEFORE_WS;
	HandleStruct.Init.WriteOperation     = FMC_WRITE_OPERATION_ENABLE;
	HandleStruct.Init.WaitSignal         = FMC_WAIT_SIGNAL_DISABLE;
	HandleStruct.Init.ExtendedMode       = FMC_EXTENDED_MODE_ENABLE;
	HandleStruct.Init.AsynchronousWait   = FMC_ASYNCHRONOUS_WAIT_DISABLE;
	HandleStruct.Init.WriteBurst         = FMC_WRITE_BURST_DISABLE;
	HandleStruct.Init.ContinuousClock    = FMC_CONTINUOUS_CLOCK_SYNC_ONLY;
	HandleStruct.Init.WriteFifo          = FMC_WRITE_FIFO_ENABLE;
	HandleStruct.Init.PageSize           = FMC_PAGE_SIZE_NONE;
	
	if(HAL_SRAM_Init(&HandleStruct, &TimingStruct, &TimingExtend) != HAL_OK)
	{
		while(1);
	}
}
/*----------------------------------------------------------------------------------
|  FUNCTIONS  : bsp_eth_init
|  BRIEF      : COM LOC RX -> W5300 IP Setting -> bsp_eth Initialization Function
|  PARAMETERS : None
|  RETURNS    : eth_init_complete_flag
+-----------------------------------------------------------------------------------*/
uint8_t bsp_eth_init(void)
{
	uint8_t eth_init_complete_flag = 0U;
	
	ethernet_init();
	dgns_ethernet_init();
	
	eth_init_complete_flag = 1U;
	mprintf("[ETH] Initialization Complete\r\n");
	
	return eth_init_complete_flag;
}
/*----------------------------------------------------------------------------------
|  FUNCTIONS  : dgns_ethernet_init
|  BRIEF      : dgns_ethernet Init Function
|  PARAMETERS : None
|  RETURNS    : None
+-----------------------------------------------------------------------------------*/
void dgns_ethernet_init(void)
{
	dgns_net_init();

	dgns_w5300_reset();	
	osDelay(RTX_DELAY(500U));
	dgns_w5300_init();
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : wizchip_init
|  BRIEF      : Wizchip_Init Function
|  PARAMETERS : *p_bsp_net_h_param
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void wizchip_init(void *p_bsp_net_h_param)
{
	u32 i;
#if	(_W5300_NEW_RX_TX_MEM_SIZE_SETTING == 0)
	u8	tx_mem_conf[MAX_SOCK_NUM]; /* for setting TMSR regsiter */
	u8	rx_mem_conf[MAX_SOCK_NUM]; /* for setting RMSR regsiter */
#endif
	wiz_NetInfo*	p_wiznetinfo;
	NET_INFO_T*		p_net_h;
//	SOCKET_INFO_T*	p_socket_h;
#if (_USE_DHCP)
	DHCP_INFO_T*	p_dhcp_h;
#endif

	p_net_h      = (NET_INFO_T *) p_bsp_net_h_param;
	p_wiznetinfo = p_net_h->p_wiznet;
#if (_USE_DHCP)
	p_dhcp_h     = &(p_net_h->dhcp);
#endif

	wiz_NetInfo	setting;

#if (_W5300_NEW_SW_RESET == 0)
	/* initiate w5300 Reset: W5300 SW reset */
  MW_wizchip_sw_reset(p_net_h->io_base_addr); // 210429
#endif

#if	(_W5300_NEW_RX_TX_MEM_SIZE_SETTING)
	/* allocate internal TX/RX Memory of w5300 */
	if (MW_sysinit(p_net_h->io_base_addr, p_net_h->w5300.tx_mem_size, p_net_h->w5300.rx_mem_size) == 0u)
	{
		mprintf("WIZCHIP MEMORY CONFIG ERROR\r\n");
	}
#else
	for (i = 0; i < (u32)MAX_SOCK_NUM; i++)
	{
	  tx_mem_conf[i] = 8;
		rx_mem_conf[i] = 8;
	}

	/* allocate internal TX/RX Memory of w5300 */
	if (MW_sysinit(p_net_h->io_base_addr, tx_mem_conf, rx_mem_conf) == 0u)
	{
    	mprintf("WIZCHIP MEMORY CONFIG ERROR\r\n");
	}
#endif

#if 1
  /* MODE REGISTER */
  if (p_net_h->w5300.mr_reg != 0u)
  {
    MW_Set_MR(p_net_h->io_base_addr, MW_Get_MR(p_net_h->io_base_addr)|(u16)p_net_h->w5300.mr_reg);
  }
  /* SOCKET MODE REGISTER */
  for(i=0; i<MAX_SOCK_NUM; i++)
  {
    if (p_net_h->w5300.socket[i].mr_reg != 0u)
    {
      MW_Set_Sn_MR(p_net_h->io_base_addr, i,
          MW_Get_Sn_MR(p_net_h->io_base_addr, i) | p_net_h->w5300.socket[i].mr_reg);
    }
  }

#if (_USE_UDP_LOOPBACK) && 0
  setSn_MR(TCMS_SOC_NUM_UDP_TEST, getSn_MR(TCMS_SOC_NUM_UDP_TEST) | Sn_MR_MULTI | Sn_MR_MC); /* Multicasting */ // 210517_2, for test
  //PRINTF_NET("Sn_MR(%d) = 0x%04X\r\n", TCMS_SOC_NUM_UDP_TEST, getSn_MR(TCMS_SOC_NUM_UDP_TEST));
  mprintf("Sn_MR(%d) = 0x%04X\r\n", TCMS_SOC_NUM_UDP_TEST, getSn_MR(TCMS_SOC_NUM_UDP_TEST));
#endif
#endif //if 1
  	MW_ctlnetwork(p_net_h->io_base_addr, CN_SET_NETINFO, (void*) p_wiznetinfo);	
  	MW_ctlnetwork(p_net_h->io_base_addr, CN_GET_NETINFO, (void*) &setting);

#if 0
	mprintf("MAC: %02X:%02X:%02X:%02X:%02X:%02X\r\n",setting.mac[0],setting.mac[1],setting.mac[2],
		  setting.mac[3],setting.mac[4],setting.mac[5]);
	mprintf("SIP: %d.%d.%d.%d\r\n", setting.ip[0],setting.ip[1],setting.ip[2],setting.ip[3]);
	mprintf("GAR: %d.%d.%d.%d\r\n", setting.gw[0],setting.gw[1],setting.gw[2],setting.gw[3]);
	mprintf("SUB: %d.%d.%d.%d\r\n", setting.sn[0],setting.sn[1],setting.sn[2],setting.sn[3]);
	mprintf("DNS: %d.%d.%d.%d\r\n", setting.dns[0],setting.dns[1],setting.dns[2],setting.dns[3]);
	mprintf("======================\r\n");
#endif
	MW_Set_IMR(p_net_h->io_base_addr, (0xF0FF));	/* Interrupt mask register */
#if (_USE_DHCP)
/*
    1. Initialize the DHCP using DHCP_init()
    2. call callback function using reg_dhcp_cbfunc()
    3. loop the DHCP_run() untill the return value of DHCP_run() will be DHCP_IP_LEASED.
       If the return value is DHCP_IP_FAILED, you can process that is the timeout by counting.
*/

  /* DHCP client Initialization */
  if (p_wiznetinfo->dhcp == NETINFO_DHCP)
  {
    /* you should be set SHAR before call this function. */
    MW_DHCP_init(p_dhcp_h, TRDP_SOC_NUM_DHCP, (uint8_t *) p_net_h->p_rx_buffer[TRDP_SOC_NUM_DHCP]);
    /* if you want different action instead default ip assign, update, conflict. */
    /* if cbfunc == 0, act as default. */
    MW_reg_dhcp_cbfunc(p_dhcp_h, wizchip_dhcp_ip_assign, wizchip_dhcp_ip_update, wizchip_dhcp_ip_conflict);

    p_net_h->run_user_applications = __FALSE; // flag for running user's code

#if defined(DEBUG)
    p_dhcp_h->dhcp_ip_assign_start_time = HAL_GetTick();
#endif
  }
  else // Static
  {
    p_net_h->run_user_applications = __TRUE;	// flag for running user's code
  }
#else
	p_net_h->run_user_applications = __TRUE;	// flag for running user's code
#endif

	// setting timeout
	MW_Set_RCR(p_net_h->io_base_addr, (2u));		// retry_cnt
	MW_Set_RTR(p_net_h->io_base_addr, 1000u);	// 100ms, time_100us
}
/*---------------------------------------------------------------------------
|  FUNCTIONS	: dgns_ethernet_init
|  BRIEF		: Dgns Ethernet Init Function
|  PARAMETERS	: none
|  RETURNS		: none
+----------------------------------------------------------------------------*/
void dgns_net_init(void)
{
	int i;
	NET_INFO_T *p_eth_h;
#if (_W5300_NEW_RX_TX_MEM_SIZE_SETTING)
	uint16_t	mem_size_sum = 0u;
#endif

	p_eth_h = pNETINFO_3_DGNS;
	memset(p_eth_h, 0, sizeof(NET_INFO_T));
	p_eth_h->w5300_id = W5300_ID_3_DGNS;
	p_eth_h->io_base_addr = FMC_ADDRESS_W5300_3_DGNS;
	p_eth_h->run_user_applications = __FALSE;
	p_eth_h->p_wiznet = pWIZNETINFO_3_DGNS;
	p_eth_h->socket.w5300_id = p_eth_h->w5300_id;
	p_eth_h->socket.io_base_addr = p_eth_h->io_base_addr;
	p_eth_h->socket.sock_any_port = SOCK_ANY_PORT_NUM;

	for(i = 0; i < ((int) MAX_SOCK_NUM); i++)
	{
		p_eth_h->w5300.socket[i].mr_reg = Sn_MR_ND;
	}

#if	(_W5300_NEW_RX_TX_MEM_SIZE_SETTING)
	p_eth_h->w5300.rx_mem_size[DGNS_W5300_SOCKET_NUMBER] = 56u;
	p_eth_h->w5300.rx_mem_size[1] = 8u; // Rx = 64KB

	p_eth_h->w5300.tx_mem_size[DGNS_W5300_SOCKET_NUMBER] = 56u;
	p_eth_h->w5300.tx_mem_size[1] = 8u; // Tx = 64KB // Rx + Tx = 128KB

	for (i = 2; i < ((int) MAX_SOCK_NUM); i++)
	{
		p_eth_h->w5300.rx_mem_size[i] = 0u;
		p_eth_h->w5300.tx_mem_size[i] = 0u;
	}

	/* Dgns Memory Check */
	for (i = 0; i < ((int) MAX_SOCK_NUM); i++)
	{
		mem_size_sum += p_eth_h->w5300.rx_mem_size[i];
		mem_size_sum += p_eth_h->w5300.tx_mem_size[i];
	}
	if (mem_size_sum != 128u)
	{
		mprintf("DGNS:W5300 MEMORY SIZE SETTING ERROR: MemSizeSum=%d\r\n", mem_size_sum);
	}
#endif

	p_eth_h->p_rx_buffer[DGNS_W5300_SOCKET_NUMBER] = &ethReadBuffer[0];
	p_eth_h->p_tx_buffer[DGNS_W5300_SOCKET_NUMBER] = &ethTransBuffer[0];
}
/*---------------------------------------------------------------------------
|  FUNCTIONS	: dgns_w5300_reset
|  BRIEF		: dgns_w5300_reset Function
|  PARAMETERS	: none
|  RETURNS		: none
+----------------------------------------------------------------------------*/
void dgns_w5300_reset(void)
{
#if (_W5300_NEW_SW_RESET)
	MW_Set_MR(pNETINFO_3_DGNS->io_base_addr, MR_RST);
	wait_time = 500/TASK_NET_PERIOD;
#endif
}
/*---------------------------------------------------------------------------
|  FUNCTIONS	: dgns_w5300_init
|  BRIEF		: dgns_w5300_init Function
|  PARAMETERS	: none
|  RETURNS		: none
+----------------------------------------------------------------------------*/
void dgns_w5300_init(void)
{
	wizchip_init((void *) &gNETINFO[NET_INFO_IDX_3_DGNS]);
}
/*----------------------------------------------------------------------------------
|  FUNCTIONS  : ethernet_init
|  BRIEF      : W5300 Ethernet Init Function
|  PARAMETERS : None
|  RETURNS    : fn_r
+-----------------------------------------------------------------------------------*/
int8_t ethernet_init(void)
{
	int8_t	fn_r = 0;

	wizchip_cris_create();

	return fn_r;
}
/*----------------------------------------------------------------------------------
|  FUNCTIONS  : wizchip_cris_create
|  BRIEF      : wizchip_cris_create Init Function
|  PARAMETERS : None
|  RETURNS    : None
+-----------------------------------------------------------------------------------*/
void wizchip_cris_create(void)
{
#if   (_USE_WIZCHIP_CRIS_SEMAPHORE)
	g_wizchip_semaphore_id = osSemaphoreNew(1, 1, &g_wizchip_bsem_attr);
#endif
	MW_reg_wizchip_cris_cbfunc(wizchip_cris_enter, wizchip_cris_exit);
}
/*----------------------------------------------------------------------------------
|  FUNCTIONS  : wizchip_cris_enter
|  BRIEF      : wizchip_cris_enter Init Function
|  PARAMETERS : None
|  RETURNS    : None
+-----------------------------------------------------------------------------------*/
void wizchip_cris_enter(void)
{
#if   (_USE_WIZCHIP_CRIS_SEMAPHORE)
	while(osSemaphoreAcquire(g_wizchip_semaphore_id, osWaitForever) != osOK);
	/*
	if (osOK != status)
	{
		//PRINTF_ERROR("Failed to wait mutex: error=%d\n", status);
	}
	*/
#elif (_USE_WIZCHIP_CRIS_VAR)
	while(1U == g_wizchip_cris_var)
	{
		osDelay(1);
	}
	g_wizchip_cris_var = 1U;
#endif
}
/*----------------------------------------------------------------------------------
|  FUNCTIONS  : wizchip_cris_exit
|  BRIEF      : wizchip_cris_exit Init Function
|  PARAMETERS : None
|  RETURNS    : None
+-----------------------------------------------------------------------------------*/
void wizchip_cris_exit(void)
{
#if   (_USE_WIZCHIP_CRIS_SEMAPHORE)
	osStatus_t status;
	status = osSemaphoreRelease(g_wizchip_semaphore_id);
	if (osOK != status)
	{
		//PRINTF_ERROR("Failed to release mutex: error=%d\n", status);
	}
#elif (_USE_WIZCHIP_CRIS_VAR)
	g_wizchip_cris_var = 0U;
#endif
}

