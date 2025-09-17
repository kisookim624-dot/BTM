//*****************************************************************************
//
//! \file w5300.h
//! \brief W5300 HAL implement File.
//! \version 1.0.0
//! \date 2015/05/01
//! \par  Revision history
//!       <2015/05/01> 1st Released for integrating with ioLibrary 
//!        Download the latest version directly from GitHub. Please visit the our GitHub repository for ioLibrary.
//!        >> https://github.com/Wiznet/ioLibrary_Driver
//! \author MidnightCow
//! \copyright
//!
//! Copyright (c)  2015, WIZnet Co., LTD.
//! All rights reserved.
//! 
//! Redistribution and use in source and binary forms, with or without 
//! modification, are permitted provided that the following conditions 
//! are met: 
//! 
//!     * Redistributions of source code must retain the above copyright 
//! notice, this list of conditions and the following disclaimer. 
//!     * Redistributions in binary form must reproduce the above copyright
//! notice, this list of conditions and the following disclaimer in the
//! documentation and/or other materials provided with the distribution. 
//!     * Neither the name of the <ORGANIZATION> nor the names of its 
//! contributors may be used to endorse or promote products derived 
//! from this software without specific prior written permission. 
//! 
//! THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
//! AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE 
//! IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
//! ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE 
//! LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR 
//! CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF 
//! SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
//! INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN 
//! CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) 
//! ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF 
//! THE POSSIBILITY OF SUCH DAMAGE.
//
//*****************************************************************************
#include "project_def.h"
#include <stdint.h>
#include "MW_wizchip_conf.h"
#include "MW_socket.h"
#include "cmsis_os2.h"
////////////////////////////////////////////////////////////////
u32 TXMEM_SIZE[MAX_SOCK_NUM];
u32 RXMEM_SIZE[MAX_SOCK_NUM];

#if (_USE_EXTSRAM_FOR_TCMS_ETH)
static uint16_t g_rd __attribute__ ((section(".EXTSRAM")));
#endif

/*****************************************************************************************
	Function name: wait_1ms
	Input		:	cnt; Delay duration = cnt * 1m seconds
	Output	:	non
	Description
	: A delay function for waiting cnt*1m second. This function use wait_1us but the wait_1us
		has some error (not accurate). So if you want exact time delay, please use the Timer.
*****************************************************************************************/
static void wait_1ms(unsigned int cnt)
{
    //osDelayTask(cnt);
    osDelay(cnt);
}

#if _WIZCHIP_ == 5300

#if 0
   extern uint8_t sock_remained_byte[_WIZCHIP_SOCK_NUM_];
   extern uint8_t sock_pack_info[_WIZCHIP_SOCK_NUM_];
#endif

/***********************
 * Basic I/O  Function *
 ***********************/

