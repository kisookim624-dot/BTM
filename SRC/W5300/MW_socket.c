//*****************************************************************************
//
//! \file socket.c
//! \brief SOCKET APIs Implements file.
//! \details SOCKET APIs like as Berkeley Socket APIs. 
//! \version 1.0.3
//! \date 2013/10/21
//! \par  Revision history
//!       <2015/02/05> Notice
//!        The version history is not updated after this point.
//!        Download the latest version directly from GitHub. Please visit the our GitHub repository for ioLibrary.
//!        >> https://github.com/Wiznet/ioLibrary_Driver
//!       <2014/05/01> V1.0.3. Refer to M20140501
//!         1. Implicit type casting -> Explicit type casting.
//!         2. replace 0x01 with PACK_REMAINED in recvfrom()
//!         3. Validation a destination ip in connect() & sendto():
//!            It occurs a fatal error on converting unint32 address if uint8* addr parameter is not aligned by 4byte address.
//!            Copy 4 byte addr value into temporary uint32 variable and then compares it.
//!       <2013/12/20> V1.0.2 Refer to M20131220
//!                    Remove Warning.
//!       <2013/11/04> V1.0.1 2nd Release. Refer to "20131104".
//!                    In sendto(), Add to clear timeout interrupt status (Sn_IR_TIMEOUT)
//!       <2013/10/21> 1st Release
//! \author MidnightCow
//! \copyright
//!
//! Copyright (c)  2013, WIZnet Co., LTD.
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
#include "stdint.h"
#include "MW_socket.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
////////////////////////////////////////////////////////////////
#define CHECK_SOCKNUM()   \
    do{                    \
        if(sn > _WIZCHIP_SOCK_NUM_) { return SOCKERR_SOCKNUM; }   \
    }while(0);             \

#define MW_CHECK_SOCKMODE(IoBaseAddr, mode)  \
    do{                     \
        if((MW_Get_Sn_MR(IoBaseAddr, sn) & 0x0Fu) != mode) { return SOCKERR_SOCKMODE; }  \
    }while(0);

#define MW_CHECK_SOCKINIT(IoBaseAddr)   \
    do{                     \
        if((MW_Get_Sn_SR(IoBaseAddr, sn) != SOCK_INIT)) { return SOCKERR_SOCKINIT; } \
    }while(0);

#define CHECK_SOCKDATA()   \
    do{                     \
        if(len == 0) { return SOCKERR_DATALEN; }   \
    }while(0);              \

int8_t MW_socket(SOCKET_INFO_T *p_socket_h, uint8_t sn, uint8_t protocol, uint16_t port, uint8_t flag)
{
    CHECK_SOCKNUM();

    switch(protocol)
    {
        case Sn_MR_TCP:
        {
            //M20150601 : Fixed the warning - taddr will never be NULL
            /*
            uint8_t taddr[4];
            getSIPR(taddr);
            */
            uint32_t taddr;
            MW_Get_SIPR(p_socket_h->io_base_addr, (uint8_t*)&taddr);
            if(taddr == 0u) { return SOCKERR_SOCKINIT; }
            break;
         }

         case Sn_MR_UDP:
         case Sn_MR_MACRAW:
         case Sn_MR_IPRAW:
         break;

    #if ( _WIZCHIP_ < 5200 )
         case Sn_MR_PPPoE:
             break;
    #endif
         default :
             return SOCKERR_SOCKMODE;
    }
    //M20150601 : For SF_TCP_ALIGN & W5300
    //if((flag & 0x06) != 0) return SOCKERR_SOCKFLAG;
    if((flag & (uint8_t)0x04) != 0u) { return SOCKERR_SOCKFLAG; }
#if _WIZCHIP_ == 5200
    if((flag & (uint8_t)0x10) != 0u) { return SOCKERR_SOCKFLAG; }
#endif
	   
    if(flag != 0u)
    {
        switch(protocol)
        {
            case (uint8_t)Sn_MR_TCP:
            //M20150601 :  For SF_TCP_ALIGN & W5300
            #if _WIZCHIP_ == 5300
                if((flag & (uint8_t)(SF_TCP_NODELAY | SF_IO_NONBLOCK | SF_TCP_ALIGN)) == 0u) { return SOCKERR_SOCKFLAG; }
            #else
                if((flag & (SF_TCP_NODELAY|SF_IO_NONBLOCK))==0) { return SOCKERR_SOCKFLAG; }
            #endif
                break;

            case (uint8_t)Sn_MR_UDP:
                if(flag & SF_IGMP_VER2) // 210513 multicast, Note) Sn_MR �� MC bit�� MULTI = 1, UDP �� ���� ��ȿ
                {
                    if((flag & (uint8_t)SF_MULTI_ENABLE) == 0u) { return SOCKERR_SOCKFLAG; }
                }
            #if _WIZCHIP_ == 5500
                if(flag & SF_UNI_BLOCK)
                {
                    if((flag & (uint8_t)SF_MULTI_ENABLE) == 0u) { return SOCKERR_SOCKFLAG; }
                }
            #endif
                break;

            default:
                break;
        }
    }
    MW_close(p_socket_h, sn);
    //M20150601
#if _WIZCHIP_ == 5300
    MW_Set_Sn_MR(p_socket_h->io_base_addr, sn, ((protocol | (flag & 0xF0u))) | (((flag & 0x02u)) << 7) );
#else
    setSn_MR(sn, (protocol | (flag & 0xF0)));
#endif
    if(port == 0u)
    //if(!port)
    {
        port = p_socket_h->sock_any_port++;
        if(p_socket_h->sock_any_port == 0xFFF0u) { p_socket_h->sock_any_port = SOCK_ANY_PORT_NUM; }
    }
    MW_Set_Sn_PORT(p_socket_h->io_base_addr, sn, port);
    MW_Set_Sn_CR(p_socket_h->io_base_addr, sn, Sn_CR_OPEN);
    while(MW_Get_Sn_CR(p_socket_h->io_base_addr, sn)) { ; }
    //A20150401 : For release the previous sock_io_mode
    p_socket_h->sock_io_mode &= ~(1 <<sn);
    //
    p_socket_h->sock_io_mode |= ((flag & SF_IO_NONBLOCK) << sn);
    p_socket_h->sock_is_sending &= ~(1 << sn);
    p_socket_h->sock_remained_size[sn] = 0;
    //M20150601 : repalce 0 with PACK_COMPLETED
    //sock_pack_info[sn] = 0;
    p_socket_h->sock_pack_info[sn] = PACK_COMPLETED;
    //
    while(MW_Get_Sn_SR(p_socket_h->io_base_addr, sn) == SOCK_CLOSED) { ; }

#if (_TRDP_ETH_ACTIVE_STANDBY)
    p_socket_h->status[sn] = SOCK_STATUS_CREATED;
#endif

    return (int8_t)sn;
}	   

