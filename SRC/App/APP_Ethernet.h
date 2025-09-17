/************************************************ include Start ***********************************************/
#include "CSIN_TYPE.H"

/************************************************ Define Start ***********************************************/
/* UDP PORT Setting */
#define PC_COM_UDP_PORT		7U
//#define PC_COM_UDP_PORT		15032U
#define COM_PC_UDP_PORT		15032U

/* PC -> COM Data */
#define PC_REQUEST_TOTAL_DATA	24
#define NETWORK_ID				0
#define OPCODE					4
#define OPCODE_VALUE			5
#define LENGTH					6
#define SECTOR_ADDR				12
#define REQ_CNT					16
#define CRC_LOC					20

/* OPCODE Definition */
#define OPCODE_LOG					(0x05)
#define OPCODE_LOG_TABLE			(0x01)
#define OPCODE_LOG_DATA_REQUEST		(0x02)
#define OPCODE_LOG_ALL_DELETE		(0x03)

#define OPCODE_NONE		0



/* ETH_PACKET DEFINITION */
#define	ETH_PKT_SUCCESS	1U
#define ETH_PKT_FAIL	0U

#define LOG_TABLE_SD_SIZE	330U
#define LOG_DELETE_SD_SIZE	12U

#define LOG_DATA_RQ_CNT_MAX	50U
/************************************************ Struct Start ***********************************************/
typedef enum {
	DGNS_NO_ERR					=  0,
	DGNS_ERR					= (DGNS_NO_ERR-1),
	DGNS_ERR_BUFFER_EMPTY		= (DGNS_ERR-1),
	DGNS_ERR_BUFFER_FULL		= (DGNS_ERR_BUFFER_EMPTY-1),
	DGNS_ERR_PARAM				= (DGNS_ERR_BUFFER_FULL-1),
	DGNS_ERR_PKT_COMID			= (DGNS_ERR_PARAM-1),
	DGNS_ERR_PKT_CRC			= (DGNS_ERR_PKT_COMID-1),
	DGNS_ERR_PKT_MSG_TYPE		= (DGNS_ERR_PKT_CRC-1),
	DGNS_ERR_PKT_SEQ_CNT		= (DGNS_ERR_PKT_MSG_TYPE-1),
	DGNS_ERR_PKT_SEQ_CNT_SAME	= (DGNS_ERR_PKT_SEQ_CNT-1),
	DGNS_ERR_PKT_SIZE			= (DGNS_ERR_PKT_SEQ_CNT_SAME-1),
	DGNS_ERR_QUEUE_POP			= (DGNS_ERR_PKT_SIZE-1),
	DGNS_ERR_QUEUE_PUSH			= (DGNS_ERR_QUEUE_POP-1),
	DGNS_ERR_SOCKET_BUSY		= (DGNS_ERR_QUEUE_PUSH-1),
	DGNS_ERR_SOCKET_CONNECT		= (DGNS_ERR_SOCKET_BUSY-1),
	DGNS_ERR_SOCKET_CREATE		= (DGNS_ERR_SOCKET_CONNECT-1),
	DGNS_ERR_SOCKET_DISCONNECT	= (DGNS_ERR_SOCKET_CREATE-1),
	DGNS_ERR_SOCKET_RECEIVE		= (DGNS_ERR_SOCKET_DISCONNECT-1),
} DGNS_ERR_E;
typedef int8_t	DGNS_ERR_T;


/* PC -> COM LOG Request Data */
typedef struct __attribute__((packed))
{
	uint32_t net_id;
	uint8_t  op_code;
	uint8_t  header_loc;
	uint16_t length;	 /* Network ID ~ Data */
	uint32_t device_num;
	uint32_t sector_add;
	uint32_t request_cnt;
	uint32_t crc32;
} PC_Request_Data;

/* COM -> PC LOG Table SD Data */
typedef struct __attribute__((packed))
{
	uint32_t net_id;
	uint8_t  op_code;
	uint8_t  header_loc;
	uint16_t length;	 /* Network ID ~ Data */
	uint8_t  year;
	uint8_t  month;
	uint8_t  day;
	uint8_t  address;
	uint8_t  cnt;
} COM_LOG_TABLE_SD_Data;

/************************************************ External Variable Start ***********************************************/
extern osMessageQueueId_t dgns_MsgQueueHandle;


/************************************************ External Functions Start ***********************************************/
extern void PC_TO_COM_ETHERNET_TASK(void *arg);
extern void COM_TO_PC_ETHERNET_TASK(void *arg);
extern void UsrCmd_NET_INFO(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg);

