//*****************************************************************************
//
//! \file dhcp.c
//! \brief DHCP APIs implement file.
//! \details Processing DHCP protocol as DISCOVER, OFFER, REQUEST, ACK, NACK and DECLINE.
//! \version 1.1.1
//! \date 2019/10/08
//! \par  Revision history
//!       <2019/10/08> compare DHCP server ip address
//!       <2013/11/18> 1st Release
//!       <2012/12/20> V1.1.0
//!         1. Optimize code
//!         2. Add reg_dhcp_cbfunc()
//!         3. Add DHCP_stop() 
//!         4. Integrate check_DHCP_state() & DHCP_run() to DHCP_run()
//!         5. Don't care system endian
//!         6. Add comments
//!       <2012/12/26> V1.1.1
//!         1. Modify variable declaration: dhcp_tick_1s is declared volatile for code optimization
//! \author Eric Jung & MidnightCow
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
#include "MW_socket.h"
#include "MW_dhcp.h"
/* If you want to display debug & processing message, Define _DHCP_DEBUG_ in dhcp.h */
#ifdef DEBUG //_DHCP_DEBUG_
   #include <stdio.h>
#endif   
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "BSP_Ethernet.h"

#define DHCP_FLAGSBROADCAST      0x8000   ///< The broadcast value of flags in @ref RIP_MSG 
#define DHCP_FLAGSUNICAST        0x0000   ///< The unicast   value of flags in @ref RIP_MSG

/* DHCP message OP code */
#define DHCP_BOOTREQUEST         1        ///< Request Message used in op of @ref RIP_MSG
#define DHCP_BOOTREPLY           2        ///< Reply Message used i op of @ref RIP_MSG

/* DHCP message type */
#define DHCP_DISCOVER            1        ///< DISCOVER message in OPT of @ref RIP_MSG
#define DHCP_OFFER               2        ///< OFFER message in OPT of @ref RIP_MSG
#define DHCP_REQUEST             3        ///< REQUEST message in OPT of @ref RIP_MSG
#define DHCP_DECLINE             4        ///< DECLINE message in OPT of @ref RIP_MSG
#define DHCP_ACK                 5        ///< ACK message in OPT of @ref RIP_MSG
#define DHCP_NAK                 6        ///< NACK message in OPT of @ref RIP_MSG
#define DHCP_RELEASE             7        ///< RELEASE message in OPT of @ref RIP_MSG. No use
#define DHCP_INFORM              8        ///< INFORM message in OPT of @ref RIP_MSG. No use

#define DHCP_HTYPE10MB           1        ///< Used in type of @ref RIP_MSG
#define DHCP_HTYPE100MB          2        ///< Used in type of @ref RIP_MSG

#define DHCP_HLENETHERNET        6        ///< Used in hlen of @ref RIP_MSG
#define DHCP_HOPS                0        ///< Used in hops of @ref RIP_MSG
#define DHCP_SECS                0        ///< Used in secs of @ref RIP_MSG




/* 
 * @brief DHCP option and value (cf. RFC1533)
 */
enum
{
    padOption               = 0,
    subnetMask              = 1,
    timerOffset             = 2,
    routersOnSubnet         = 3,
    timeServer              = 4,
    nameServer              = 5,
    dns                     = 6,
    logServer               = 7,
    cookieServer            = 8,
    lprServer               = 9,
    impressServer           = 10,
    resourceLocationServer	= 11,
    hostName                = 12,
    bootFileSize            = 13,
    meritDumpFile           = 14,
    domainName              = 15,
    swapServer              = 16,
    rootPath                = 17,
    extentionsPath          = 18,
    IPforwarding            = 19,
    nonLocalSourceRouting   = 20,
    policyFilter            = 21,
    maxDgramReasmSize       = 22,
    defaultIPTTL            = 23,
    pathMTUagingTimeout     = 24,
    pathMTUplateauTable     = 25,
    ifMTU                   = 26,
    allSubnetsLocal         = 27,
    broadcastAddr           = 28,
    performMaskDiscovery    = 29,
    maskSupplier            = 30,
    performRouterDiscovery  = 31,
    routerSolicitationAddr  = 32,
    staticRoute             = 33,
    trailerEncapsulation    = 34,
    arpCacheTimeout         = 35,
    ethernetEncapsulation   = 36,
    tcpDefaultTTL           = 37,
    tcpKeepaliveInterval    = 38,
    tcpKeepaliveGarbage     = 39,
    nisDomainName           = 40,
    nisServers              = 41,
    ntpServers              = 42,
    vendorSpecificInfo      = 43,
    netBIOSnameServer       = 44,
    netBIOSdgramDistServer	= 45,
    netBIOSnodeType         = 46,
    netBIOSscope            = 47,
    xFontServer             = 48,
    xDisplayManager         = 49,
    dhcpRequestedIPaddr     = 50,
    dhcpIPaddrLeaseTime     = 51,
    dhcpOptionOverload      = 52,
    dhcpMessageType         = 53,
    dhcpServerIdentifier    = 54,
    dhcpParamRequest        = 55,
    dhcpMsg                 = 56,
    dhcpMaxMsgSize          = 57,
    dhcpT1value             = 58,
    dhcpT2value             = 59,
    dhcpClassIdentifier     = 60,
    dhcpClientIdentifier    = 61,
    endOption               = 255
};

#if (_USE_DHCP_SERVER_IP_CHECK)
uint8_t	g_dhcp_server_ip_check = 0U; // DHCP Server IP üũ ���� ���� (0=üũ����, 1=üũ��)
#endif

//void reg_dhcp_cbfunc(void(*ip_assign)(void), void(*ip_update)(void), void(*ip_conflict)(void));

char NibbleToHex(uint8_t nibble);
    
/* send DISCOVER message to DHCP server */
void MW_send_DHCP_DISCOVER(DHCP_INFO_T *p_dhcp_h);

/* send REQEUST message to DHCP server */
void MW_send_DHCP_REQUEST(DHCP_INFO_T *p_dhcp_h);

/* send DECLINE message to DHCP server */
void MW_send_DHCP_DECLINE(DHCP_INFO_T *p_dhcp_h);

int8_t MW_parseDHCPMSG(DHCP_INFO_T *p_dhcp_h);

/* IP conflict check by sending ARP-request to leased IP and wait ARP-response. */
int8_t MW_check_DHCP_leasedIP(DHCP_INFO_T *p_dhcp_h);

/* check the timeout in DHCP process */
uint8_t MW_check_DHCP_timeout(DHCP_INFO_T *p_dhcp_h);

/* Initialize to timeout process.  */
void MW_reset_DHCP_timeout(void *p_dhcp_h_param);

/* Parse message as OFFER and ACK and NACK from DHCP server.*/
int8_t MW_parseDHCPCMSG(void *p_dhcp_h_param);

/* The default handler of ip assign first */
void MW_default_ip_assign(void *p_dhcp_h_param)
{
	DHCP_INFO_T *p_dhcp_h;
	p_dhcp_h = (DHCP_INFO_T *) p_dhcp_h_param;

    MW_Set_SIPR(p_dhcp_h->io_base_addr, p_dhcp_h->DHCP_allocated_ip);
    MW_Set_SUBR(p_dhcp_h->io_base_addr, p_dhcp_h->DHCP_allocated_sn);
    MW_Set_GAR(p_dhcp_h->io_base_addr, p_dhcp_h->DHCP_allocated_gw);

#ifdef DEBUG // 210507 add
    //if ((trdp_debugger & (uint8_t)0x10) == (uint8_t)0x10) { // 210528_2
#if 0
        uprintf("\r\n===== DHCP CONFIG =====\r\n");
        uprintf("SIP : %3d.%3d.%3d.%3d\r\n", p_dhcp_h->DHCP_allocated_ip[0], p_dhcp_h->DHCP_allocated_ip[1], p_dhcp_h->DHCP_allocated_ip[2], p_dhcp_h->DHCP_allocated_ip[3]);
        uprintf("SUB : %3d.%3d.%3d.%3d\r\n", p_dhcp_h->DHCP_allocated_sn[0], p_dhcp_h->DHCP_allocated_sn[1], p_dhcp_h->DHCP_allocated_sn[2], p_dhcp_h->DHCP_allocated_sn[3]);
        uprintf("GAR : %3d.%3d.%3d.%3d\r\n", p_dhcp_h->DHCP_allocated_gw[0], p_dhcp_h->DHCP_allocated_gw[1], p_dhcp_h->DHCP_allocated_gw[2], p_dhcp_h->DHCP_allocated_gw[3]);
        //PRINTF_DHCP("DNS : %3d.%3d.%3d.%3d\r\n", DHCP_allocated_dns[0], DHCP_allocated_dns[1], DHCP_allocated_dns[2], DHCP_allocated_dns[3]);
        uprintf("=======================\r\n");
#endif
    //}
#endif
}