int8_t MW_close(SOCKET_INFO_T *p_socket_h, uint8_t sn)
{
	//PRINTF_NET("U%d:SOCKET:CLOSE:Sn=%d\n", p_socket_h->w5300_id, sn);

	CHECK_SOCKNUM();
//A20160426 : Applied the erratum 1 of W5300
#if (_WIZCHIP_ == 5300)
    //M20160503 : Wrong socket parameter. s -> sn
    //if( ((getSn_MR(s)& 0x0F) == Sn_MR_TCP) && (getSn_TX_FSR(s) != getSn_TxMAX(s)) ) 
    if( ((MW_Get_Sn_MR(p_socket_h->io_base_addr, sn)& 0x0Fu) == Sn_MR_TCP) && (MW_Get_Sn_TX_FSR(p_socket_h->io_base_addr, sn) != MW_Get_Sn_TxMAX(p_socket_h->io_base_addr, sn)) )
    { 
        uint8_t destip[4] = {0, 0, 0, 1};
        // TODO
        // You can wait for completing to sending data;
        // wait about 1 second;
        // if you have completed to send data, skip the code of erratum 1
        // ex> wait_1s();
        //     if (getSn_TX_FSR(s) == getSn_TxMAX(s)) continue;
        // 
        //M20160503 : The w_socket() of w_close() calls w_close() itself again. It occures a infinite loop - w_close()->w_socket()->w_close()->w_socket()-> ~
        //w_socket(s,Sn_MR_UDP,0x3000,0);
        //sendto(s,destip,1,destip,0x3000); // send the dummy data to an unknown destination(0.0.0.1).
        MW_Set_Sn_MR(p_socket_h->io_base_addr, sn,Sn_MR_UDP);
        MW_Set_Sn_PORTR(p_socket_h->io_base_addr, sn, 0x3000u);
        MW_Set_Sn_CR(p_socket_h->io_base_addr, sn, Sn_CR_OPEN);
        while(MW_Get_Sn_CR(p_socket_h->io_base_addr, sn) != 0) { ; }
        while(MW_Get_Sn_SR(p_socket_h->io_base_addr, sn) != SOCK_UDP) { ; }
        MW_sendto(p_socket_h, sn, destip, 1, destip, 0x3000u); // send the dummy data to an unknown destination(0.0.0.1).
    };   
#endif 
    MW_Set_Sn_CR(p_socket_h->io_base_addr, sn, Sn_CR_CLOSE);
    /* wait to process the command... */
    while( MW_Get_Sn_CR(p_socket_h->io_base_addr, sn) ) { ; }
    /* clear all interrupt of the socket. */
    MW_Set_Sn_IR(p_socket_h->io_base_addr, sn, 0xFFu);
    //A20150401 : Release the sock_io_mode of socket n.
    p_socket_h->sock_io_mode &= ~(1 << sn);
    //
    p_socket_h->sock_is_sending &= ~(1 << sn);
    p_socket_h->sock_remained_size[sn] = 0u;
    p_socket_h->sock_pack_info[sn] = 0u;
    while(MW_Get_Sn_SR(p_socket_h->io_base_addr, sn) != SOCK_CLOSED) { ; }

#if (_TRDP_ETH_ACTIVE_STANDBY)
    p_socket_h->status[sn] = SOCK_STATUS_CLOSED;
#endif

    return SOCK_OK;
}

int8_t MW_listen(SOCKET_INFO_T *p_socket_h, uint8_t sn)
{
    CHECK_SOCKNUM();
    MW_CHECK_SOCKMODE(p_socket_h->io_base_addr, Sn_MR_TCP);
    MW_CHECK_SOCKINIT(p_socket_h->io_base_addr);
    MW_Set_Sn_CR(p_socket_h->io_base_addr, sn, Sn_CR_LISTEN);
    while(MW_Get_Sn_CR(p_socket_h->io_base_addr, sn)) { ; }
    while(MW_Get_Sn_SR(p_socket_h->io_base_addr, sn) != SOCK_LISTEN)
    {
        MW_close(p_socket_h, sn);
        return SOCKERR_SOCKCLOSED;
    }

#if (_TRDP_ETH_ACTIVE_STANDBY)
    p_socket_h->status[sn] = SOCK_STATUS_LISTENED;
#endif

    return SOCK_OK;
}


