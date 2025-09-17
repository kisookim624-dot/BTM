#ifndef	_IINCHIP_CONF_H_
#define	_IINCHIP_CONF_H_
/**
 * \file    iinchip_conf.h
 * W5300 Configuration & Defintions
 *
 * This file defines some compile options of the W5300 program 
 * and code dependency of a target host system. \n \n
 */
#include "project_def.h"
#include "const.h"

#define BSP_W5300_U13	0x01
#define BSP_W5300_U14	0x02
#define BSP_W5300_U15	0x04
#define	DIAGNOSIS_W5300	BSP_W5300_U14


typedef uint32_t  WIZCHIP_IO_ADDRESS_T;



/**
 * SOCKET count of W5300 
 */
#define	MAX_SOCK_NUM		8U
#define USING_SOCK_NUM		1U

#if 0 // jhkang_20171031
#define ETH_RX_ADDR			SRAM_ADDR + 0
#define ETH_TX_ADDR			SRAM_ADDR + 0x800
#endif

//------------------------------------ For Channel 1 Front --------------------------------------------
#define __DEF_IINCHIP_DIRECT_MODE__     1    /**< Direct address mode */
#define __DEF_IINCHIP_INDIRECT_MODE__   2    /**< Indirect address mode */

/**
 * It is used to decide to W5300 host interface mode. 
 */
#define __DEF_IINCHIP_ADDRESS_MODE__           __DEF_IINCHIP_DIRECT_MODE__
//#define __DEF_IINCHIP_ADDRESS_MODE__         __DEF_IINCHIP_INDIRECT_MODE__

/**
 * Define the base address of W5300 on your target host system.
 */
// A20은 GPIO(PB15)로 할당하여 항상 High 설정.
#define FMC_ADDRESS_W5300_U13		0x60000000U
#define FMC_ADDRESS_W5300_U14		0x60080000U
#define FMC_ADDRESS_W5300_U15 		0x68000000U

#if 0 // TEST U13 대신 U15 사용하기
#define FMC_ADDRESS_W5300_1_TCMS		FMC_ADDRESS_W5300_U15
#define FMC_ADDRESS_W5300_2_TCMS		FMC_ADDRESS_W5300_U14
#define FMC_ADDRESS_W5300_3_DGNS		FMC_ADDRESS_W5300_U13
#else
#define FMC_ADDRESS_W5300_1_TCMS		FMC_ADDRESS_W5300_U13
#define FMC_ADDRESS_W5300_2_TCMS		FMC_ADDRESS_W5300_U14
#define FMC_ADDRESS_W5300_3_DGNS		FMC_ADDRESS_W5300_U15
#endif

#if (DIAGNOSIS_W5300 == BSP_W5300_U13)
	//#define __DEF_IINCHIP_MAP_BASE__	FMC_ADDRESS_W5300_U13	// Ethernet 01(U13)
#endif
#if (DIAGNOSIS_W5300 == BSP_W5300_U14)
	//#define __DEF_IINCHIP_MAP_BASE__	FMC_ADDRESS_W5300_U14	// Ethernet 02(U14)
#endif
#if (DIAGNOSIS_W5300 == BSP_W5300_U15)
	//#define __DEF_IINCHIP_MAP_BASE__	FMC_ADDRESS_W5300_U15	// Ethernet 03(U15, Front)
#endif

//#define FSMC_W5300_ADDRESS	(__DEF_IINCHIP_MAP_BASE__)

#if 0	// Not Used Code
	//#define COMMON_REG_BASE   __DEF_IINCHIP_MAP_BASE__          /**< The base address of COMMON_REG */
	//#define SOCKET_REG_BASE   __DEF_IINCHIP_MAP_BASE__ + 0x0200U /**< The base address of SOCKET_REG */
#endif
#define SOCKET_REG_SIZE    0x40     // SOCKET Regsiter Count per Channel

#define __DEF_C__                  0   /**< Using C code */
#define __DEF_MCU_DEP_INLINE_ASM__ 1   /**< Using inline ASM code */
#define __DEF_MCU_DEP_DMA__        2   /**< Using DMA controller */

/**
 * It define how to access to the intenal TX/RX memory of W5300.
 */
#define __DEF_IINCHIP_BUF_OP__      __DEF_C__

/**
 * Enter a critical section
 */
//	#define IINCHIP_CRITICAL_SECTION_ENTER() { }
//	#define IINCHIP_CRITICAL_SECTION_ENTER() { __disable_irq(); }
#define IINCHIP_CRITICAL_SECTION_ENTER() { __asm volatile ("cpsid i\n"); }

/**
 * Exit a critical section
 */
//	#define IINCHIP_CRITICAL_SECTION_EXIT() { }
//	#define IINCHIP_CRITICAL_SECTION_EXIT() { __enable_irq(); }
#define IINCHIP_CRITICAL_SECTION_EXIT() { __asm volatile ("cpsie i\n"); }


#endif