/* The default handler of ip changed */
void MW_default_ip_update(void *p_dhcp_h_param)
{
	DHCP_INFO_T *p_dhcp_h;
	p_dhcp_h = (DHCP_INFO_T *) p_dhcp_h_param;

    /* WIZchip Software Reset */
    MW_Set_MR(p_dhcp_h->io_base_addr, MR_RST);
    MW_Get_MR(p_dhcp_h->io_base_addr); // for delay
    MW_default_ip_assign(p_dhcp_h);
    MW_Set_SHAR(p_dhcp_h->io_base_addr, p_dhcp_h->DHCP_CHADDR);
}

/* The default handler of ip changed */
void MW_default_ip_conflict(void *p_dhcp_h_param)
{
	DHCP_INFO_T *p_dhcp_h;
	p_dhcp_h = (DHCP_INFO_T *) p_dhcp_h_param;

    // WIZchip Software Reset
    MW_Set_MR(p_dhcp_h->io_base_addr, MR_RST);
    MW_Get_MR(p_dhcp_h->io_base_addr); // for delay
    MW_Set_SHAR(p_dhcp_h->io_base_addr, p_dhcp_h->DHCP_CHADDR);
}

/* register the call back func. */
void MW_reg_dhcp_cbfunc(void *p_dhcp_h_param, void(*ip_assign)(void *p_dhcp_h), void(*ip_update)(void *p_dhcp_h), void(*ip_conflict)(void *p_dhcp_h))
{
	DHCP_INFO_T *p_dhcp_h;
	p_dhcp_h = (DHCP_INFO_T *) p_dhcp_h_param;

	p_dhcp_h->dhcp_ip_assign = MW_default_ip_assign;
	p_dhcp_h->dhcp_ip_update = MW_default_ip_update;
	p_dhcp_h->dhcp_ip_conflict = MW_default_ip_conflict;
    if(ip_assign != NULL) { p_dhcp_h->dhcp_ip_assign = ip_assign; } // 210615
    if(ip_update != NULL) { p_dhcp_h->dhcp_ip_update = ip_update; }
    if(ip_conflict != NULL) { p_dhcp_h->dhcp_ip_conflict = ip_conflict; }
}

/* make the common DHCP message */
void MW_makeDHCPMSG(void *p_dhcp_h_param)
{
    uint8_t  bk_mac[6];
    uint8_t* ptmp;
    uint8_t  i;

	DHCP_INFO_T *p_dhcp_h;
	p_dhcp_h = (DHCP_INFO_T *) p_dhcp_h_param;

    MW_Get_SHAR(p_dhcp_h->io_base_addr, bk_mac);
    p_dhcp_h->pDHCPMSG->op    = DHCP_BOOTREQUEST;
    p_dhcp_h->pDHCPMSG->htype = DHCP_HTYPE10MB;
    p_dhcp_h->pDHCPMSG->hlen  = DHCP_HLENETHERNET;
    p_dhcp_h->pDHCPMSG->hops  = DHCP_HOPS;
    ptmp            = (uint8_t*)(&p_dhcp_h->pDHCPMSG->xid);
    *(ptmp + 0)     = (uint8_t)(((uint32_t)p_dhcp_h->DHCP_XID & 0xFF000000u) >> 24);
    *(ptmp + 1)     = (uint8_t)(((uint32_t)p_dhcp_h->DHCP_XID & 0x00FF0000u) >> 16);
    *(ptmp + 2)     = (uint8_t)(((uint32_t)p_dhcp_h->DHCP_XID & 0x0000FF00u) >>  8);
    *(ptmp + 3)     = (uint8_t)(((uint32_t)p_dhcp_h->DHCP_XID & 0x000000FFu) >>  0);
    p_dhcp_h->pDHCPMSG->secs  = DHCP_SECS;
    ptmp            = (uint8_t*)(&p_dhcp_h->pDHCPMSG->flags);
    *(ptmp + 0)     = (uint8_t)(((uint16_t)DHCP_FLAGSBROADCAST & 0xFF00u) >> 8);
    *(ptmp + 1)     = (uint8_t)(((uint16_t)DHCP_FLAGSBROADCAST & 0x00FFu) >> 0);

    p_dhcp_h->pDHCPMSG->ciaddr[0] = 0;
    p_dhcp_h->pDHCPMSG->ciaddr[1] = 0;
    p_dhcp_h->pDHCPMSG->ciaddr[2] = 0;
    p_dhcp_h->pDHCPMSG->ciaddr[3] = 0;

    p_dhcp_h->pDHCPMSG->yiaddr[0] = 0;
    p_dhcp_h->pDHCPMSG->yiaddr[1] = 0;
    p_dhcp_h->pDHCPMSG->yiaddr[2] = 0;
    p_dhcp_h->pDHCPMSG->yiaddr[3] = 0;

    p_dhcp_h->pDHCPMSG->siaddr[0] = 0;
    p_dhcp_h->pDHCPMSG->siaddr[1] = 0;
    p_dhcp_h->pDHCPMSG->siaddr[2] = 0;
    p_dhcp_h->pDHCPMSG->siaddr[3] = 0;

    p_dhcp_h->pDHCPMSG->giaddr[0] = 0;
    p_dhcp_h->pDHCPMSG->giaddr[1] = 0;
    p_dhcp_h->pDHCPMSG->giaddr[2] = 0;
    p_dhcp_h->pDHCPMSG->giaddr[3] = 0;

    p_dhcp_h->pDHCPMSG->chaddr[0] = p_dhcp_h->DHCP_CHADDR[0];
    p_dhcp_h->pDHCPMSG->chaddr[1] = p_dhcp_h->DHCP_CHADDR[1];
    p_dhcp_h->pDHCPMSG->chaddr[2] = p_dhcp_h->DHCP_CHADDR[2];
    p_dhcp_h->pDHCPMSG->chaddr[3] = p_dhcp_h->DHCP_CHADDR[3];
    p_dhcp_h->pDHCPMSG->chaddr[4] = p_dhcp_h->DHCP_CHADDR[4];
    p_dhcp_h->pDHCPMSG->chaddr[5] = p_dhcp_h->DHCP_CHADDR[5];

    for (i = 6; i < 16u; i++) { p_dhcp_h->pDHCPMSG->chaddr[i] = 0; }
    for (i = 0; i < 64u; i++) { p_dhcp_h->pDHCPMSG->sname[i] = 0; }
    for (i = 0; i < 128u; i++) { p_dhcp_h->pDHCPMSG->file[i] = 0; }

    // MAGIC_COOKIE
    p_dhcp_h->pDHCPMSG->OPT[0] = (uint8_t)(((uint32_t)MAGIC_COOKIE & (uint32_t)0xFF000000) >> 24u);
    p_dhcp_h->pDHCPMSG->OPT[1] = (uint8_t)(((uint32_t)MAGIC_COOKIE & (uint32_t)0x00FF0000) >> 16u);
    p_dhcp_h->pDHCPMSG->OPT[2] = (uint8_t)(((uint32_t)MAGIC_COOKIE & (uint32_t)0x0000FF00) >> 8u);
    p_dhcp_h->pDHCPMSG->OPT[3] = (uint8_t) ((uint32_t)MAGIC_COOKIE & (uint32_t)0x000000FF) >> 0u;
}

