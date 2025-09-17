#ifndef _MULTICAST_H_
#define _MULTICAST_H_
////////////////////////////////////////////////////////////////
#ifdef __cplusplus
extern "C" {
#endif
////////////////////////////////////////////////////////////////
#include "project_def.h"
#include <stdint.h>
////////////////////////////////////////////////////////////////
#if (_USE_MULTICAST_LOOPBACK)
/* Multicast test debug message printout enable */
#define _MULTICAST_DEBUG_

#ifndef TRDP_ETH_DATA_BUF_SIZE
	#define TRDP_ETH_DATA_BUF_SIZE			2048
#endif
////////////////////////////////////////////////////////////////
/* UDP Multicast Loopback test example */
int32_t multicast_loopback(uint8_t sn, uint8_t* buf, uint8_t* multicast_ip, uint16_t multicast_port);

/* UDP Multicast Recv test example */
//int32_t multicast_recv(uint8_t sn, uint8_t* buf, uint8_t* multicast_ip, uint16_t multicast_port); // 210513 disable
#endif // _USE_MULTICAST_LOOPBACK
////////////////////////////////////////////////////////////////
#ifdef __cplusplus
}
#endif
////////////////////////////////////////////////////////////////
#endif /* _MULTICAST_H_ */
