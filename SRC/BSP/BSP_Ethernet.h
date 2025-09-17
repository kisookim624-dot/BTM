/************************************************ include Start ***********************************************/
#include "MW_wizchip_conf.h"
#include "MW_socket.h"
#include "cmsis_os2.h"


/************************************************ Define Start ***********************************************/


////////////////////////////////////////////////////////////////
//	ETHERNET
////////////////////////////////////////////////////////////////

#define _USE_UDP_LOOPBACK			0
#define _USE_TCP_LOOPBACK			0
#define _USE_MULTICAST_LOOPBACK		0
#define _USE_PING					0

#if (_USE_TCP_LOOPBACK)
	#define _USE_TCP_SERVER_LOOPBACK	0
	#define _USE_TCP_CLIENT_LOOPBACK	1
#endif

//	DHCP SERVER IP CHECK ?¨Ïö© ?¨Î?
#define _USE_DHCP_SERVER_IP_CHECK		1

//	FLASH
#define _USE_ETHERNET_MAC_SAVED_IN_FLASH	  0

//	DDDDDnnn: Device ID, ?•ÏπòÎ≤àÌò∏
#define IP_DEV_ETHL2SWITCH_1	  8U		// Ethernet L2 Switch#1	// "10.0.1.8"
#define IP_DEV_ETHL2SWITCH_2	  9U		// Ethernet L2 Switch#2	// "10.0.1.9"
#define IP_DEV_TCMS_LIU0		 16U		// TCMS LIU0	// "10.0.1.16"
#define IP_DEV_TCMS_LIU1		 17U		// TCMS LIU1	// "10.0.1.17"
#define IP_DEV_ATC1_1			136U		// #1 MEM B/D W5300 U13	// "10.0.1.136"
#define IP_DEV_ATC1_2			137U		// #1 MEM B/D W5300 U14	// "10.0.1.137"
#define IP_DEV_ATC2_1			138U		// #2 MEM B/D W5300 U13	// "10.0.1.138"
#define IP_DEV_ATC2_2			139U		// #2 MEM B/D W5300 U14	// "10.0.1.139"

#define TRDP_ETH_DATA_BUF_SIZE	2048U

typedef enum {
	TRDP_SOC_NUM_DHCP = 0U,	// DHCP
	TRDP_SOC_NUM_PD_OD,		// TRDP PD (Multicast) : Operation Data
	TRDP_SOC_NUM_PD_SD,		// TRDP PD (multicast) : Status Data
	TRDP_SOC_NUM_VDU_SD,	// VDU SD (MULTICAST)
	TRDP_SOC_NUM_MD,		// TRDP MD             : Trace Data, Self-test Data
#if (_USE_PING)
	TCMS_SOC_NUM_PING,		// Ping Test
#endif
#if (_USE_UDP_LOOPBACK)
	TCMS_SOC_NUM_UDP_TEST,	// UDP Test
#endif
#if (_USE_TCP_LOOPBACK)
	TCMS_SOC_NUM_TCP_TEST,	// TCP Test
#endif
	TRDP_SOC_NUM_CNT
} TRDP_SOC_NUM_E;

#ifdef ALWAYSLOG_RQ_NUM_500
#define MAX_ETH_WRITE_SIZE	(1024U * 64U) //+3
#else
#define MAX_ETH_WRITE_SIZE	(1024U * 8U) //+3
#endif
#define MAX_ETH_READ_SIZE	MAX_ETH_WRITE_SIZE

enum {
	NET_INFO_IDX_W5300_U13 = 0,
	NET_INFO_IDX_W5300_U14,
	NET_INFO_IDX_W5300_U15,
	NET_INFO_IDX_W5300_CNT,
};

#define NET_INFO_IDX_1_TCMS		NET_INFO_IDX_W5300_U13
#define NET_INFO_IDX_2_TCMS		NET_INFO_IDX_W5300_U14
#define NET_INFO_IDX_3_DGNS		NET_INFO_IDX_W5300_U15

#define W5300_ID_U13		13u
#define W5300_ID_U14		14u
#define W5300_ID_U15		15u
#define W5300_ID_1_TCMS		W5300_ID_U13
#define W5300_ID_2_TCMS		W5300_ID_U14
#define W5300_ID_3_DGNS		W5300_ID_U15
#define W5300_ID_STR(id)	(	\
		((id) == W5300_ID_U13)?	"U13":			\
		((id) == W5300_ID_U14)?	"U14":			\
		((id) == W5300_ID_U15)?	"U15":"UNKNOWN"	\
)

/* Ethernet Communication UDP Multicast Setting */
#define ETH_COM_TYPE	1	/* 0: TCP/IP, 1: UDP */
#define UDP_MULTICAST	0	/* 1: Multicast Setting */

/* Dgns Interface Define Definitaion */
#define DGNS_W5300_SOCKET_NUMBER	0
/************************************************ Struct Start ***********************************************/
typedef struct
{
	//	W5300 REGISTER
	uint16_t	mr_reg;
	uint8_t		status;
	uint16_t	recv_size;
	uint8_t*	p_rx_buff;
	uint8_t*	p_tx_buff;
#if (_TRDP_OF_OTHER_CAR)
	uint8_t		dest_ip[4];
	uint16_t	dest_port;
#endif
	//	DEBUG
	uint32_t	rx_recv_cnt;
	uint16_t	rx_busy_cnt;
	uint16_t	rx_data_err_cnt;
} W5300_SOCKET_INFO_T;

//__packed
typedef struct
{
	//	W5300 REGISTER
	uint16_t			mr_reg;
	uint8_t					rx_mem_size[MAX_SOCK_NUM];	// MW_sysinit()
	uint8_t					tx_mem_size[MAX_SOCK_NUM];	// MW_sysinit()
	//
	W5300_SOCKET_INFO_T	socket[MAX_SOCK_NUM];
} W5300_INFO_T;

// __packed
typedef struct
{
	W5300_INFO_T	w5300;
	uint8_t			w5300_id;
	uint32_t		io_base_addr;		// FMC IO address for Wiznet chip
	unsigned int			run_user_applications;	// dhcp ?ÑÏèÜÎ£?? ??true????Ï¢éÎü©??
	uint8_t			my_dhcp_retry;
	uint8_t			static_ip_set;
	wiz_NetInfo*	p_wiznet;
	//DHCP_INFO_T		dhcp;
	SOCKET_INFO_T	socket;
	//
	uint8_t*		p_rx_buffer[MAX_SOCK_NUM];
	uint8_t*		p_tx_buffer[MAX_SOCK_NUM];

#if (_TRDP_MD_PACKET_FRGMENTATION)
	uint8_t			trdp_tcms_md_header_received;
	uint8_t			trdp_tcms_md_header_checked;
#endif
} NET_INFO_T;

/************************************************ External Variable Start ***********************************************/
extern wiz_NetInfo	gWIZNETINFO_U15;
extern NET_INFO_T*	pNETINFO_3_DGNS;
extern wiz_NetInfo*	pWIZNETINFO_3_DGNS;


/************************************************ External Functions Start ***********************************************/
extern uint8_t bsp_eth_init(void);
extern void BSP_FSMC_Initialize(void);