/* SEND DHCP DISCOVER */
void MW_send_DHCP_DISCOVER(DHCP_INFO_T *p_dhcp_h)
{
    uint16_t i;
    uint8_t ip[4];
    uint16_t k = 0;
   
    MW_makeDHCPMSG(p_dhcp_h);
    p_dhcp_h->DHCP_SIP[0] = 0;
    p_dhcp_h->DHCP_SIP[1] = 0;
    p_dhcp_h->DHCP_SIP[2] = 0;
    p_dhcp_h->DHCP_SIP[3] = 0;
    p_dhcp_h->DHCP_REAL_SIP[0] = 0;
    p_dhcp_h->DHCP_REAL_SIP[1] = 0;
    p_dhcp_h->DHCP_REAL_SIP[2] = 0;
    p_dhcp_h->DHCP_REAL_SIP[3] = 0;

    k = 4;     // because MAGIC_COOKIE already made by makeDHCPMSG()

    // Option Request Param
    p_dhcp_h->pDHCPMSG->OPT[k++] = dhcpMessageType;
    p_dhcp_h->pDHCPMSG->OPT[k++] = 0x01;
    p_dhcp_h->pDHCPMSG->OPT[k++] = DHCP_DISCOVER;

    // Client identifier
    p_dhcp_h->pDHCPMSG->OPT[k++] = dhcpClientIdentifier;
    p_dhcp_h->pDHCPMSG->OPT[k++] = 0x07;
    p_dhcp_h->pDHCPMSG->OPT[k++] = 0x01;
    p_dhcp_h->pDHCPMSG->OPT[k++] = p_dhcp_h->DHCP_CHADDR[0];
    p_dhcp_h->pDHCPMSG->OPT[k++] = p_dhcp_h->DHCP_CHADDR[1];
    p_dhcp_h->pDHCPMSG->OPT[k++] = p_dhcp_h->DHCP_CHADDR[2];
    p_dhcp_h->pDHCPMSG->OPT[k++] = p_dhcp_h->DHCP_CHADDR[3];
    p_dhcp_h->pDHCPMSG->OPT[k++] = p_dhcp_h->DHCP_CHADDR[4];
    p_dhcp_h->pDHCPMSG->OPT[k++] = p_dhcp_h->DHCP_CHADDR[5];

    // host name
    p_dhcp_h->pDHCPMSG->OPT[k++] = hostName;
    p_dhcp_h->pDHCPMSG->OPT[k++] = 0;          // fill zero length of hostname
    for(i = 0u ; p_dhcp_h->HOST_NAME[i] != 0u; i++) {
    	p_dhcp_h->pDHCPMSG->OPT[k++] = p_dhcp_h->HOST_NAME[i];
    }
    p_dhcp_h->pDHCPMSG->OPT[k++] = (uint8_t)NibbleToHex(p_dhcp_h->DHCP_CHADDR[3] >> 4);
    p_dhcp_h->pDHCPMSG->OPT[k++] = (uint8_t)NibbleToHex(p_dhcp_h->DHCP_CHADDR[3]);
    p_dhcp_h->pDHCPMSG->OPT[k++] = (uint8_t)NibbleToHex(p_dhcp_h->DHCP_CHADDR[4] >> 4);
    p_dhcp_h->pDHCPMSG->OPT[k++] = (uint8_t)NibbleToHex(p_dhcp_h->DHCP_CHADDR[4]);
    p_dhcp_h->pDHCPMSG->OPT[k++] = (uint8_t)NibbleToHex(p_dhcp_h->DHCP_CHADDR[5] >> 4);
    p_dhcp_h->pDHCPMSG->OPT[k++] = (uint8_t)NibbleToHex(p_dhcp_h->DHCP_CHADDR[5]);
    p_dhcp_h->pDHCPMSG->OPT[k - (i + 6u + 1u)] = (uint8_t)(i + 6u); // length of hostname

    p_dhcp_h->pDHCPMSG->OPT[k++] = dhcpParamRequest;
    p_dhcp_h->pDHCPMSG->OPT[k++] = 0x06;	// length of request
    p_dhcp_h->pDHCPMSG->OPT[k++] = subnetMask;
    p_dhcp_h->pDHCPMSG->OPT[k++] = routersOnSubnet;
    p_dhcp_h->pDHCPMSG->OPT[k++] = dns;
    p_dhcp_h->pDHCPMSG->OPT[k++] = domainName;
    p_dhcp_h->pDHCPMSG->OPT[k++] = dhcpT1value;
    p_dhcp_h->pDHCPMSG->OPT[k++] = dhcpT2value;
    p_dhcp_h->pDHCPMSG->OPT[k++] = endOption;

    for (i = k; i < (uint16_t)OPT_SIZE; i++) { p_dhcp_h->pDHCPMSG->OPT[i] = 0; }

    // send broadcasting packet
    ip[0] = 255u;
    ip[1] = 255u;
    ip[2] = 255u;
    ip[3] = 255u;

//	uprintf("U%d:DHCP:SEND DISCOVER\n", p_dhcp_h->w5300_id);

    MW_sendto(p_dhcp_h->p_socket_h, p_dhcp_h->DHCP_SOCKET, (uint8_t *)p_dhcp_h->pDHCPMSG, RIP_MSG_SIZE, ip, DHCP_SERVER_PORT);
}