void WIZCHIP_WRITE(uint32_t AddrSel, uint16_t wb)
{
//#ifdef WIZCHIP_CRITICAL_EXIT_MODY
	//	uint16_t idx1,idx2;
//#else
    WIZCHIP_CRITICAL_ENTER();
    WIZCHIP.CS._select();
//#endif

#if ( (_WIZCHIP_IO_MODE_ == _WIZCHIP_IO_MODE_BUS_DIR_) )
   #if(_WIZCHIP_IO_BUS_WIDTH_ == 8)
      WIZCHIP.IF.BUS._write_data(AddrSel,  (uint8_t)(wb>>8));
      WIZCHIP.IF.BUS._write_data(WIZCHIP_OFFSET_INC(AddrSel,1),(uint8_t)wb);
   #elif(_WIZCHIP_IO_BUS_WIDTH_ == 16)
      WIZCHIP.IF.BUS._write_data(AddrSel,  wb);   
   #else
      #error "Abnoraml _WIZCHIP_IO_BUS_WIDTH_. Should be 8 or 16"
   #endif
#elif ( (_WIZCHIP_IO_MODE_ == _WIZCHIP_IO_MODE_BUS_INDIR_) )
   #if(_WIZCHIP_IO_BUS_WIDTH_ == 8)
      WIZCHIP.IF.BUS._write_data(IDM_AR,                        (uint8_t)(AddrSel >> 8));
      WIZCHIP.IF.BUS._write_data(WIZCHIP_OFFSET_INC(IDM_AR, 1), (uint8_t)AddrSel);
      WIZCHIP.IF.BUS._write_data(IDM_DR, (uint8_t)(wb >> 8));
      WIZCHIP.IF.BUS._write_data(WIZCHIP_OFFSET_INC(IDM_DR, 1), (uint8_t)wb);         
   #elif(_WIZCHIP_IO_BUS_WIDTH_ == 16)
      WIZCHIP.IF.BUS._write_data(IDM_AR, (uint16_t)AddrSel);
      WIZCHIP.IF.BUS._write_data(IDM_DR, wb);
   #else
      #error "Abnoraml _WIZCHIP_IO_BUS_WIDTH_. Should be 8 or 16"
   #endif
#else
   #error "Unknown _WIZCHIP_IO_MODE_ in W5300. !!!"
#endif

//#ifdef WIZCHIP_CRITICAL_EXIT_MODY
#if 0
		for(idx1 = 0U; idx1 < 10U; idx1++)
		{
			for(idx2 = 0U; idx2 < 1U; idx2++)
			{
				;
			}
		}
#endif		
//#else
    WIZCHIP.CS._deselect();
    WIZCHIP_CRITICAL_EXIT();
//#endif
}

uint16_t WIZCHIP_READ(uint32_t AddrSel)
{
	uint16_t ret;

   WIZCHIP_CRITICAL_ENTER();
   WIZCHIP.CS._select();

#if ( (_WIZCHIP_IO_MODE_ == _WIZCHIP_IO_MODE_BUS_DIR_) )
   #if (_WIZCHIP_IO_BUS_WIDTH_ == 8)
      ret = (((uint16_t)WIZCHIP.IF.BUS._read_data(AddrSel)) << 8) | 
            (((uint16_t)WIZCHIP.IF.BUS._read_data(WIZCHIP_OFFSET_INC(AddrSel,1))) & 0x00FF);   
   #elif(_WIZCHIP_IO_BUS_WIDTH_ == 16)
      // MW_wizchip_bus_readdata()
      ret = WIZCHIP.IF.BUS._read_data(AddrSel);
   #else
      #error "Abnoraml _WIZCHIP_IO_BUS_WIDTH_. Should be 8 or 16"
   #endif
#elif ( (_WIZCHIP_IO_MODE_ == _WIZCHIP_IO_MODE_BUS_INDIR_) )
   #if(_WIZCHIP_IO_BUS_WIDTH_ == 8)
      WIZCHIP.IF.BUS._write_data(IDM_AR,                       (uint8_t)(AddrSel >> 8));
      WIZCHIP.IF.BUS._write_data(WIZCHIP_OFFSET_INC(IDM_AR, 1), (uint8_t)AddrSel);
      ret = (((uint16_t)WIZCHIP.IF.BUS._read_data(IDM_DR)) << 8) | 
            (((uint16_t)WIZCHIP.IF.BUS._read_data(WIZCHIP_OFFSET_INC(IDM_DR, 1))) & 0x00FF);
   #elif(_WIZCHIP_IO_BUS_WIDTH_ == 16)
      WIZCHIP.IF.BUS._write_data(IDM_AR, (uint16_t)AddrSel);
      ret = WIZCHIP.IF.BUS._read_data(IDM_DR);
   #else
      #error "Abnoraml _WIZCHIP_IO_BUS_WIDTH_. Should be 8 or 16"
   #endif
#else
   #error "Unknown _WIZCHIP_IO_MODE_ in W5300. !!!"
#endif

    WIZCHIP.CS._deselect();
    WIZCHIP_CRITICAL_EXIT();

    return ret;
}