int8_t MW_connect(SOCKET_INFO_T *p_socket_h, uint8_t sn, uint8_t * addr, uint16_t port)
{
    CHECK_SOCKNUM();
    MW_CHECK_SOCKMODE(p_socket_h->io_base_addr, Sn_MR_TCP);
    MW_CHECK_SOCKINIT(p_socket_h->io_base_addr);
    //M20140501 : For avoiding fatal error on memory align mismatched
    //if( *((uint32_t*)addr) == 0xFFFFFFFF || *((uint32_t*)addr) == 0) return SOCKERR_IPINVALID;
    {
        uint32_t taddr;
        taddr = ((uint32_t)addr[0] & 0x000000FFu);
        taddr = (taddr << 8) + ((uint32_t)addr[1] & 0x000000FFu);
        taddr = (taddr << 8) + ((uint32_t)addr[2] & 0x000000FFu);
        taddr = (taddr << 8) + ((uint32_t)addr[3] & 0x000000FFu);
        if( (taddr == 0xFFFFFFFFu) || (taddr == 0u)) { return SOCKERR_IPINVALID; }
    }
    //
	
    if(port == 0u) { return SOCKERR_PORTZERO; }
    MW_Set_Sn_DIPR(p_socket_h->io_base_addr, sn, addr);
    MW_Set_Sn_DPORT(p_socket_h->io_base_addr, sn, port);
    MW_Set_Sn_CR(p_socket_h->io_base_addr, sn, Sn_CR_CONNECT);
    while(MW_Get_Sn_CR(p_socket_h->io_base_addr, sn)) { ; }
    if(p_socket_h->sock_io_mode & (1u << sn)) { return SOCK_BUSY; }
    while(MW_Get_Sn_SR(p_socket_h->io_base_addr, sn) != SOCK_ESTABLISHED)
    {
        if (MW_Get_Sn_IR(p_socket_h->io_base_addr, sn) & Sn_IR_TIMEOUT)
        {
            MW_Set_Sn_IR(p_socket_h->io_base_addr, sn, Sn_IR_TIMEOUT);
            return SOCKERR_TIMEOUT;
        }

        if (MW_Get_Sn_SR(p_socket_h->io_base_addr, sn) == SOCK_CLOSED)
        {
            return SOCKERR_SOCKCLOSED;
        }
    }
   
    return SOCK_OK;
}

int8_t MW_disconnect(SOCKET_INFO_T *p_socket_h, uint8_t sn)
{
    CHECK_SOCKNUM();
    MW_CHECK_SOCKMODE(p_socket_h->io_base_addr, Sn_MR_TCP);
    MW_Set_Sn_CR(p_socket_h->io_base_addr, sn, Sn_CR_DISCON);
    /* wait to process the command... */
    while(MW_Get_Sn_CR(p_socket_h->io_base_addr, sn)) { ; }
    p_socket_h->sock_is_sending &= ~(1u << sn);
    if(p_socket_h->sock_io_mode & (1u << sn)) { return SOCK_BUSY; }
    while(MW_Get_Sn_SR(p_socket_h->io_base_addr, sn) != SOCK_CLOSED)
    {
        if(MW_Get_Sn_IR(p_socket_h->io_base_addr, sn) & Sn_IR_TIMEOUT)
        {
            MW_close(p_socket_h, sn);
            return SOCKERR_TIMEOUT;
        }
    }
    return SOCK_OK;
}

int32_t MW_send(SOCKET_INFO_T *p_socket_h, uint8_t sn, uint8_t * buf, uint16_t len)
{
    uint8_t tmp = 0;
    uint16_t freesize = 0;
   
    CHECK_SOCKNUM();
    MW_CHECK_SOCKMODE(p_socket_h->io_base_addr, Sn_MR_TCP);
    CHECK_SOCKDATA();
    tmp = MW_Get_Sn_SR(p_socket_h->io_base_addr, sn);
    if((tmp != SOCK_ESTABLISHED) && (tmp != SOCK_CLOSE_WAIT)) {
    	//PRINTF_ERROR("U%d:SEND ERROR: sn=%d,socketStatus=%s\n",p_socket_h->w5300_id, sn, SN_SR_STR(tmp));
    	return SOCKERR_SOCKSTATUS;
    }
    if( p_socket_h->sock_is_sending & (1u << sn) )
    {
        tmp = MW_Get_Sn_IR(p_socket_h->io_base_addr, sn);
        if(tmp & Sn_IR_SENDOK)
        {
            MW_Set_Sn_IR(p_socket_h->io_base_addr, sn, Sn_IR_SENDOK);
            //M20150401 : Typing Error
            //#if _WZICHIP_ == 5200
        #if _WIZCHIP_ == 5200
            if(getSn_TX_RD(sn) != sock_next_rd[sn])
            {
                setSn_CR(sn,Sn_CR_SEND);
                while(getSn_CR(sn));
                return SOCK_BUSY;
            }
         #endif
            p_socket_h->sock_is_sending &= ~(1u << sn);
        }
        else if(tmp & Sn_IR_TIMEOUT)
        {
            MW_close(p_socket_h, sn);
            return SOCKERR_TIMEOUT;
        }
        else  { return SOCK_BUSY; } 
    }
    freesize = MW_Get_Sn_TxMAX(p_socket_h->io_base_addr, sn);
    if (len > freesize) { len = freesize; } // check size not to exceed MAX size.
    while(1)
    {
        freesize = MW_Get_Sn_TX_FSR(p_socket_h->io_base_addr, sn);
        tmp = MW_Get_Sn_SR(p_socket_h->io_base_addr, sn);
        if ((tmp != SOCK_ESTABLISHED) && (tmp != SOCK_CLOSE_WAIT))
        {
        	//PRINTF_ERROR("U%d:SEND ERROR:CLOSE SOCKET: sn=%d,socketStatus=%s\n",p_socket_h->w5300_id, sn, SN_SR_STR(tmp));
        	MW_close(p_socket_h, sn);
          return SOCKERR_SOCKSTATUS;
        }
        if( (p_socket_h->sock_io_mode & (1u << sn)) && (len > freesize) ) { return SOCK_BUSY; }
        if(len <= freesize) { break; }
    }
    MW_wiz_send_data(p_socket_h, sn, buf, len);
#if _WIZCHIP_ == 5200
    sock_next_rd[sn] = getSn_TX_RD(sn) + len;
#endif

#if _WIZCHIP_ == 5300
    MW_Set_Sn_TX_WRSR(p_socket_h->io_base_addr, sn, len);
#endif
   
    MW_Set_Sn_CR(p_socket_h->io_base_addr, sn, Sn_CR_SEND);
    /* wait to process the command... */
    while(MW_Get_Sn_CR(p_socket_h->io_base_addr, sn)) { ; }
    p_socket_h->sock_is_sending |= (1u << sn);
    //M20150409 : Explicit Type Casting
    //return len;
    return (int32_t)len;
}