/* SEND DHCP REQUEST */
void MW_send_DHCP_REQUEST(DHCP_INFO_T *p_dhcp_h)
{
    int i;
    uint8_t ip[4];
    uint16_t k = 0;

    MW_makeDHCPMSG(p_dhcp_h);

    if ((p_dhcp_h->dhcp_state == STATE_DHCP_LEASED) || (p_dhcp_h->dhcp_state == STATE_DHCP_REREQUEST))
    {
        *((uint8_t*)(&p_dhcp_h->pDHCPMSG->flags))     = (uint8_t)(((uint16_t)DHCP_FLAGSUNICAST & (uint16_t)0xFF00) >> 8u);
        *((uint8_t*)(&p_dhcp_h->pDHCPMSG->flags) + 1) = (uint8_t)((uint16_t)DHCP_FLAGSUNICAST & (uint16_t)0x00FF);
        p_dhcp_h->pDHCPMSG->ciaddr[0] = p_dhcp_h->DHCP_allocated_ip[0];
        p_dhcp_h->pDHCPMSG->ciaddr[1] = p_dhcp_h->DHCP_allocated_ip[1];
        p_dhcp_h->pDHCPMSG->ciaddr[2] = p_dhcp_h->DHCP_allocated_ip[2];
        p_dhcp_h->pDHCPMSG->ciaddr[3] = p_dhcp_h->DHCP_allocated_ip[3];
        ip[0] = p_dhcp_h->DHCP_SIP[0];
        ip[1] = p_dhcp_h->DHCP_SIP[1];
        ip[2] = p_dhcp_h->DHCP_SIP[2];
        ip[3] = p_dhcp_h->DHCP_SIP[3];
    }
    else
    {
        ip[0] = 255u;
        ip[1] = 255u;
        ip[2] = 255u;
        ip[3] = 255u;   	   	   	
    }

    k = 4;      // because MAGIC_COOKIE already made by makeDHCPMSG()

    // Option Request Param.
    p_dhcp_h->pDHCPMSG->OPT[k++] = dhcpMessageType;
    p_dhcp_h->pDHCPMSG->OPT[k++] = 0x01;
    p_dhcp_h->pDHCPMSG->OPT[k++] = DHCP_REQUEST;

    p_dhcp_h->pDHCPMSG->OPT[k++] = dhcpClientIdentifier;
    p_dhcp_h->pDHCPMSG->OPT[k++] = 0x07;
    p_dhcp_h->pDHCPMSG->OPT[k++] = 0x01;
    p_dhcp_h->pDHCPMSG->OPT[k++] = p_dhcp_h->DHCP_CHADDR[0];
    p_dhcp_h->pDHCPMSG->OPT[k++] = p_dhcp_h->DHCP_CHADDR[1];
    p_dhcp_h->pDHCPMSG->OPT[k++] = p_dhcp_h->DHCP_CHADDR[2];
    p_dhcp_h->pDHCPMSG->OPT[k++] = p_dhcp_h->DHCP_CHADDR[3];
    p_dhcp_h->pDHCPMSG->OPT[k++] = p_dhcp_h->DHCP_CHADDR[4];
    p_dhcp_h->pDHCPMSG->OPT[k++] = p_dhcp_h->DHCP_CHADDR[5];

    if(ip[3] == 255u)  // if(dchp_state == STATE_DHCP_LEASED || dchp_state == DHCP_REREQUEST_STATE)
    {
    	p_dhcp_h->pDHCPMSG->OPT[k++] = dhcpRequestedIPaddr;
    	p_dhcp_h->pDHCPMSG->OPT[k++] = 0x04;
    	p_dhcp_h->pDHCPMSG->OPT[k++] = p_dhcp_h->DHCP_allocated_ip[0];
    	p_dhcp_h->pDHCPMSG->OPT[k++] = p_dhcp_h->DHCP_allocated_ip[1];
    	p_dhcp_h->pDHCPMSG->OPT[k++] = p_dhcp_h->DHCP_allocated_ip[2];
    	p_dhcp_h->pDHCPMSG->OPT[k++] = p_dhcp_h->DHCP_allocated_ip[3];

    	p_dhcp_h->pDHCPMSG->OPT[k++] = dhcpServerIdentifier;
    	p_dhcp_h->pDHCPMSG->OPT[k++] = 0x04;
    	p_dhcp_h->pDHCPMSG->OPT[k++] = p_dhcp_h->DHCP_SIP[0];
    	p_dhcp_h->pDHCPMSG->OPT[k++] = p_dhcp_h->DHCP_SIP[1];
    	p_dhcp_h->pDHCPMSG->OPT[k++] = p_dhcp_h->DHCP_SIP[2];
    	p_dhcp_h->pDHCPMSG->OPT[k++] = p_dhcp_h->DHCP_SIP[3];
    }

    // host name
    p_dhcp_h->pDHCPMSG->OPT[k++] = hostName;
    p_dhcp_h->pDHCPMSG->OPT[k++] = 0; // length of hostname
    for(i = 0 ; p_dhcp_h->HOST_NAME[i] != 0u; i++) {
    	p_dhcp_h->pDHCPMSG->OPT[k++] = p_dhcp_h->HOST_NAME[i];
    }
    p_dhcp_h->pDHCPMSG->OPT[k++] = (uint8_t)NibbleToHex(p_dhcp_h->DHCP_CHADDR[3] >> 4);
    p_dhcp_h->pDHCPMSG->OPT[k++] = (uint8_t)NibbleToHex(p_dhcp_h->DHCP_CHADDR[3]);
    p_dhcp_h->pDHCPMSG->OPT[k++] = (uint8_t)NibbleToHex(p_dhcp_h->DHCP_CHADDR[4] >> 4);
    p_dhcp_h->pDHCPMSG->OPT[k++] = (uint8_t)NibbleToHex(p_dhcp_h->DHCP_CHADDR[4]);
    p_dhcp_h->pDHCPMSG->OPT[k++] = (uint8_t)NibbleToHex(p_dhcp_h->DHCP_CHADDR[5] >> 4);
    p_dhcp_h->pDHCPMSG->OPT[k++] = (uint8_t)NibbleToHex(p_dhcp_h->DHCP_CHADDR[5]);
    p_dhcp_h->pDHCPMSG->OPT[k - ((uint16_t)i + 6u + 1u)] = ((uint8_t)i + 6u); // length of hostname

    p_dhcp_h->pDHCPMSG->OPT[k++] = dhcpParamRequest;
    p_dhcp_h->pDHCPMSG->OPT[k++] = 0x08;
    p_dhcp_h->pDHCPMSG->OPT[k++] = subnetMask;
    p_dhcp_h->pDHCPMSG->OPT[k++] = routersOnSubnet;
    p_dhcp_h->pDHCPMSG->OPT[k++] = dns;
    p_dhcp_h->pDHCPMSG->OPT[k++] = domainName;
    p_dhcp_h->pDHCPMSG->OPT[k++] = dhcpT1value;
    p_dhcp_h->pDHCPMSG->OPT[k++] = dhcpT2value;
    p_dhcp_h->pDHCPMSG->OPT[k++] = performRouterDiscovery;
    p_dhcp_h->pDHCPMSG->OPT[k++] = staticRoute;
    p_dhcp_h->pDHCPMSG->OPT[k++] = endOption;

    for (i = (int)k; i < OPT_SIZE; i++) { p_dhcp_h->pDHCPMSG->OPT[i] = 0; }

//    mprintf("U%d:DHCP:SEND REQUEST\n", p_dhcp_h->w5300_id);

    MW_sendto(p_dhcp_h->p_socket_h, p_dhcp_h->DHCP_SOCKET, (uint8_t *)p_dhcp_h->pDHCPMSG, RIP_MSG_SIZE, ip, DHCP_SERVER_PORT);
}

/* SEND DHCP DHCPDECLINE */
void MW_send_DHCP_DECLINE(DHCP_INFO_T *p_dhcp_h)
{
    int i;
    uint8_t ip[4];
    uint16_t k = 0;

    MW_makeDHCPMSG(p_dhcp_h);

    k = 4;      // because MAGIC_COOKIE already made by makeDHCPMSG()

    *((uint8_t*)(&p_dhcp_h->pDHCPMSG->flags))   = (uint8_t)(((uint16_t)DHCP_FLAGSUNICAST & (uint16_t)0xFF00) >> 8u);
    *((uint8_t*)(&p_dhcp_h->pDHCPMSG->flags) + 1) = (uint8_t)((uint16_t)DHCP_FLAGSUNICAST & (uint16_t)0x00FF);

    // Option Request Param.
    p_dhcp_h->pDHCPMSG->OPT[k++] = dhcpMessageType;
    p_dhcp_h->pDHCPMSG->OPT[k++] = 0x01;
    p_dhcp_h->pDHCPMSG->OPT[k++] = DHCP_DECLINE;

    p_dhcp_h->pDHCPMSG->OPT[k++] = dhcpClientIdentifier;
    p_dhcp_h->pDHCPMSG->OPT[k++] = 0x07;
    p_dhcp_h->pDHCPMSG->OPT[k++] = 0x01;
    p_dhcp_h->pDHCPMSG->OPT[k++] = p_dhcp_h->DHCP_CHADDR[0];
    p_dhcp_h->pDHCPMSG->OPT[k++] = p_dhcp_h->DHCP_CHADDR[1];
    p_dhcp_h->pDHCPMSG->OPT[k++] = p_dhcp_h->DHCP_CHADDR[2];
    p_dhcp_h->pDHCPMSG->OPT[k++] = p_dhcp_h->DHCP_CHADDR[3];
    p_dhcp_h->pDHCPMSG->OPT[k++] = p_dhcp_h->DHCP_CHADDR[4];
    p_dhcp_h->pDHCPMSG->OPT[k++] = p_dhcp_h->DHCP_CHADDR[5];

    p_dhcp_h->pDHCPMSG->OPT[k++] = dhcpRequestedIPaddr;
    p_dhcp_h->pDHCPMSG->OPT[k++] = 0x04;
    p_dhcp_h->pDHCPMSG->OPT[k++] = p_dhcp_h->DHCP_allocated_ip[0];
    p_dhcp_h->pDHCPMSG->OPT[k++] = p_dhcp_h->DHCP_allocated_ip[1];
    p_dhcp_h->pDHCPMSG->OPT[k++] = p_dhcp_h->DHCP_allocated_ip[2];
    p_dhcp_h->pDHCPMSG->OPT[k++] = p_dhcp_h->DHCP_allocated_ip[3];

    p_dhcp_h->pDHCPMSG->OPT[k++] = dhcpServerIdentifier;
    p_dhcp_h->pDHCPMSG->OPT[k++] = 0x04;
    p_dhcp_h->pDHCPMSG->OPT[k++] = p_dhcp_h->DHCP_SIP[0];
    p_dhcp_h->pDHCPMSG->OPT[k++] = p_dhcp_h->DHCP_SIP[1];
    p_dhcp_h->pDHCPMSG->OPT[k++] = p_dhcp_h->DHCP_SIP[2];
    p_dhcp_h->pDHCPMSG->OPT[k++] = p_dhcp_h->DHCP_SIP[3];

    p_dhcp_h->pDHCPMSG->OPT[k++] = endOption;

    for (i = (int)k; i < OPT_SIZE; i++) { p_dhcp_h->pDHCPMSG->OPT[i] = 0; }

    //send broadcasting packet
    ip[0] = (uint8_t)0xFF;
    ip[1] = (uint8_t)0xFF;
    ip[2] = (uint8_t)0xFF;
    ip[3] = (uint8_t)0xFF;

//	PRINTF_DHCP("U%d:DHCP:SEND DECLINE\n", p_dhcp_h->w5300_id);

    MW_sendto(p_dhcp_h->p_socket_h, p_dhcp_h->DHCP_SOCKET, (uint8_t *)p_dhcp_h->pDHCPMSG, RIP_MSG_SIZE, ip, DHCP_SERVER_PORT);
}