void MW_Set_TMSR(uint32_t io_base_addr, uint8_t sn,uint8_t tmsr)
{
    uint16_t tmem;
    tmem = WIZCHIP_READ(WIZCHIP_OFFSET_INC(io_base_addr + TMS01R_OFFSET, (sn & 0xFE)));
    if((sn & (uint8_t)0x01) == (uint8_t)0x01) { tmem = (((uint16_t)tmem & 0xFF00) | (((uint16_t)tmsr) & 0x00FF)); }
    //if(sn & 0x01) { tmem = ((tmem & 0xFF00) | (((uint16_t)tmsr) & 0x00FF)); }
    else  { tmem =  (tmem & 0x00FF) | (((uint16_t)tmsr) << 8) ; }
    WIZCHIP_WRITE(WIZCHIP_OFFSET_INC(io_base_addr + TMS01R_OFFSET, (sn & 0xFE)), tmem);
}

   
uint8_t MW_Get_TMSR(uint32_t io_base_addr, uint8_t sn)
{
    if((sn & (uint8_t)0x01) == (uint8_t)0x01) {
    //if(sn & 0x01) {
        return (uint8_t)(WIZCHIP_READ(WIZCHIP_OFFSET_INC(io_base_addr + TMS01R_OFFSET, (sn & 0xFE))) & 0x00FF);
    }
    return (uint8_t)(WIZCHIP_READ(WIZCHIP_OFFSET_INC(io_base_addr + TMS01R_OFFSET, (sn & 0xFE))) >> 8);
}


void MW_Set_RMSR(uint32_t io_base_addr, uint8_t sn,uint8_t rmsr)
{
    uint16_t rmem;
    rmem = WIZCHIP_READ(WIZCHIP_OFFSET_INC(io_base_addr + RMS01R_OFFSET, (sn & 0xFE)));
    if((sn & (uint8_t)0x01) == (uint8_t)0x01) { rmem = ((rmem & 0xFF00) | (((uint16_t)rmsr ) & 0x00FF)); }
    //if(sn & 0x01) { rmem = ((rmem & 0xFF00) | (((uint16_t)rmsr ) & 0x00FF)); }
    else { rmem = ((rmem & 0x00FF) | (((uint16_t)rmsr) << 8)); }
    WIZCHIP_WRITE(WIZCHIP_OFFSET_INC(io_base_addr + RMS01R_OFFSET, (sn & 0xFE)), rmem);
}

uint8_t MW_Get_RMSR(uint32_t io_base_addr, uint8_t sn)
{
    if((sn & (uint8_t)0x01) == (uint8_t)0x01) {
    //if(sn & 0x01) {
        return (uint8_t)(WIZCHIP_READ(WIZCHIP_OFFSET_INC(io_base_addr + RMS01R_OFFSET, (sn & 0xFE))) & 0x00FF);
    }
    return (uint8_t)(WIZCHIP_READ(WIZCHIP_OFFSET_INC(io_base_addr + RMS01R_OFFSET, (sn & 0xFE))) >> 8);
}

uint32_t MW_Get_Sn_TX_FSR(uint32_t io_base_addr, uint8_t sn)
{
    uint32_t free_tx_size = 0;
    uint32_t free_tx_size1 = 1;
    while(1)
    {
        free_tx_size = (((uint32_t)WIZCHIP_READ(MW_Sn_TX_FSR(io_base_addr, sn))) << 16) |
                       (((uint32_t)WIZCHIP_READ(WIZCHIP_OFFSET_INC(MW_Sn_TX_FSR(io_base_addr, sn), 2))) & 0x0000FFFF);                           // read
        if(free_tx_size == free_tx_size1) { break; }  // if first == sencond, Sn_TX_FSR value is valid.
        free_tx_size1 = free_tx_size;                 // save second value into first
    }
    return free_tx_size;
}