int32_t MW_recv(SOCKET_INFO_T *p_socket_h, uint8_t sn, uint8_t * buf, uint16_t len)
{
    uint8_t  tmp = 0u;
    uint16_t recvsize = 0u;
//A20150601 : For integarating with W5300
#if _WIZCHIP_ == 5300
    uint8_t head[2];
    uint16_t mr;
#endif

//
    CHECK_SOCKNUM();
    MW_CHECK_SOCKMODE(p_socket_h->io_base_addr, Sn_MR_TCP);
    CHECK_SOCKDATA();
   
    recvsize = MW_Get_Sn_RxMAX(p_socket_h->io_base_addr, sn);
    if(recvsize < len) { len = recvsize; }
      
//A20150601 : For Integrating with W5300
#if _WIZCHIP_ == 5300
    //sock_pack_info[sn] = PACK_COMPLETED;    // for clear      
    if(p_socket_h->sock_remained_size[sn] == 0u)
    {
#endif
//
        while(1)
        {
            recvsize = MW_Get_Sn_RX_RSR(p_socket_h, sn);
            tmp = MW_Get_Sn_SR(p_socket_h->io_base_addr, sn);
            if (tmp != SOCK_ESTABLISHED)
            {
                if(tmp == SOCK_CLOSE_WAIT)
                {
                    if(recvsize != 0u) { break; }
                    else if(MW_Get_Sn_TX_FSR(p_socket_h->io_base_addr, sn) == MW_Get_Sn_TxMAX(p_socket_h->io_base_addr, sn))
                    {
                        MW_close(p_socket_h, sn);
                        //PRINTF_ERROR("U%d:SOCKET:CLOSED:Sn=%d,SR=SOCK_CLOSE_WAIT,RxS=%d,TxFreeS=%d,TxMAX=%d\n",p_socket_h->w5300_id, sn, recvsize,
                        //MW_Get_Sn_TX_FSR(p_socket_h->io_base_addr, sn),MW_Get_Sn_TxMAX(p_socket_h->io_base_addr, sn));
                        return SOCKERR_SOCKSTATUS;
                    }
                }
                else
                {
                	MW_close(p_socket_h, sn);
                	/*
                	PRINTF_ERROR("U%d:SOCKET:CLOSED:Sn=%d,SR=%d,RxS=%d,TxFreeS=%d,TxMAX=%d\n",
        					p_socket_h->w5300_id, sn, tmp, recvsize,
									MW_Get_Sn_TX_FSR(p_socket_h->io_base_addr, sn),
									MW_Get_Sn_TxMAX(p_socket_h->io_base_addr, sn));
                  */
                  return SOCKERR_SOCKSTATUS;
                }
            }
            if((p_socket_h->sock_io_mode & (1u << sn)) && (recvsize == 0u)) { return SOCK_BUSY; }
            if(recvsize != 0u) { break; }
        };
#if _WIZCHIP_ == 5300
    }
#endif

//A20150601 : For integrating with W5300
#if _WIZCHIP_ == 5300
    if((p_socket_h->sock_remained_size[sn] == 0u) || (MW_Get_Sn_MR(p_socket_h->io_base_addr, sn) & Sn_MR_ALIGN))
    {
        mr = MW_Get_MR(p_socket_h->io_base_addr);
        if((MW_Get_Sn_MR(p_socket_h->io_base_addr, sn) & Sn_MR_ALIGN) == 0u)
        {
            MW_wiz_recv_data(p_socket_h, sn, head, 2u);
            if(mr & MR_FS) {
                recvsize = (((uint16_t)head[1]) << 8) | ((uint16_t)head[0]);
            }
            else {
                recvsize = (((uint16_t)head[0]) << 8) | ((uint16_t)head[1]);
            }
            p_socket_h->sock_pack_info[sn] = PACK_FIRST;
        }
        p_socket_h->sock_remained_size[sn] = recvsize;
    }
    if(len > p_socket_h->sock_remained_size[sn]) { len = p_socket_h->sock_remained_size[sn]; }
    recvsize = len;   
    if(p_socket_h->sock_pack_info[sn] & PACK_FIFOBYTE)
    {
        *buf = p_socket_h->sock_remained_byte[sn];
        buf++;
        p_socket_h->sock_pack_info[sn] &= ~(PACK_FIFOBYTE);
        recvsize -= 1;
        p_socket_h->sock_remained_size[sn] -= 1u;
    }
    if(recvsize != 0u)
    {
        MW_wiz_recv_data(p_socket_h, sn, buf, recvsize);
        MW_Set_Sn_CR(p_socket_h->io_base_addr, sn,Sn_CR_RECV);
        while(MW_Get_Sn_CR(p_socket_h->io_base_addr, sn)) { ; }
    }
    p_socket_h->sock_remained_size[sn] -= recvsize;
    if(p_socket_h->sock_remained_size[sn] != 0u)
    {
    	p_socket_h->sock_pack_info[sn] |= PACK_REMAINED;
        if(recvsize & 0x1) { p_socket_h->sock_pack_info[sn] |= PACK_FIFOBYTE; }
    }
    else  { p_socket_h->sock_pack_info[sn] = PACK_COMPLETED; }
    if(MW_Get_Sn_MR(p_socket_h->io_base_addr, sn) & Sn_MR_ALIGN) { p_socket_h->sock_remained_size[sn] = 0u; }
   //len = recvsize;
#else   
    if(recvsize < len) { len = recvsize; }
    MW_wiz_recv_data(sn, buf, len);
    setSn_CR(sn,Sn_CR_RECV);
    while(getSn_CR(sn));
#endif
     
    //M20150409 : Explicit Type Casting
    //return len;
    return (int32_t)len;
}

