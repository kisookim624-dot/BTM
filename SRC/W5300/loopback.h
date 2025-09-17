#ifndef _LOOPBACK_H_
#define _LOOPBACK_H_
////////////////////////////////////////////////////////////////
#include <stdint.h>
#include "project_def.h"
////////////////////////////////////////////////////////////////
#ifdef __cplusplus
extern "C" {
#endif
////////////////////////////////////////////////////////////////
#if (_USE_UDP_LOOPBACK) || (_USE_TCP_LOOPBACK)
////////////////////////////////////////////////////////////////
#define LOOPBACK_TCP_LOG_TAG	"[TCP LOOPBACK] "
#define LOOPBACK_UDP_LOG_TAG	"[UDP LOOPBACK] "

#define LOOPBACK_TCP_PORT	5000
/* Loopback test debug message printout enable */
#define	_LOOPBACK_DEBUG_

/* TRDP_ETH_DATA_BUF_SIZE define for Loopback example */
#ifndef TRDP_ETH_DATA_BUF_SIZE
    #define TRDP_ETH_DATA_BUF_SIZE			2048
#endif

/************************/
/* Select LOOPBACK_MODE */
/************************/
#define LOOPBACK_MAIN_NOBLOCK    0
#define LOOPBACK_MODE   LOOPBACK_MAIN_NOBLOCK


#if (_USE_TCP_LOOPBACK)
/* TCP server Loopback test example */
//int32_t loopback_tcps(uint8_t sn, uint8_t* buf, uint16_t port); // 210520 checked

/* TCP client Loopback test example */
extern int32_t loopback_tcpc(void *p_bsp_net_h_param, uint8_t sn, uint8_t* buf, uint8_t* destip, uint16_t destport);
#endif	// _USE_TCP_LOOPBACK

#if (_USE_UDP_LOOPBACK)
/* UDP Loopback test example */
int32_t loopback_udps(void *p_bsp_net_h_param, uint8_t sn, uint8_t* buf, uint16_t port);
#endif
#endif // #if (_USE_UDP_LOOPBACK) || (_USE_TCP_LOOPBACK)
////////////////////////////////////////////////////////////////
#ifdef __cplusplus
}
#endif
////////////////////////////////////////////////////////////////
#endif /* _LOOPBACK_H_ */