/* PARSE REPLY pDHCPMSG */
int8_t MW_parseDHCPMSG(DHCP_INFO_T *p_dhcp_h)
{
    uint8_t		svr_addr[6];
    uint16_t	svr_port;
    int16_t		len;
    uint8_t	*	p;
    uint8_t *	e;
    uint8_t 	type = 0;
    uint8_t 	opt_len;
    uint16_t	w5300_rx_data_size;
    SOCKET_INFO_T*	p_socket;

    p_socket = p_dhcp_h->p_socket_h;

    w5300_rx_data_size =
    len = (uint16_t) MW_Get_Sn_RX_RSR(p_socket, p_dhcp_h->DHCP_SOCKET);
#if 1 // // ���ŵ� ������ ũ�Ⱑ���?���� �ʰ� DHCP ��Ŷ ũ�⸸ŭ���� ����
    if (len < (8 + RIP_MSG_SIZE))
#else
    if (len == 0u)
#endif
    {
    	return 0;
    }

#if 0 // TEST // ���ŵ� ������ ũ�Ⱑ���?���� �ʰ� DHCP ��Ŷ ũ�⸸ŭ���� ����
	len = RIP_MSG_SIZE;
#endif
	len = /*(uint16_t)*/ MW_recvfrom(p_socket,
			p_dhcp_h->DHCP_SOCKET, (uint8_t *)p_dhcp_h->pDHCPMSG, len, svr_addr, &svr_port);
#if 1 // 20210906, leewg, add
	if (SOCK_BUSY == len)
	{
		#if 0
		mprintf("U%d:DHCP:RECV BUSY:RxS=%d\n",
				p_dhcp_h->w5300_id, w5300_rx_data_size);
		#endif
		MW_close(p_socket, p_dhcp_h->DHCP_SOCKET);
		return 0;
	}
	else if (len < 0)
	{
		//mprintf("U%d:DHCP:RECV ERROR:Err=%d,RxS=%d\n",
				//p_dhcp_h->w5300_id, len, w5300_rx_data_size);
		MW_close(p_socket, p_dhcp_h->DHCP_SOCKET);
		return 0;
	}
	else
#endif
	{
		#if 0
		mprintf("U%d:DHCP:RECV:SRC=%d.%d.%d.%d:%d,RxS=%d,RcvS=%d,SOCK{IoM=x%04X,RemS=%d,PktI=x%02X}\n",
				p_dhcp_h->w5300_id, svr_addr[0], svr_addr[1], svr_addr[2], svr_addr[3], svr_port,
				w5300_rx_data_size, len,
				p_socket->sock_io_mode & (1 << p_dhcp_h->DHCP_SOCKET),
				p_socket->sock_remained_size[p_dhcp_h->DHCP_SOCKET],
				p_socket->sock_pack_info[p_dhcp_h->DHCP_SOCKET]
				);
		#endif
	}

    if (svr_port != (uint16_t) DHCP_SERVER_PORT)
    {
    	#if 0
    	mprintf("U%d:DHCP:PORT NUM ERROR:DhcpSvrP=%d,SRC=%d.%d.%d.%d:%d,SOCK{IoM=x%04X,RemS=%d,PktI=x%02X}\n",
				p_dhcp_h->w5300_id, DHCP_SERVER_PORT,
				svr_addr[0], svr_addr[1], svr_addr[2], svr_addr[3], svr_port,
				p_socket->sock_io_mode & (1 << p_dhcp_h->DHCP_SOCKET),
				p_socket->sock_remained_size[p_dhcp_h->DHCP_SOCKET],
				p_socket->sock_pack_info[p_dhcp_h->DHCP_SOCKET]);
		#endif
    	return 0;
    }

	// compare mac address
	if ((p_dhcp_h->pDHCPMSG->chaddr[0] != p_dhcp_h->DHCP_CHADDR[0]) || (p_dhcp_h->pDHCPMSG->chaddr[1] != p_dhcp_h->DHCP_CHADDR[1]) ||
		(p_dhcp_h->pDHCPMSG->chaddr[2] != p_dhcp_h->DHCP_CHADDR[2]) || (p_dhcp_h->pDHCPMSG->chaddr[3] != p_dhcp_h->DHCP_CHADDR[3]) ||
		(p_dhcp_h->pDHCPMSG->chaddr[4] != p_dhcp_h->DHCP_CHADDR[4]) || (p_dhcp_h->pDHCPMSG->chaddr[5] != p_dhcp_h->DHCP_CHADDR[5]))
	{
		#if 0
		mprintf("U%d:DHCP:NOT MY MSG: myMAC=%02X.%02X.%02X.%02X.%02X.%02X,msgMAC=%02X.%02X.%02X.%02X.%02X.%02X\n",
				p_dhcp_h->w5300_id,
				p_dhcp_h->DHCP_CHADDR[0], p_dhcp_h->DHCP_CHADDR[1], p_dhcp_h->DHCP_CHADDR[2],
				p_dhcp_h->DHCP_CHADDR[3], p_dhcp_h->DHCP_CHADDR[4], p_dhcp_h->DHCP_CHADDR[5],
				p_dhcp_h->pDHCPMSG->chaddr[0], p_dhcp_h->pDHCPMSG->chaddr[1], p_dhcp_h->pDHCPMSG->chaddr[2],
				p_dhcp_h->pDHCPMSG->chaddr[3], p_dhcp_h->pDHCPMSG->chaddr[4], p_dhcp_h->pDHCPMSG->chaddr[5]);
		#endif
		return 0;
	}

#if (_USE_DHCP_SERVER_IP_CHECK)
	if ((svr_addr[3] != IP_DEV_ETHL2SWITCH_1) && (svr_addr[3] != IP_DEV_ETHL2SWITCH_2))
	{
		if (g_dhcp_server_ip_check == 1U)
		{
//			mprintf("U%d:DHCP:IGNORE UNREGISTERED DHCP SERVER MSG: RecvIP=%d.%d.%d.%d\n",
//					p_dhcp_h->w5300_id, svr_addr[0], svr_addr[1], svr_addr[2], svr_addr[3]);
			return 0;
		}
		else
		{
//			mprintf("U%d:DHCP:UNREGISTERED DHCP SERVER MSG: RecvIP=%d.%d.%d.%d\n",
//					p_dhcp_h->w5300_id, svr_addr[0], svr_addr[1], svr_addr[2], svr_addr[3]);
		}
	}
#endif

	//compare DHCP server ip address
	if ((p_dhcp_h->DHCP_SIP[0] != 0u) || (p_dhcp_h->DHCP_SIP[1] != 0u) ||
		(p_dhcp_h->DHCP_SIP[2] != 0u) || (p_dhcp_h->DHCP_SIP[3] != 0u))
	{
		if (((svr_addr[0] != p_dhcp_h->DHCP_SIP[0])      || (svr_addr[1] != p_dhcp_h->DHCP_SIP[1])      ||
			 (svr_addr[2] != p_dhcp_h->DHCP_SIP[2])      || (svr_addr[3] != p_dhcp_h->DHCP_SIP[3])) &&
			((svr_addr[0] != p_dhcp_h->DHCP_REAL_SIP[0]) || (svr_addr[1] != p_dhcp_h->DHCP_REAL_SIP[1]) ||
			 (svr_addr[2] != p_dhcp_h->DHCP_REAL_SIP[2]) || (svr_addr[3] != p_dhcp_h->DHCP_REAL_SIP[3])))
		{
			#if 0
			mprintf("U%d:DHCP:IGNORE ANOTHER DHCP SERVER MSG: SIP=%d.%d.%d.%d,RealSIP=%d.%d.%d.%d,RecvIP=%d.%d.%d.%d\n",
					p_dhcp_h->w5300_id,
					p_dhcp_h->DHCP_SIP[0], p_dhcp_h->DHCP_SIP[1], p_dhcp_h->DHCP_SIP[2], p_dhcp_h->DHCP_SIP[3],
					p_dhcp_h->DHCP_REAL_SIP[0], p_dhcp_h->DHCP_REAL_SIP[1], p_dhcp_h->DHCP_REAL_SIP[2], p_dhcp_h->DHCP_REAL_SIP[3],
					svr_addr[0], svr_addr[1], svr_addr[2], svr_addr[3]
			);
			#endif
			return 0;
		}
	}
	p = (uint8_t *)(&p_dhcp_h->pDHCPMSG->op);
	p = p + 240;      // 240 = sizeof(RIP_MSG) + MAGIC_COOKIE size in RIP_MSG.opt - sizeof(RIP_MSG.opt)
	e = p + (len - 240u);

	while (p < e)
	{
		switch (*p) {
		case endOption:
			p = e;   // for break while(p < e)
			break;

		case padOption:
			p++;
			break;

		case dhcpMessageType:
			p++;
			p++;
			type = *p++;
			break;

		case subnetMask:
			p++;
			p++;
			p_dhcp_h->DHCP_allocated_sn[0] = *p++;
			p_dhcp_h->DHCP_allocated_sn[1] = *p++;
			p_dhcp_h->DHCP_allocated_sn[2] = *p++;
			p_dhcp_h->DHCP_allocated_sn[3] = *p++;
			break;

		case routersOnSubnet:
			p++;
			opt_len = *p++;
			p_dhcp_h->DHCP_allocated_gw[0] = *p++;
			p_dhcp_h->DHCP_allocated_gw[1] = *p++;
			p_dhcp_h->DHCP_allocated_gw[2] = *p++;
			p_dhcp_h->DHCP_allocated_gw[3] = *p++;
			p = p + (opt_len - 4);
			break;

		case dns:
			p++;
			opt_len = *p++;
			p_dhcp_h->DHCP_allocated_dns[0] = *p++;
			p_dhcp_h->DHCP_allocated_dns[1] = *p++;
			p_dhcp_h->DHCP_allocated_dns[2] = *p++;
			p_dhcp_h->DHCP_allocated_dns[3] = *p++;
			p = p + (opt_len - 4);
			break;

		case dhcpIPaddrLeaseTime:
			p++;
			opt_len = *p++;
			p_dhcp_h->dhcp_lease_time = *p++;
			p_dhcp_h->dhcp_lease_time = (p_dhcp_h->dhcp_lease_time << 8) + *p++;
			p_dhcp_h->dhcp_lease_time = (p_dhcp_h->dhcp_lease_time << 8) + *p++;
			p_dhcp_h->dhcp_lease_time = (p_dhcp_h->dhcp_lease_time << 8) + *p++;
		#ifdef _DHCP_DEBUG_
			dhcp_lease_time = 10;
		#endif
			break;

		case dhcpServerIdentifier:
			p++;
			opt_len = *p++;
			p_dhcp_h->DHCP_SIP[0] = *p++;
			p_dhcp_h->DHCP_SIP[1] = *p++;
			p_dhcp_h->DHCP_SIP[2] = *p++;
			p_dhcp_h->DHCP_SIP[3] = *p++;
			p_dhcp_h->DHCP_REAL_SIP[0] = svr_addr[0];
			p_dhcp_h->DHCP_REAL_SIP[1] = svr_addr[1];
			p_dhcp_h->DHCP_REAL_SIP[2] = svr_addr[2];
			p_dhcp_h->DHCP_REAL_SIP[3] = svr_addr[3];
			break;

		default :
			p++;
			opt_len = *p++;
			p += opt_len;
			break;
		} // switch
	} // while

    return (int8_t)type;
}