int32_t MW_sendto(SOCKET_INFO_T *p_socket_h, uint8_t sn, uint8_t * buf, uint16_t len, uint8_t * addr, uint16_t port)
{
    uint8_t tmp = 0u;
    uint16_t freesize = 0u;
    uint32_t taddr;

    CHECK_SOCKNUM();
    switch(MW_Get_Sn_MR(p_socket_h->io_base_addr, sn) & 0x0Fu)
    {
        case Sn_MR_UDP:
        case Sn_MR_MACRAW:
//         break;
//   #if ( _WIZCHIP_ < 5200 )
        case Sn_MR_IPRAW:
            break;
//   #endif

        default:
            return SOCKERR_SOCKMODE;
    }
    CHECK_SOCKDATA();

    taddr = ((uint32_t)addr[0]) & 0x000000FFu;
    taddr = (taddr << 8) + ((uint32_t)addr[1] & 0x000000FFu);
    taddr = (taddr << 8) + ((uint32_t)addr[2] & 0x000000FFu);
    taddr = (taddr << 8) + ((uint32_t)addr[3] & 0x000000FFu);

    if((taddr == 0u) && ((MW_Get_Sn_MR(p_socket_h->io_base_addr, sn)&Sn_MR_MACRAW) != Sn_MR_MACRAW)) { return SOCKERR_IPINVALID; }
    if((port  == 0u) && ((MW_Get_Sn_MR(p_socket_h->io_base_addr, sn)&Sn_MR_MACRAW) != Sn_MR_MACRAW)) { return SOCKERR_PORTZERO; }
    tmp = MW_Get_Sn_SR(p_socket_h->io_base_addr, sn);

    if((tmp != SOCK_MACRAW) && (tmp != SOCK_UDP) && (tmp != SOCK_IPRAW)) { return SOCKERR_SOCKSTATUS; }

    MW_Set_Sn_DIPR(p_socket_h->io_base_addr, sn,addr);
    MW_Set_Sn_DPORT(p_socket_h->io_base_addr, sn,port);
    freesize = MW_Get_Sn_TxMAX(p_socket_h->io_base_addr, sn);
    if (len > freesize) { len = freesize; } // check size not to exceed MAX size.
    while(1)
    {
        freesize = MW_Get_Sn_TX_FSR(p_socket_h->io_base_addr, sn);
        if(MW_Get_Sn_SR(p_socket_h->io_base_addr, sn) == SOCK_CLOSED) { return SOCKERR_SOCKCLOSED; }
        if( (p_socket_h->sock_io_mode & (1u << sn)) && (len > freesize) ) { return SOCK_BUSY; }
        if(len <= freesize) { break; }
    };
	MW_wiz_send_data(p_socket_h, sn, buf, len);

#if _WIZCHIP_ < 5500   //M20150401 : for WIZCHIP Errata #4, #5 (ARP errata)
	MW_Get_SIPR(p_socket_h->io_base_addr, (uint8_t*)&taddr);
    if(taddr == 0u)
    {
    	MW_Get_SUBR(p_socket_h->io_base_addr, (uint8_t*)&taddr);
    	MW_Set_SUBR(p_socket_h->io_base_addr, (uint8_t*)"\x00\x00\x00\x00");
    }
    else { taddr = 0u; }
#endif

//A20150601 : For W5300
#if _WIZCHIP_ == 5300
    MW_Set_Sn_TX_WRSR(p_socket_h->io_base_addr, sn, len);
#endif
//   
    MW_Set_Sn_CR(p_socket_h->io_base_addr, sn,Sn_CR_SEND);
    /* wait to process the command... */
    while(MW_Get_Sn_CR(p_socket_h->io_base_addr, sn)) { ; }
    while(1)
    {
        tmp = MW_Get_Sn_IR(p_socket_h->io_base_addr, sn);
        if(tmp & Sn_IR_SENDOK)
        {
        	MW_Set_Sn_IR(p_socket_h->io_base_addr, sn, Sn_IR_SENDOK);
            break;
        }
        //M:20131104
        //else if(tmp & Sn_IR_TIMEOUT) return SOCKERR_TIMEOUT;
        else if(tmp & Sn_IR_TIMEOUT)
        {
        	MW_Set_Sn_IR(p_socket_h->io_base_addr, sn, Sn_IR_TIMEOUT);
            //M20150409 : Fixed the lost of sign bits by type casting.
            //len = (uint16_t)SOCKERR_TIMEOUT;
            //break;
        #if _WIZCHIP_ < 5500   //M20150401 : for WIZCHIP Errata #4, #5 (ARP errata)
            if(taddr != 0u) { MW_Set_SUBR(p_socket_h->io_base_addr, (uint8_t*)&taddr); }
            //if(taddr) { setSUBR((uint8_t*)&taddr); }
        #endif
            return SOCKERR_TIMEOUT;
        }
        ////////////
    }
#if _WIZCHIP_ < 5500   //M20150401 : for WIZCHIP Errata #4, #5 (ARP errata)
    if(taddr != 0u) { MW_Set_SUBR(p_socket_h->io_base_addr, (uint8_t*)&taddr); }
    //if(taddr) { setSUBR((uint8_t*)&taddr); }
#endif
    //M20150409 : Explicit Type Casting
    //return len;
    return (int32_t)len;
}

/*
 *	W5300 UDP PACKET-INFO ù��° 2BYTE �����Ǵ� ������ �ӽ������� �����ϱ� ���� �Լ�
 *
 *	PARAM
 *		[i] p_check_header_data
 */
