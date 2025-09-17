/*
 * project_def.h
 *
 *  Created on: 2022. 12. 19.
 *      Author: user
 */
#ifndef APPLICATION_USER_MLIB_PROJECT_DEF_H_
#define APPLICATION_USER_MLIB_PROJECT_DEF_H_

#ifdef _ECLIPSE
	#define __packed
#endif


#define PRODUCT_NAME		"COM BOARD"
#define PROJECT_NAME		"BTM"

#define VERSION_MAJOR	1U
#define VERSION_MINOR	0U

#define BUILD_DATE		(__DATE__)				/* Date of Firmware build */
#define BUILD_TIME		(__TIME__)				/* Time of Firmware build */


/* BTM ÀÌÁß°è »ç¿ëÀ¯¹« */
#define BTM_DOUBLE_SYS

//	WIZCHIP CRITICAL SECTION
#define _USE_WIZCHIP_CRIS_SEMAPHORE		1
#define _USE_WIZCHIP_CRIS_MUTEX			0
#define _USE_WIZCHIP_CRIS_VAR			0

#define _USE_DHCP		0

#define _USE_EXTSRAM_FOR_TCMS_ETH			1
#define _USE_EXTSRAM_FOR_DGNS_ETH			1
#define _USE_EXTSRAM_FOR_SYSTEM_LOG			0

// W5300 RECEIVE FUNCTION ?ì™¸ ì²˜ë¦¬ ë³´ì™„
#define _W5300_RECVFROM_FUNC_ADJUST_DATA_READ_SIZE	1

// W5300 FMC ? ê·œ ?¤ì • ?¬ìš© ?¬ë?
#define _W5300_FMC_NEW_SETTING						1

// W5300 ? ê·œ S/W RESET ì²˜ë¦¬ ?¬ìš© ?¬ë?
#define _W5300_NEW_SW_RESET							0

// W5300 ? ê·œ RX/TX BUFFER SIZE ?¤ì • ?¬ìš© ?¬ë?
#define _W5300_NEW_RX_TX_MEM_SIZE_SETTING			1

// W5300 Rx DATA ?„ë½ ì¦ìƒ ê°œì„  ì²˜ë¦¬ ?¬ìš© ?¬ë?
#define _W5300_FIX_RX_DATA_LOSS						1

// test Debug Define
//#define DEBUG	0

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

//	DHCP SERVER IP CHECK ?¬ìš© ?¬ë?
#define _USE_DHCP_SERVER_IP_CHECK		1

//	FLASH???€?¥ëœ MAC ?¬ìš© ?¬ë?
#define _USE_ETHERNET_MAC_SAVED_IN_FLASH	  0
#define WIZCHIP_CRITICAL_EXIT_MODY	/* Eth RX Fifo address read -> Global Interrupt Set */

// Debug Define
#define _USE_FW_UPDATE_BY_RS232
#define _USE_DEBUG_CONSOLE							1
#define RING_BUFF_DISABLE	/* Ring_Buffer Not Used.. */
/* EMMC MUTEX Processing Method Settings (W5300 MUTEX Processing Method Application) */
#define _EMMC_NEW_MUTEX_FUNC

#endif /* APPLICATION_USER_MLIB_PROJECT_DEF_H_ */