uint8_t MW_DHCP_run(void *p_dhcp_h_param)
{
    uint8_t type;
    uint8_t ret;
	DHCP_INFO_T *p_dhcp_h;

    if (NULL == p_dhcp_h_param)	{
//    	mprintf("U%d:DHCP:PARAM ERROR\n", p_dhcp_h->w5300_id);
    	return DHCP_FAILED;
    }
	p_dhcp_h = (DHCP_INFO_T *) p_dhcp_h_param;

    if (p_dhcp_h->dhcp_state == STATE_DHCP_STOP) {
    	return DHCP_STOPPED;
    }

    if (MW_Get_Sn_SR(p_dhcp_h->io_base_addr, p_dhcp_h->DHCP_SOCKET) != SOCK_UDP) {
        MW_socket(p_dhcp_h->p_socket_h,
        		p_dhcp_h->DHCP_SOCKET, Sn_MR_UDP, DHCP_CLIENT_PORT, 0x00);
    }

    ret = DHCP_RUNNING;
    type = (uint8_t) MW_parseDHCPMSG(p_dhcp_h);
#if 0 // 20210906, leewg, add
    if (MW_Get_Sn_SR(p_dhcp_h->io_base_addr, p_dhcp_h->DHCP_SOCKET) != SOCK_UDP) {
    	return DHCP_FAILED;
    }
#endif

    switch (p_dhcp_h->dhcp_state) {
	case STATE_DHCP_INIT:
		p_dhcp_h->DHCP_allocated_ip[0] = 0;
		p_dhcp_h->DHCP_allocated_ip[1] = 0;
		p_dhcp_h->DHCP_allocated_ip[2] = 0;
		p_dhcp_h->DHCP_allocated_ip[3] = 0;

		MW_send_DHCP_DISCOVER(p_dhcp_h);
		p_dhcp_h->dhcp_state = STATE_DHCP_DISCOVER;
		break;

	case STATE_DHCP_DISCOVER:
		if (type == (uint8_t)DHCP_OFFER)
		{
			//PRINTF_DHCP("U%d:DHCP:DHCP_OFFER\n", p_dhcp_h->w5300_id);
			//PRINTF_DHCP("> Receive DHCP_OFFER\r\n");
			p_dhcp_h->DHCP_allocated_ip[0] = p_dhcp_h->pDHCPMSG->yiaddr[0];
			p_dhcp_h->DHCP_allocated_ip[1] = p_dhcp_h->pDHCPMSG->yiaddr[1];
			p_dhcp_h->DHCP_allocated_ip[2] = p_dhcp_h->pDHCPMSG->yiaddr[2];
			p_dhcp_h->DHCP_allocated_ip[3] = p_dhcp_h->pDHCPMSG->yiaddr[3];

			MW_send_DHCP_REQUEST(p_dhcp_h);
			p_dhcp_h->dhcp_state = STATE_DHCP_REQUEST;
		}
		else {
			ret = MW_check_DHCP_timeout(p_dhcp_h); // 10sec
		}
		break;

	case STATE_DHCP_REQUEST:
		if (type == (uint8_t)DHCP_ACK)
		{
//			PRINTF_DHCP("U%d:DHCP:DHCP_ACK\n", p_dhcp_h->w5300_id);
			//PRINTF_DHCP("> Receive DHCP_ACK\r\n");

			if (MW_check_DHCP_leasedIP(p_dhcp_h) == 1)
			{
				// Network info assignment from DHCP
				p_dhcp_h->dhcp_ip_assign(p_dhcp_h);
				MW_reset_DHCP_timeout(p_dhcp_h);

				p_dhcp_h->dhcp_state = STATE_DHCP_LEASED;
			}
			else
			{
				// IP address conflict occurred
				MW_reset_DHCP_timeout(p_dhcp_h);
				p_dhcp_h->dhcp_ip_conflict(p_dhcp_h);
				p_dhcp_h->dhcp_state = STATE_DHCP_INIT;
			}
		}
		else if (type == (uint8_t)DHCP_NAK)
		{
//			PRINTF_DHCP("U%d:DHCP:DHCP_NAK\n", p_dhcp_h->w5300_id);
			//PRINTF_DHCP("> Receive DHCP_NACK\r\n");
			MW_reset_DHCP_timeout(p_dhcp_h);
			p_dhcp_h->dhcp_state = STATE_DHCP_DISCOVER;
		}
		else
		{
			ret = MW_check_DHCP_timeout(p_dhcp_h); // 10sec
		}
		break;

	case STATE_DHCP_LEASED:
		ret = DHCP_IP_LEASED;
		if ((p_dhcp_h->dhcp_lease_time != INFINITE_LEASETIME) &&
		   ((p_dhcp_h->dhcp_lease_time / 2u) < p_dhcp_h->dhcp_tick_1s))
		{
//			PRINTF_DHCP("U%d:DHCP:RENEWAL: LeaseTime(sec)=%d,CurTime(sec)=%d\n",
//					p_dhcp_h->w5300_id, p_dhcp_h->dhcp_lease_time, p_dhcp_h->dhcp_tick_1s);

			type = 0;
			p_dhcp_h->OLD_allocated_ip[0] = p_dhcp_h->DHCP_allocated_ip[0];
			p_dhcp_h->OLD_allocated_ip[1] = p_dhcp_h->DHCP_allocated_ip[1];
			p_dhcp_h->OLD_allocated_ip[2] = p_dhcp_h->DHCP_allocated_ip[2];
			p_dhcp_h->OLD_allocated_ip[3] = p_dhcp_h->DHCP_allocated_ip[3];

			p_dhcp_h->DHCP_XID++;

			MW_send_DHCP_REQUEST(p_dhcp_h);

			MW_reset_DHCP_timeout(p_dhcp_h);

			p_dhcp_h->dhcp_state = STATE_DHCP_REREQUEST;
		}
		break;

	case STATE_DHCP_REREQUEST:
		ret = DHCP_IP_LEASED;
		if (type == (uint8_t)DHCP_ACK)
		{
			p_dhcp_h->dhcp_retry_count = 0;
			if ((p_dhcp_h->OLD_allocated_ip[0] != p_dhcp_h->DHCP_allocated_ip[0]) ||
				(p_dhcp_h->OLD_allocated_ip[1] != p_dhcp_h->DHCP_allocated_ip[1]) ||
				(p_dhcp_h->OLD_allocated_ip[2] != p_dhcp_h->DHCP_allocated_ip[2]) ||
				(p_dhcp_h->OLD_allocated_ip[3] != p_dhcp_h->DHCP_allocated_ip[3]))
			{
				ret = DHCP_IP_CHANGED;
				p_dhcp_h->dhcp_ip_update(p_dhcp_h);
			#ifdef DEBUG
				//PRINTF_DHCP(">IP changed.\r\n");
			#endif
			}
		#ifdef DEBUG
			else
			{
				//PRINTF_DHCP(">IP is continued.\r\n");
			}
		#endif
			MW_reset_DHCP_timeout(p_dhcp_h);
			p_dhcp_h->dhcp_state = STATE_DHCP_LEASED;
		}
		else if (type == (uint8_t)DHCP_NAK)
		{
		#ifdef DEBUG
			//PRINTF_DHCP("> Receive DHCP_NACK, Failed to maintain ip\r\n");
		#endif
			MW_reset_DHCP_timeout(p_dhcp_h);
			p_dhcp_h->dhcp_state = STATE_DHCP_DISCOVER;
		}
		else
		{
			ret = MW_check_DHCP_timeout(p_dhcp_h); // 10sec
		}
		break;

	default :
		break;
    }

    return ret;
}