int32_t MW_recvfrom(SOCKET_INFO_T *p_socket_h, uint8_t sn, uint8_t * buf, uint16_t len,
		uint8_t * addr, uint16_t *port)
{
//M20150601 : For W5300
#if _WIZCHIP_ == 5300
    uint16_t mr;
    uint16_t mr1;
#else
    uint8_t  mr;
#endif
//
    uint8_t  head[8];
    uint16_t pack_len = 0u;
#if (_USE_EXTSRAM_FOR_TCMS_ETH) && 1
    uint16_t sn_rx_data_size;
    uint16_t sn_rx_read_size = 0u;
    uint16_t sn_rx_rsr1;
    uint16_t recv_size;
#endif

    CHECK_SOCKNUM();
    //CHECK_SOCKMODE(Sn_MR_UDP);
//A20150601
#if _WIZCHIP_ == 5300
    mr1 = MW_Get_MR(p_socket_h->io_base_addr);
#endif

    mr = MW_Get_Sn_MR(p_socket_h->io_base_addr, sn); // 210507
    switch (mr & 0x0Fu)
    //switch((mr=getSn_MR(sn)) & 0x0F)
    {
        case Sn_MR_UDP:
        case Sn_MR_IPRAW:
        case Sn_MR_MACRAW:
            break;
   #if ( _WIZCHIP_ < 5200 )
        case Sn_MR_PPPoE:
            break;
   #endif
        default:
            return SOCKERR_SOCKMODE;
    }
    CHECK_SOCKDATA();
    if(p_socket_h->sock_remained_size[sn] == 0u)
    {
        while(1)
        {
        	sn_rx_data_size = pack_len = MW_Get_Sn_RX_RSR(p_socket_h, sn);
            if(MW_Get_Sn_SR(p_socket_h->io_base_addr, sn) == SOCK_CLOSED) { return SOCKERR_SOCKCLOSED; }
            if( (p_socket_h->sock_io_mode & (1u<<sn)) && (pack_len == 0u) )
            {
      /*
			#ifdef DEBUG
    			PRINTF_ERROR("U%d:SOCKET:RECV BUSY:Sn=%d,RxS=%d,SockIoM=%X\n",
    					p_socket_h->w5300_id, sn, pack_len, p_socket_h->sock_io_mode & (1<<sn));
			#endif
			*/
            	return SOCK_BUSY;
            }
            if(pack_len != 0u) { break; }
        };
    }

    //D20150601 : Move it to bottom
    // sock_pack_info[sn] = PACK_COMPLETED;
    switch (mr & 0x07u)
    {
        case Sn_MR_UDP :
            if(p_socket_h->sock_remained_size[sn] == 0u)
            {
        	MW_wiz_recv_data(p_socket_h, sn, head, 8u);

                MW_Set_Sn_CR(p_socket_h->io_base_addr, sn, Sn_CR_RECV);
                while(MW_Get_Sn_CR(p_socket_h->io_base_addr, sn)) { ; }
                // read peer's IP address, port number & packet length

            //A20150601 : For W5300
            #if _WIZCHIP_ == 5300
                if(mr1 & MR_FS)
                {
                    addr[0] = head[1];
                    addr[1] = head[0];
                    addr[2] = head[3];
                    addr[3] = head[2];
                    *port = head[5];
                    *port = (*port << 8) + head[4];
                    p_socket_h->sock_remained_size[sn] = head[7];
                    p_socket_h->sock_remained_size[sn] = (p_socket_h->sock_remained_size[sn] << 8) + head[6];
                }
                else
                {
            #endif
                    addr[0] = head[0];
                    addr[1] = head[1];
                    addr[2] = head[2];
                    addr[3] = head[3];
                    *port = head[4];
                    *port = (*port << 8) + head[5];
                    p_socket_h->sock_remained_size[sn] = head[6];
                    p_socket_h->sock_remained_size[sn] = (p_socket_h->sock_remained_size[sn] << 8) + head[7];
            #if _WIZCHIP_ == 5300
                }
            #endif
                p_socket_h->sock_pack_info[sn] = PACK_FIRST;
            }

            if(len < p_socket_h->sock_remained_size[sn]) { pack_len = len; }
            else { pack_len = p_socket_h->sock_remained_size[sn]; }

            //A20150601 : For W5300
            len = pack_len;
        #if _WIZCHIP_ == 5300
            if(p_socket_h->sock_pack_info[sn] & PACK_FIFOBYTE)
            {
                *buf++ = p_socket_h->sock_remained_byte[sn];
                pack_len -= 1;
                p_socket_h->sock_remained_size[sn] -= 1u;
                p_socket_h->sock_pack_info[sn] &= ~PACK_FIFOBYTE;
            }
        #endif

#if (_W5300_RECVFROM_FUNC_ADJUST_DATA_READ_SIZE)
            sn_rx_rsr1 = MW_Get_Sn_RX_RSR(p_socket_h, sn);
            if (sn_rx_rsr1 < pack_len)
            {
            	recv_size = sn_rx_rsr1;
            	//PRINTF_ERROR("U%d:SOCKET:ADJUST UDP DATA READ SIZE:Sn=%d,SRxS=%d,SRemS=%d,SReadS=%d->%d\n",
            	//		p_socket_h->w5300_id, sn, sn_rx_rsr1, p_socket_h->sock_remained_size[sn], pack_len, recv_size);
            }
            else {
            	recv_size = pack_len;
            }
            //
            // Need to packet length check (default 1472)
            //
            MW_wiz_recv_data(p_socket_h, sn, buf, recv_size); // data copy.
#else
            //
            // Need to packet length check (default 1472)
            //
            MW_wiz_recv_data(p_socket_h, sn, buf, pack_len); // data copy.
#endif


    /*
		#ifdef DEBUG
			PRINTF_NET("U%d:SOCKET:RECV DATA:Sn=%d,RxS=%d,ReadS=%d,RemS=%d,RemB=%X,SockPackI=%X\n",
					p_socket_h->w5300_id, sn, sn_rx_data_size, pack_len,
					p_socket_h->sock_remained_size[sn],
					p_socket_h->sock_remained_byte[sn],
					p_socket_h->sock_pack_info[sn]
					);
		#endif
		*/
            break;

        case Sn_MR_MACRAW :
            if(p_socket_h->sock_remained_size[sn] == 0u)
            {
                MW_wiz_recv_data(p_socket_h, sn, head, 2u);
                MW_Set_Sn_CR(p_socket_h->io_base_addr, sn, Sn_CR_RECV);
                while(MW_Get_Sn_CR(p_socket_h->io_base_addr, sn)) { ; }
                // read peer's IP address, port number & packet length
                p_socket_h->sock_remained_size[sn] = head[0];
                p_socket_h->sock_remained_size[sn] = (p_socket_h->sock_remained_size[sn] <<8) + head[1] -2u;
            #if _WIZCHIP_ == W5300
                if(p_socket_h->sock_remained_size[sn] & 0x01u) {
                	p_socket_h->sock_remained_size[sn] = p_socket_h->sock_remained_size[sn] + 1u - 4u;
                }
                else {
                	p_socket_h->sock_remained_size[sn] -= 4u;
                }
			#endif
                if(p_socket_h->sock_remained_size[sn] > 1514u)
                {
                	MW_close(p_socket_h, sn);
                    return SOCKFATAL_PACKLEN;
                }
                p_socket_h->sock_pack_info[sn] = PACK_FIRST;
            }
            if(len < p_socket_h->sock_remained_size[sn]) { pack_len = len; }
            else { pack_len = p_socket_h->sock_remained_size[sn]; }
            MW_wiz_recv_data(p_socket_h, sn, buf, pack_len);
            break;

    //#if ( _WIZCHIP_ < 5200 )
        case Sn_MR_IPRAW:
            if(p_socket_h->sock_remained_size[sn] == 0u)
            {
                MW_wiz_recv_data(p_socket_h, sn, head, 6u);
                MW_Set_Sn_CR(p_socket_h->io_base_addr, sn, Sn_CR_RECV);
                while(MW_Get_Sn_CR(p_socket_h->io_base_addr, sn)) { ; }
                addr[0] = head[0];
                addr[1] = head[1];
                addr[2] = head[2];
                addr[3] = head[3];
                p_socket_h->sock_remained_size[sn] = head[4];
                //M20150401 : For Typing Error
                //sock_remaiend_size[sn] = (sock_remained_size[sn] << 8) + head[5];
                p_socket_h->sock_remained_size[sn] = (p_socket_h->sock_remained_size[sn] << 8) + head[5];
                p_socket_h->sock_pack_info[sn] = PACK_FIRST;
            }
            //
            // Need to packet length check
            //
            if(len < p_socket_h->sock_remained_size[sn]) { pack_len = len; }
            else { pack_len = p_socket_h->sock_remained_size[sn]; }
            MW_wiz_recv_data(p_socket_h, sn, buf, pack_len); // data copy.
            break;
   //#endif

        default:
            MW_wiz_recv_ignore(p_socket_h, sn, pack_len); // data copy.
            p_socket_h->sock_remained_size[sn] = pack_len;
            break;
    }
    MW_Set_Sn_CR(p_socket_h->io_base_addr, sn, Sn_CR_RECV);
    /* wait to process the command... */
    while(MW_Get_Sn_CR(p_socket_h->io_base_addr, sn))  { ; }
    p_socket_h->sock_remained_size[sn] -= pack_len;
    //M20150601 :
    //if(sock_remained_size[sn] != 0) sock_pack_info[sn] |= 0x01;
    if(p_socket_h->sock_remained_size[sn] != 0u)
    {
    	p_socket_h->sock_pack_info[sn] |= PACK_REMAINED;
    #if _WIZCHIP_ == 5300
        if(pack_len & 0x01u) { p_socket_h->sock_pack_info[sn] |= PACK_FIFOBYTE; }
    #endif
    }
    else { p_socket_h->sock_pack_info[sn] = PACK_COMPLETED; }
#if _WIZCHIP_ == 5300
    pack_len = len;
#endif

/*
#ifdef DEBUG
    if (sn_rx_data_size < p_socket_h->rx_fifo_read_size[sn])
    {
		PRINTF_ERROR("U%d:SOCKET:FIFO READ OVERFLOW:Sn=%d,RxS=%d,FifoRS=%d,RemS=%d\n",
				p_socket_h->w5300_id, sn, sn_rx_data_size, p_socket_h->rx_fifo_read_size[sn],
				p_socket_h->sock_remained_size[sn]);
    }
    else
    {
    	PRINTF_NET("U%d:SOCKET:RECV END:Sn=%d,RxS=%d,RetS=%d,SockMR=%X,SockIoM=%X,RemS=%d,SockPackI=%X\n",
    			p_socket_h->w5300_id, sn, sn_rx_data_size, pack_len, mr, p_socket_h->sock_io_mode & (1<<sn),
    			p_socket_h->sock_remained_size[sn], p_socket_h->sock_pack_info[sn]
    			);
    }
    p_socket_h->rx_fifo_read_size[sn] = 0;
#endif
*/
    //
    //M20150409 : Explicit Type Casting
    //return pack_len;
    return (int32_t)pack_len;
}