uint32_t MW_Get_Sn_RX_RSR(void *p_socket_h_param, uint8_t sn)
{
    uint32_t received_rx_size = 0;
    uint32_t received_rx_size1 = 1;
    SOCKET_INFO_T *p_socket_h;
    p_socket_h = (SOCKET_INFO_T *) p_socket_h_param;

    while(1)
    {
        received_rx_size = (((uint32_t)WIZCHIP_READ(MW_Sn_RX_RSR(p_socket_h->io_base_addr, sn))) << 16) |
                           (((uint32_t)WIZCHIP_READ(WIZCHIP_OFFSET_INC(MW_Sn_RX_RSR(p_socket_h->io_base_addr, sn), 2))) & 0x0000FFFF);
        if(received_rx_size == received_rx_size1) { break; }
        received_rx_size1 = received_rx_size;                                      // if first == sencond, Sn_RX_RSR value is valid.
    }                                                                             // save second value into first
    return (received_rx_size + (uint32_t)((p_socket_h->sock_pack_info[sn] & 0x02) ? 1 : 0));
}

void MW_wiz_send_data(void *p_socket_h_param, uint8_t sn, uint8_t *wizdata, uint32_t len)
{
    uint32_t i = 0;
    SOCKET_INFO_T *p_socket_h;
    p_socket_h = (SOCKET_INFO_T *) p_socket_h_param;

    if(len == 0u) { return; }

#if (_W5300_FIX_RX_DATA_LOSS)
    osDelay(1);
#endif

#if 0
#ifdef WIZCHIP_CRITICAL_EXIT_MODY
	WIZCHIP_CRITICAL_ENTER();	/* Global Interrupt Disable */
	WIZCHIP.CS._select();
#endif
#endif

    for(i = 0; i < len ; i += 2u) {
        MW_Set_Sn_TX_FIFOR(p_socket_h->io_base_addr, sn, (((uint16_t)wizdata[i]) << 8) | (((uint16_t)wizdata[i + 1]) & 0x00FF))
    }
#if 0

#ifdef WIZCHIP_CRITICAL_EXIT_MODY	/* Global Interrupt Enable */
    WIZCHIP.CS._deselect();
    WIZCHIP_CRITICAL_EXIT();
#endif

#endif
}

void MW_wiz_recv_data(void *p_socket_h_param, uint8_t sn, uint8_t *wizdata, uint32_t len)
{
    uint16_t		rd = 0;
    uint32_t		i = 0;
    SOCKET_INFO_T*	p_socket;
#if (_W5300_FIX_RX_DATA_LOSS)
	uint8_t	interval = 0U;
#endif

    if(len == 0u) { return; }

#ifdef WIZCHIP_CRITICAL_EXIT_MODY
	WIZCHIP_CRITICAL_ENTER();	/* Global Interrupt Disable */
	WIZCHIP.CS._select();
#endif
    p_socket = (SOCKET_INFO_T *) p_socket_h_param;

	for(i = 0; i < len; i++)
	{
		if((i & (uint32_t)0x01) == 0u)
		{
#if (_W5300_FIX_RX_DATA_LOSS)
			if (interval == 0)	{	interval = 10; osDelay(1);	}
			else				{	interval --;				}
#endif
            rd = (uint16_t)MW_Get_Sn_RX_FIFOR(p_socket->io_base_addr, sn);
            wizdata[i] = (uint8_t)(rd >> 8);

#if (_USE_EXTSRAM_FOR_TCMS_ETH)
            do { g_rd = rd; } while(g_rd != rd);
		#ifdef DEBUG
			p_socket->rx_fifo_read_size[sn] += 2;
		#endif
#endif
        }
        else { wizdata[i] = (uint8_t)rd; } // For checking the memory access violation
    }
    p_socket->sock_remained_byte[sn] = (uint8_t)rd; // back up the remaind fifo byte.
    
#ifdef WIZCHIP_CRITICAL_EXIT_MODY	/* Global Interrupt Enable */
	WIZCHIP.CS._deselect();
	WIZCHIP_CRITICAL_EXIT();
#endif    
}