void MW_DHCP_stop(void *p_dhcp_h_param)
{
	DHCP_INFO_T *p_dhcp_h;
	p_dhcp_h = (DHCP_INFO_T *) p_dhcp_h_param;

   MW_close(p_dhcp_h->p_socket_h, p_dhcp_h->DHCP_SOCKET);
   p_dhcp_h->dhcp_state = STATE_DHCP_STOP;
}

uint8_t MW_check_DHCP_timeout(DHCP_INFO_T *p_dhcp_h)
{
    uint8_t ret = DHCP_RUNNING;

    if (p_dhcp_h->dhcp_retry_count < MAX_DHCP_RETRY)
    {
        if (p_dhcp_h->dhcp_tick_next < p_dhcp_h->dhcp_tick_1s)
        {
            switch ( p_dhcp_h->dhcp_state ) {
                case STATE_DHCP_DISCOVER :
//					PRINTF_DHCP("U%d:DHCP:RETRY DISCOVER SEND\n", p_dhcp_h->w5300_id);
                    MW_send_DHCP_DISCOVER(p_dhcp_h);
                    break;

                case STATE_DHCP_REQUEST :
//                	PRINTF_DHCP("U%d:DHCP:RETRY REQUEST SEND\n", p_dhcp_h->w5300_id);
                    MW_send_DHCP_REQUEST(p_dhcp_h);
                    break;

                case STATE_DHCP_REREQUEST :
//                	PRINTF_DHCP("U%d:DHCP:RETRY REREQUEST SEND\n", p_dhcp_h->w5300_id);
                    MW_send_DHCP_REQUEST(p_dhcp_h);
                    break;

                default :
                #if 0
					PRINTF_DHCP("U%d:DHCP:CHECK RETRY: State=%d,RetryCnt=%d,TickNext=%d,TickCur=%d\n",
							p_dhcp_h->w5300_id, p_dhcp_h->dhcp_state, p_dhcp_h->dhcp_retry_count,
							p_dhcp_h->dhcp_tick_next, p_dhcp_h->dhcp_tick_1s);
				#endif
                    break;
            }

            p_dhcp_h->dhcp_tick_1s = 0;
            p_dhcp_h->dhcp_tick_next = p_dhcp_h->dhcp_tick_1s + (uint32_t)DHCP_WAIT_TIME;
            p_dhcp_h->dhcp_retry_count++;
        }

#if 0 // TEST
		PRINTF_DHCP("U%d:DHCP:CHECK RETRY: State=%d,RetryCnt=%d,TickNext=%d,TickCur=%d\n",
				p_dhcp_h->w5300_id, p_dhcp_h->dhcp_state, p_dhcp_h->dhcp_retry_count,
				p_dhcp_h->dhcp_tick_next, p_dhcp_h->dhcp_tick_1s);
#endif
    } else { // timeout occurred

        switch(p_dhcp_h->dhcp_state) {
            case STATE_DHCP_DISCOVER:
//            	PRINTF_DHCP("U%d:DHCP:DISCOVER RETRY TIMEOUT\n", p_dhcp_h->w5300_id);
            	p_dhcp_h->dhcp_state = STATE_DHCP_INIT;
                ret = DHCP_FAILED;
                break;

            case STATE_DHCP_REQUEST:
            case STATE_DHCP_REREQUEST:
//            	PRINTF_DHCP("U%d:DHCP:REQUEST OR REREQUEST RETRY TIMEOUT AND SEND DISCOVER\n",
            			//p_dhcp_h->w5300_id);
                MW_send_DHCP_DISCOVER(p_dhcp_h);
                p_dhcp_h->dhcp_state = STATE_DHCP_DISCOVER;
                break;

            default :
//				PRINTF_DHCP("U%d:DHCP:CHECK TIMEOUT: State=%d,RetryCnt=%d,TickNext=%d,TickCur=%d\n",
						//p_dhcp_h->w5300_id, p_dhcp_h->dhcp_state, p_dhcp_h->dhcp_retry_count,
					//	p_dhcp_h->dhcp_tick_next, p_dhcp_h->dhcp_tick_1s);
                break;
        }
        MW_reset_DHCP_timeout(p_dhcp_h);
    }
    return ret;
}