int8_t  MW_ctlsocket(SOCKET_INFO_T *p_socket_h, uint8_t sn, ctlsock_type cstype, void* arg)
{
    uint8_t tmp = 0u;

    CHECK_SOCKNUM();
    switch(cstype)
    {
        case CS_SET_IOMODE:
            tmp = *((uint8_t*)arg);
            if(tmp == SOCK_IO_NONBLOCK) { p_socket_h->sock_io_mode |= (1u << sn); }
            else if(tmp == SOCK_IO_BLOCK) { p_socket_h->sock_io_mode &= ~(1u << sn); }
            else { return SOCKERR_ARG; }
            break;
        case CS_GET_IOMODE:   
            //M20140501 : implict type casting -> explict type casting
            //*((uint8_t*)arg) = (sock_io_mode >> sn) & 0x0001;
            *((uint8_t*)arg) = (uint8_t)((p_socket_h->sock_io_mode >> sn) & 0x0001u);
            //
            break;
        case CS_GET_MAXTXBUF:
            *((uint16_t*)arg) = MW_Get_Sn_TxMAX(p_socket_h->io_base_addr, sn);
            break;
        case CS_GET_MAXRXBUF:    
            *((uint16_t*)arg) = MW_Get_Sn_RxMAX(p_socket_h->io_base_addr, sn);
            break;
        case CS_CLR_INTERRUPT:
            if( (*(uint8_t*)arg) > SIK_ALL) { return SOCKERR_ARG; }
            MW_Set_Sn_IR(p_socket_h->io_base_addr, sn,*(uint8_t*)arg);
            break;
        case CS_GET_INTERRUPT:
            *((uint8_t*)arg) = MW_Get_Sn_IR(p_socket_h->io_base_addr, sn);
            break;
   #if _WIZCHIP_ != 5100
        case CS_SET_INTMASK:  
            if( (*(uint8_t*)arg) > SIK_ALL) { return SOCKERR_ARG; }
            MW_Set_Sn_IMR(p_socket_h->io_base_addr, sn,*(uint8_t*)arg);
            break;
        case CS_GET_INTMASK:   
            *((uint8_t*)arg) = MW_Get_Sn_IMR(p_socket_h->io_base_addr, sn);
            break;
   #endif
        default:
            return SOCKERR_ARG;
    }
    return SOCK_OK;
}