void MW_wiz_recv_ignore(void *p_socket_h_param, uint8_t sn, uint32_t len)
{
    uint32_t i = 0;
    SOCKET_INFO_T *p_socket_h;
    p_socket_h = (SOCKET_INFO_T *) p_socket_h_param;

    for(i = 0; i < len; i += 2u) { MW_Get_Sn_RX_FIFOR(p_socket_h->io_base_addr, sn); }
}

#if 1 // 210429, from old w5300 driver
/* Internal memory operation */
 
u8 MW_sysinit(WIZCHIP_IO_ADDRESS_T baseAddr, u8* tx_size, u8* rx_size)
{
    u16 i, ssum = 0, rsum = 0;
    u32 mem_cfg = 0;

    for (i = 0; i < (u16)_WIZCHIP_SOCK_NUM_; i++) // MAX_SOCK_NUM
    {
        if (tx_size[i] > 64u)
        {
            //PRINTF_ERROR("Illegal Channel(%d) TX Memory Size.\n", i);
            return 0;
        }
        if (rx_size[i] > 64u)
        {
            //PRINTF_ERROR("Illegal Channel(%d) RX Memory Size.\n", i);
            return 0;
        }
        ssum += (u16)tx_size[i];
        rsum += (u16)rx_size[i];

		TXMEM_SIZE[i] = ((u32)tx_size[i]) << 10;  // * 1024(1kbyte)
		RXMEM_SIZE[i] = ((u32)rx_size[i]) << 10;
    }

    if (((ssum % 8u) != 0u) || ((ssum + rsum) != 128u) )
    //if ((ssum % 8u) || ((ssum + rsum) != 128u) ) // 8�� �����?�ƴϰų� �ۼ��� ���ļ� 128 �ƴϸ�
    {
        //PRINTF_ERROR("Illegal Memory Allocation\n");
        return 0;
    }

    IINCHIP_WRITE(baseAddr + TMS01R_OFFSET,((u16)tx_size[0] << 8) | (u16)tx_size[1]); // Tx internal memory size setting
    IINCHIP_WRITE(baseAddr + TMS23R_OFFSET,((u16)tx_size[2] << 8) | (u16)tx_size[3]);
    IINCHIP_WRITE(baseAddr + TMS45R_OFFSET,((u16)tx_size[4] << 8) | (u16)tx_size[5]);
    IINCHIP_WRITE(baseAddr + TMS67R_OFFSET,((u16)tx_size[6] << 8) | (u16)tx_size[7]);
   
    IINCHIP_WRITE(baseAddr + RMS01R_OFFSET,((u16)rx_size[0] << 8) | (u16)rx_size[1]); // Rx internal memory size setting
    IINCHIP_WRITE(baseAddr + RMS23R_OFFSET,((u16)rx_size[2] << 8) | (u16)rx_size[3]);
    IINCHIP_WRITE(baseAddr + RMS45R_OFFSET,((u16)rx_size[4] << 8) | (u16)rx_size[5]);
    IINCHIP_WRITE(baseAddr + RMS67R_OFFSET,((u16)rx_size[6] << 8) | (u16)rx_size[7]);

    for (i = 0; i < (ssum / 8u); i++)
    {
        mem_cfg <<= 1;
        mem_cfg |= 1u;
    }

    IINCHIP_WRITE(baseAddr + MTYPER_OFFSET, mem_cfg); // Tx memory type setting

/*
#if 1
    PRINTF("Total TX Memory Size = %dKB\n", ssum);
    PRINTF("Total RX Memory Size = %dKB\n", rsum);
    PRINTF("Ch :  TX SIZE   :  RECV SIZE\n");
    PRINTF("%02d : %07d KB : %07d KB \n", 0, (u8)(IINCHIP_READ(baseAddr + TMS01R_OFFSET) >> 8), (u8)(IINCHIP_READ(baseAddr + RMS01R_OFFSET) >> 8));
    PRINTF("%02d : %07d KB : %07d KB \n", 1, (u8) IINCHIP_READ(baseAddr + TMS01R_OFFSET)      , (u8) IINCHIP_READ(baseAddr + RMS01R_OFFSET));
    PRINTF("%02d : %07d KB : %07d KB \n", 2, (u8)(IINCHIP_READ(baseAddr + TMS23R_OFFSET) >> 8), (u8)(IINCHIP_READ(baseAddr + RMS23R_OFFSET) >> 8));
    PRINTF("%02d : %07d KB : %07d KB \n", 3, (u8) IINCHIP_READ(baseAddr + TMS23R_OFFSET)      , (u8) IINCHIP_READ(baseAddr + RMS23R_OFFSET));
    PRINTF("%02d : %07d KB : %07d KB \n", 4, (u8)(IINCHIP_READ(baseAddr + TMS45R_OFFSET) >> 8), (u8)(IINCHIP_READ(baseAddr + RMS45R_OFFSET) >> 8));
    PRINTF("%02d : %07d KB : %07d KB \n", 5, (u8) IINCHIP_READ(baseAddr + TMS45R_OFFSET)      , (u8) IINCHIP_READ(baseAddr + RMS45R_OFFSET));
    PRINTF("%02d : %07d KB : %07d KB \n", 6, (u8)(IINCHIP_READ(baseAddr + TMS67R_OFFSET) >> 8), (u8)(IINCHIP_READ(baseAddr + RMS67R_OFFSET) >> 8));
    PRINTF("%02d : %07d KB : %07d KB \n", 7, (u8) IINCHIP_READ(baseAddr + TMS67R_OFFSET)      , (u8) IINCHIP_READ(baseAddr + RMS67R_OFFSET));
    PRINTF("MTYPER=%04x\n", IINCHIP_READ(baseAddr + MTYPER_OFFSET));
#endif
*/
	//setRTR(9);
	/*
	1 ������ : 0.1s ���� 
	2 ������ : 0.2s ���� 
	3 ������ : 0.4s ����
	4 ������ : 0.8s ����
	5 ������ : 1.6s ����
	6 ������ : 3.2s ����
	7 ������ : 6.4s ����
	8 ������ : 12.8s ����
	9 ������ : 25.8s ����
	10 ������ : 51.2s ����
	11 ������ : 102.4s ����

	 1.4ms(1st) + 2.8ms(2nd) + 3.6ms(3rd) + 7.2ms(4th) + 14.4ms(5th) + 28.4ms(6th) + 56.8ms(7th) + 103.6ms(8th) + 204.2ms(9th) = 4214ms ���Ŀ� Ÿ�Ӿƿ��� �߻��Ͽ� �մϴ�.
	*/
	//setRCR(2);
    return 1;
}
#endif // 1

u32   getIINCHIP_TxMAX(u8 s)
{
   return TXMEM_SIZE[s];
}

u32   getIINCHIP_RxMAX(u8 s)
{
   return RXMEM_SIZE[s];
}

/*****************************************************************************************
	Function name: wait_10ms
	Input		:	cnt; Delay duration = cnt * 10m seconds
	Output	:	non
	Description
	: A delay function for waiting cnt*10m second. This function use wait_1ms but the wait_1ms
		has some error (not accurate more than wait_1us). So if you want exact time delay,
		please use the Timer.
*****************************************************************************************/
void wait_10ms(unsigned int cnt)
{
	unsigned int i;
	for (i = 0; i < cnt; i++) wait_1ms(10);
}


/* Initialization & Interrupt request routine */
#endif