int8_t MW_check_DHCP_leasedIP(DHCP_INFO_T *p_dhcp_h)
{
	uint8_t tmp;
	int32_t ret;

	//WIZchip RCR value changed for ARP Timeout count control
	tmp = MW_Get_RCR(p_dhcp_h->io_base_addr);
	MW_Set_RCR(p_dhcp_h->io_base_addr, (0x03));

	// IP conflict detection : ARP request - ARP reply
	// Broadcasting ARP Request for check the IP conflict using UDP sendto() function
	ret = MW_sendto(p_dhcp_h->p_socket_h, p_dhcp_h->DHCP_SOCKET, (uint8_t *)"CHECK_IP_CONFLICT", 17, p_dhcp_h->DHCP_allocated_ip, 5000);

	// RCR value restore
	MW_Set_RCR(p_dhcp_h->io_base_addr, (tmp));

	if(ret == SOCKERR_TIMEOUT)
	{
		// UDP send Timeout occurred : allocated IP address is unique, DHCP Success
//		PRINTF_DHCP("U%d:DHCP:CHECK LEASED IP - OK\n", p_dhcp_h->w5300_id);
		return 1;
	}
	else
	{
		// Received ARP reply or etc : IP address conflict occur, DHCP Failed
		MW_send_DHCP_DECLINE(p_dhcp_h);

		ret = (int32_t)p_dhcp_h->dhcp_tick_1s;
		while((p_dhcp_h->dhcp_tick_1s - (uint32_t)ret) < 2u) { ; }    // wait for 1s over; wait to complete to send DECLINE message;

		return 0;
	}
}	

void MW_DHCP_init(void *p_dhcp_h_param, uint8_t Socket_Number, uint8_t * buf)
{
    uint8_t zeroip[4] = {0, 0, 0, 0};

	DHCP_INFO_T *p_dhcp_h;
	p_dhcp_h = (DHCP_INFO_T *) p_dhcp_h_param;

    MW_Get_SHAR(p_dhcp_h->io_base_addr, p_dhcp_h->DHCP_CHADDR);
    if ((p_dhcp_h->DHCP_CHADDR[0] | p_dhcp_h->DHCP_CHADDR[1] | p_dhcp_h->DHCP_CHADDR[2] | p_dhcp_h->DHCP_CHADDR[3] | p_dhcp_h->DHCP_CHADDR[4] | p_dhcp_h->DHCP_CHADDR[5]) == 0x00u)
    {
        // assigning temporary mac address, you should be set SHAR before call this function.
    	p_dhcp_h->DHCP_CHADDR[0] = (uint8_t)0x00; // MAC : 0.8.220.0.0.0
    	p_dhcp_h->DHCP_CHADDR[1] = (uint8_t)0x08;
    	p_dhcp_h->DHCP_CHADDR[2] = (uint8_t)0xdc;
    	p_dhcp_h->DHCP_CHADDR[3] = (uint8_t)0x00;
        p_dhcp_h->DHCP_CHADDR[4] = (uint8_t)0x00;
        p_dhcp_h->DHCP_CHADDR[5] = (uint8_t)0x00;
        MW_Set_SHAR(p_dhcp_h->io_base_addr, p_dhcp_h->DHCP_CHADDR);
    }

    p_dhcp_h->DHCP_SOCKET = Socket_Number; // SOCK_DHCP
    p_dhcp_h->pDHCPMSG = (RIP_MSG*)buf;
    p_dhcp_h->DHCP_XID = (uint32_t)0x12345678;
	{
    	p_dhcp_h->DHCP_XID += (uint32_t)p_dhcp_h->DHCP_CHADDR[3];
    	p_dhcp_h->DHCP_XID += (uint32_t)p_dhcp_h->DHCP_CHADDR[4];
    	p_dhcp_h->DHCP_XID += (uint32_t)p_dhcp_h->DHCP_CHADDR[5];
    	p_dhcp_h->DHCP_XID += ((uint32_t)p_dhcp_h->DHCP_CHADDR[3] ^ (uint32_t)p_dhcp_h->DHCP_CHADDR[4] ^ (uint32_t)p_dhcp_h->DHCP_CHADDR[5]);
	}

#if 0 // 210611_2, IP ���� ������ Default IP �� �����ϵ��� ����
	// WIZchip Netinfo Clear
	setSIPR(zeroip);
	setGAR(zeroip);
#endif

	MW_reset_DHCP_timeout(p_dhcp_h);
	p_dhcp_h->dhcp_state = STATE_DHCP_INIT;
}


/* Reset the DHCP timeout count and retry count. */
void MW_reset_DHCP_timeout(void *p_dhcp_h_param)
{
	DHCP_INFO_T *p_dhcp_h;
	p_dhcp_h = (DHCP_INFO_T *) p_dhcp_h_param;

	p_dhcp_h->dhcp_tick_1s = 0;
	p_dhcp_h->dhcp_tick_next = DHCP_WAIT_TIME;
	p_dhcp_h->dhcp_retry_count = 0;
}

//	1�ʸ��� �ѹ��� ȣ��
void MW_DHCP_time_handler(void *p_dhcp_h_param)
{
	DHCP_INFO_T *p_dhcp_h;
	p_dhcp_h = (DHCP_INFO_T *) p_dhcp_h_param;

	p_dhcp_h->dhcp_tick_1s++;
}

void MW_getIPfromDHCP(void *p_dhcp_h_param, uint8_t* ip)
{
	DHCP_INFO_T *p_dhcp_h;
	p_dhcp_h = (DHCP_INFO_T *) p_dhcp_h_param;

    ip[0] = p_dhcp_h->DHCP_allocated_ip[0];
    ip[1] = p_dhcp_h->DHCP_allocated_ip[1];
    ip[2] = p_dhcp_h->DHCP_allocated_ip[2];
    ip[3] = p_dhcp_h->DHCP_allocated_ip[3];
}

void MW_getGWfromDHCP(void *p_dhcp_h_param, uint8_t* ip)
{
	DHCP_INFO_T *p_dhcp_h;
	p_dhcp_h = (DHCP_INFO_T *) p_dhcp_h_param;

    ip[0] = p_dhcp_h->DHCP_allocated_gw[0];
    ip[1] = p_dhcp_h->DHCP_allocated_gw[1];
    ip[2] = p_dhcp_h->DHCP_allocated_gw[2];
    ip[3] = p_dhcp_h->DHCP_allocated_gw[3];
}

void MW_getSNfromDHCP(void *p_dhcp_h_param, uint8_t* ip)
{
	DHCP_INFO_T *p_dhcp_h;
	p_dhcp_h = (DHCP_INFO_T *) p_dhcp_h_param;

    ip[0] = p_dhcp_h->DHCP_allocated_sn[0];
    ip[1] = p_dhcp_h->DHCP_allocated_sn[1];
    ip[2] = p_dhcp_h->DHCP_allocated_sn[2];
    ip[3] = p_dhcp_h->DHCP_allocated_sn[3];
}

void MW_getDNSfromDHCP(void *p_dhcp_h_param, uint8_t* ip)
{
	DHCP_INFO_T *p_dhcp_h;
	p_dhcp_h = (DHCP_INFO_T *) p_dhcp_h_param;

    ip[0] = p_dhcp_h->DHCP_allocated_dns[0];
    ip[1] = p_dhcp_h->DHCP_allocated_dns[1];
    ip[2] = p_dhcp_h->DHCP_allocated_dns[2];
    ip[3] = p_dhcp_h->DHCP_allocated_dns[3];
}

uint32_t MW_getDHCPLeasetime(void *p_dhcp_h_param)
{
	DHCP_INFO_T *p_dhcp_h;
	p_dhcp_h = (DHCP_INFO_T *) p_dhcp_h_param;

    return p_dhcp_h->dhcp_lease_time;
}

char NibbleToHex(uint8_t nibble)
{
    nibble &= (uint8_t)0x0F;
    if (nibble <= 9u) {
        return (char)(nibble + '0');
    }
    else {
        return (char)(nibble + ('A' - 0x0A));
    }
}