int8_t  MW_setsockopt(SOCKET_INFO_T *p_socket_h, uint8_t sn, sockopt_type sotype, void* arg)
{
    // M20131220 : Remove warning
    //uint8_t tmp;

    CHECK_SOCKNUM();
    switch(sotype)
    {
        case SO_TTL:
            MW_Set_Sn_TTL(p_socket_h->io_base_addr, sn,*(uint8_t*)arg);
            break;
        case SO_TOS:
        	MW_Set_Sn_TOS(p_socket_h->io_base_addr, sn,*(uint8_t*)arg);
            break;
        case SO_MSS:
        	MW_Set_Sn_MSSR(p_socket_h->io_base_addr, sn,*(uint16_t*)arg);
            break;
        case SO_DESTIP:
        	MW_Set_Sn_DIPR(p_socket_h->io_base_addr, sn, (uint8_t*)arg);
            break;
        case SO_DESTPORT:
        	MW_Set_Sn_DPORT(p_socket_h->io_base_addr, sn, *(uint16_t*)arg);
            break;
    #if _WIZCHIP_ != 5100
        case SO_KEEPALIVESEND:
            MW_CHECK_SOCKMODE(p_socket_h->io_base_addr, Sn_MR_TCP);
        #if _WIZCHIP_ > 5200
            if(MW_Get_Sn_KPALVTR(p_socket_h->io_base_addr, sn) != 0u) { return SOCKERR_SOCKOPT; }
        #endif
            MW_Set_Sn_CR(p_socket_h->io_base_addr, sn, Sn_CR_SEND_KEEP);
            while(MW_Get_Sn_CR(p_socket_h->io_base_addr, sn) != 0u)
            {
                // M20131220
                //if ((tmp = getSn_IR(sn)) & Sn_IR_TIMEOUT)
                if (MW_Get_Sn_IR(p_socket_h->io_base_addr, sn) & Sn_IR_TIMEOUT)
                {
                	MW_Set_Sn_IR(p_socket_h->io_base_addr, sn, Sn_IR_TIMEOUT);
                    return SOCKERR_TIMEOUT;
                }
            }
            break;
    #if !( (_WIZCHIP_ == 5100) || (_WIZCHIP_ == 5200) )
        case SO_KEEPALIVEAUTO:
            MW_CHECK_SOCKMODE(p_socket_h->io_base_addr, Sn_MR_TCP);
            MW_Set_Sn_KPALVTR(p_socket_h->io_base_addr, sn, *(uint8_t*)arg);
            break;
    #endif      
    #endif   
        default:
            return SOCKERR_ARG;
    }   
    return SOCK_OK;
}

int8_t MW_getsockopt(SOCKET_INFO_T *p_socket_h, uint8_t sn, sockopt_type sotype, void* arg)
{
	int8_t ret = SOCK_OK; // 210609

    CHECK_SOCKNUM();
    switch(sotype)
    {
        case SO_FLAG:
            *(uint8_t*)arg = MW_Get_Sn_MR(p_socket_h->io_base_addr, sn) & 0xF0u;
            break;
        case SO_TTL:
            *(uint8_t*) arg = MW_Get_Sn_TTL(p_socket_h->io_base_addr, sn);
            break;
        case SO_TOS:
            *(uint8_t*) arg = MW_Get_Sn_TOS(p_socket_h->io_base_addr, sn);
            break;
        case SO_MSS:   
            *(uint16_t*) arg = MW_Get_Sn_MSSR(p_socket_h->io_base_addr, sn);
            break;
        case SO_DESTIP:
        	MW_Get_Sn_DIPR(p_socket_h->io_base_addr, sn, (uint8_t*)arg);
            break;
        case SO_DESTPORT:  
            *(uint16_t*) arg = MW_Get_Sn_DPORT(p_socket_h->io_base_addr, sn);
            break;
    #if _WIZCHIP_ > 5200   
        case SO_KEEPALIVEAUTO:
            MW_CHECK_SOCKMODE(p_socket_h->io_base_addr, Sn_MR_TCP);
            *(uint16_t*) arg = MW_Get_Sn_KPALVTR(p_socket_h->io_base_addr, sn);
            break;
    #endif      
        case SO_SENDBUF:
            *(uint16_t*) arg = MW_Get_Sn_TX_FSR(p_socket_h->io_base_addr, sn);
            break;
        case SO_RECVBUF:
            *(uint16_t*) arg = MW_Get_Sn_RX_RSR(p_socket_h, sn);
            break;
        case SO_STATUS:
            *(uint8_t*) arg = MW_Get_Sn_SR(p_socket_h->io_base_addr, sn);
            break;
        case SO_REMAINSIZE:
            if(MW_Get_Sn_MR(p_socket_h->io_base_addr, sn) & Sn_MR_TCP) {
                *(uint16_t*)arg = MW_Get_Sn_RX_RSR(p_socket_h, sn);
            }
            else {
                *(uint16_t*)arg = p_socket_h->sock_remained_size[sn];
            }
         break;
        case SO_PACKINFO:
            //CHECK_SOCKMODE(Sn_MR_TCP);
        #if _WIZCHIP_ != 5300
            if((getSn_MR(sn) == Sn_MR_TCP)) {
            	ret = SOCKERR_SOCKMODE; // 210609
                //return SOCKERR_SOCKMODE;
            }
            else { // 210609
            	*(uint8_t*)arg = sock_pack_info[sn];
            }
        #else
            *(uint8_t*)arg = p_socket_h->sock_pack_info[sn];
        #endif
            //*(uint8_t*)arg = sock_pack_info[sn];
            break;

        default:
        	ret = SOCKERR_SOCKOPT; // 210609
            //return SOCKERR_SOCKOPT;
        	break; // 210609
    }

    return ret; // 210609
    //return SOCK_OK;
}


