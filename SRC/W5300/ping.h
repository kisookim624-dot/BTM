/*
 * File : ping.h
 * Reference : w5500_apc_ipraw_v110.zip
 */
#include "project_def.h"
#if (_USE_PING)
#include "project.h"
#include "MW_wizchip_conf.h"
#include "MW_socket.h" // 210520

#define BUF_LEN       32
#define PING_REQUEST  8
#define PING_REPLY    0
#define CODE_ZERO     0

#define SOCKET_ERROR  1
#define TIMEOUT_ERROR 2
#define SUCCESS       3
#define REPLY_ERROR   4

//#define PING_DEBUG // default enable


typedef struct pingmsg
{
    uint8_t Type; 		    // 0 - Ping Reply, 8 - Ping Request
    uint8_t Code;		    // Always 0
    uint16_t CheckSum;	    // Check sum
    uint16_t ID;	        // Identification
    uint16_t SeqNum; 	    // Sequence Number
    uint8_t  Data[BUF_LEN]; // Ping Data  : 1452 = IP RAW MTU - sizeof(Type+Code+CheckSum+ID+SeqNum)
    //int16_t CheckSum;
    //int16_t ID;
    //int16_t SeqNum;
    //int8_t  Data[BUF_LEN];
} PINGMSGR;

extern uint16_t RandomID;
extern uint16_t RandomSeqNum;
extern uint8_t ping_reply_received;
extern uint8_t req;
extern uint8_t rep;


uint8_t ping_auto(uint8_t s, uint8_t *addr);
uint8_t ping_count(uint8_t s, uint16_t pCount, uint8_t *addr);
//uint16_t htons(uint16_t hostshort);	/* htons function converts a unsigned short from host to TCP/IP network byte order (which is big-endian).*/ // 210520

#endif // _USE_PING
