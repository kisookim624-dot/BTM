#include "project_def.h"
#if (_USE_UDP_LOOPBACK) || (_USE_TCP_LOOPBACK)
#include <stdio.h>
#include "Project.h"
#include "stm32f7xx_hal.h"
#include "app_tcms.h"
#include "MW_wizchip_conf.h"
#include "MW_socket.h"
#include "BspEth.h"
#include "loopback.h"
////////////////////////////////////////////////////////////////
void loopback_process(void)
{
	if (__TRUE == pNETINFO_1_TCMS->run_user_applications)
	{
	#if _USE_TCP_LOOPBACK
		ret = loopback_tcpc(pNETINFO_1_TCMS, TCMS_SOC_NUM_TCP_TEST,
				(uint8_t *) pNETINFO_1_TCMS->p_rx_buffer[TCMS_SOC_NUM_TCP_TEST], g_tcms_ip, LOOPBACK_TCP_PORT);
	#endif

	#if _USE_UDP_LOOPBACK
		ret = loopback_udps(pNETINFO_1_TCMS, TCMS_SOC_NUM_UDP_TEST,
				(uint8_t *) pNETINFO_1_TCMS->p_rx_buffer[TCMS_SOC_NUM_UDP_TEST], 3000);
	#endif
	}

	if (__TRUE == pNETINFO_2_TCMS->run_user_applications)
	{
	#if _USE_TCP_LOOPBACK
		ret = loopback_tcpc(pNETINFO_2_TCMS, TCMS_SOC_NUM_TCP_TEST,
				(uint8_t *) pNETINFO_2_TCMS->p_rx_buffer[TCMS_SOC_NUM_TCP_TEST], g_tcms_ip, LOOPBACK_TCP_PORT);
	#endif

	#if _USE_UDP_LOOPBACK
		ret = loopback_udps(pNETINFO_2_TCMS, TCMS_SOC_NUM_UDP_TEST,
				(uint8_t *) pNETINFO_2_TCMS->p_rx_buffer[TCMS_SOC_NUM_UDP_TEST], 3000);
	#endif
	}
}

#if LOOPBACK_MODE == LOOPBACK_MAIN_NOBLCOK
#if (_USE_TCP_LOOPBACK)
int32_t loopback_tcpc(void *p_bsp_net_h_param, uint8_t sn, uint8_t* buf, uint8_t* destip, uint16_t destport)
{
    int32_t ret; // return value for SOCK_ERRORs
    uint16_t size = 0, sentsize = 0;

    NET_INFO_T 		*p_net_h;
    DHCP_INFO_T		*p_dhcp_h;
    wiz_NetInfo     *p_wiznet;
    SOCKET_INFO_T		*p_socket_h;

    p_net_h  = (NET_INFO_T *) p_bsp_net_h_param;
    p_wiznet = p_net_h->p_wiznet;
    p_dhcp_h = &(p_net_h->dhcp);
    p_socket_h   = &(p_net_h->socket);

    // Destination (TCP Server) IP info (will be connected)
    // >> loopback_tcpc() function parameter
    // >> Ex)
    //	uint8_t destip[4] = 	{192, 168, 0, 214};
    //	uint16_t destport = 	5000;

    // Port number for TCP client (will be increased)
    //static uint16_t any_port = 50000;

    // Socket Status Transitions
    // Check the W5500 Socket n status register (Sn_SR, The 'Sn_SR' controlled by Sn_CR command or Packet send/recv status)
    switch(MW_Get_Sn_SR(p_net_h->io_base_addr, sn))
    {
        case SOCK_ESTABLISHED:
            if(MW_Get_Sn_IR(p_net_h->io_base_addr, sn) & Sn_IR_CON)	// Socket n interrupt register mask; TCP CON interrupt = connection with peer is successful
            {
            #ifdef _LOOPBACK_DEBUG_
		        PRINTF_NET("TCP Socket %d Connected. IP: %d.%d.%d.%d, Port: %d\r\n",
		        		sn, destip[0], destip[1], destip[2], destip[3], destport);
            #endif
			    MW_Set_Sn_IR(p_net_h->io_base_addr, sn, Sn_IR_CON);  // this interrupt should be write the bit cleared to '1'
            }

            //////////////////////////////////////////////////////////////////////////////////////////////
            // Data Transaction Parts; Handle the [data receive and send] process
            //////////////////////////////////////////////////////////////////////////////////////////////
            size = MW_Get_Sn_RX_RSR(p_socket_h, sn); // Sn_RX_RSR: Socket n Received Size Register, Receiving data length
            if (size > 0u)
            {
			    if(size > TRDP_ETH_DATA_BUF_SIZE) { size = TRDP_ETH_DATA_BUF_SIZE; } // TRDP_ETH_DATA_BUF_SIZE means user defined buffer size (array)
			    ret = MW_recv(p_socket_h, sn, buf, size); // Data Receive process (H/W Rx socket buffer -> User's buffer)

			    if(ret <= 0) { return ret; } // If the received data length <= 0, receive failed and process end
			    size = (uint16_t)ret;
            #if defined (_LOOPBACK_DEBUG_) // 210520_1
                PRINTF_NET("<TCP Recv : %ld>\r\n", size);
                //HEXA_View_new((uint8_t *)"TCP Recv", buf, size, 32);
            #endif
			    sentsize = 0;

			    // Data sentsize control
			    while(size != sentsize)
			    {
			    	ret = MW_send(p_socket_h, sn, &buf[sentsize], (size - sentsize)); // Data send process (User's buffer -> Destination through H/W Tx socket buffer)
				    if(ret < 0) // Send Error occurred (sent data length < 0)
				    {
					    MW_close(p_socket_h, sn);
					    return ret;
				    }
				    sentsize += ret; // Don't care SOCKERR_BUSY, because it is zero.
			    }
            #if defined (_LOOPBACK_DEBUG_) // 210520_1
                PRINTF_NET("<TCP Send, %ld>\r\n", size);
                //HEXA_View_new((uint8_t *)"TCP Send", buf, sentsize, 32);
            #endif
            }
		    //////////////////////////////////////////////////////////////////////////////////////////////
            break;

        case SOCK_CLOSE_WAIT:
        //#ifdef _LOOPBACK_DEBUG_
            //PRINTF_NET("%d:CloseWait\r\n", sn);
        //#endif
            ret = MW_disconnect(p_socket_h, sn); // 210429_1
            if (ret != SOCK_OK) { return ret; }
            //if((ret=disconnect(sn)) != SOCK_OK) return ret;
        #ifdef _LOOPBACK_DEBUG_
            PRINTF_NET("TCP Socket %d Closed.\r\n", sn);
        #endif
            break;

        case SOCK_INIT:
        #if 0 // def _LOOPBACK_DEBUG_
            //if (debugFlag == 1u)
            { // 210517_1
    	        PRINTF_NET("%d:Try to connect to the %d.%d.%d.%d : %d\r\n", sn, destip[0], destip[1], destip[2], destip[3], destport);
            }
        #endif
#if _USE_TCP_SERVER_LOOPBACK
            ret = MW_listen(p_socket_h, sn); // 210429_1
            if (ret != SOCK_OK)
            {
            	PRINTF_NET("TCP Loopback: server start error: sn=%d, port=%d, error=%d\r\n"
            		, sn, destport, ret);
            	return ret;
            }
            else
            {
            	PRINTF_NET("TCP Loopback: server started: sn=%d, port=%d\r\n"
            		, sn, destport);
            }
#else
            ret = MW_connect(p_socket_h, sn, destip, destport); // 210429_1
            if (ret != SOCK_OK)
            {
            	PRINTF_NET("TCP Loopback: connect error: sn=%d, ip=%d.%d.%d.%d, port=%d, error=%d\r\n"
            		, sn, destip[0], destip[1], destip[2], destip[3], destport, ret);
            	return ret;
            }
            else
            {
            	PRINTF_NET("TCP Loopback: connected: sn=%d, ip=%d.%d.%d.%d, port=%d\r\n"
            		, sn, destip[0], destip[1], destip[2], destip[3], destport);
            }
#endif
    	    //if( (ret = w_connect(sn, destip, destport)) != SOCK_OK) return ret;	//	Try to TCP connect to the TCP server (destination)
            break;

        case SOCK_CLOSED:
    	    MW_close(p_socket_h, sn);
            ret = MW_socket(p_socket_h, sn, Sn_MR_TCP, destport, 0x00); // 210517_2, for test
            //ret = w_socket(sn, Sn_MR_TCP, any_port++, 0x00); // 210429_1
            if (ret != (int32_t)sn)
            {
            	//if((ret=w_socket(sn, Sn_MR_TCP, any_port++, 0x00)) != sn){
                //if(any_port == 0xffffu) { any_port = 50000; }
//#ifdef _LOOPBACK_DEBUG_
				PRINTF_NET("TCP Loopback: socket open error: sn=%d, port=%d\r\n"
						, sn, destport);
//#endif
                return ret; // TCP socket open with 'any_port' port number
            }
            else
            {
        //#ifdef _LOOPBACK_DEBUG_
    	    //PRINTF_NET("%d:TCP client loopback start\r\n", sn);
            //PRINTF_NET("%d:Socket opened\r\n", sn);
    	    PRINTF_NET("TCP Loopback: socket opened: sn=%d, port=%d\r\n"
    	    		, sn, destport);
        //#endif
            }
            break;

        default:
            break;
    }
    return 1;
}
#endif	// _USE_TCP_LOOPBACK


#if (_USE_UDP_LOOPBACK)
int32_t loopback_udps(void *p_bsp_net_h_param, uint8_t sn, uint8_t* buf, uint16_t port)
{
    int32_t ret;
    uint16_t size, sentsize;
    uint8_t destip[4] = {10, 0, 1, 16}; // TCMS, LIU0 // 210520
    uint16_t destport = 3000;

    NET_INFO_T 		*p_net_h;
    DHCP_INFO_T		*p_dhcp_h;
    wiz_NetInfo     *p_wiznet;
    SOCKET_INFO_T		*p_socket_h;

    p_net_h  = (NET_INFO_T *) p_bsp_net_h_param;
    p_wiznet = p_net_h->p_wiznet;
    p_dhcp_h = &(p_net_h->dhcp);
    p_socket_h   = &(p_net_h->socket);
#if 1
    switch(MW_Get_Sn_SR(p_net_h->io_base_addr, sn))
    {
        case SOCK_UDP:
#if 1
            size = MW_Get_Sn_RX_RSR(p_socket_h, sn);
            if (size > 0)
            {
                if(size > TRDP_ETH_DATA_BUF_SIZE) { size = TRDP_ETH_DATA_BUF_SIZE; }
                ret = MW_recvfrom(p_socket_h, sn, buf, size, destip, (uint16_t*)&destport);
                if(ret <= 0)
                {
                    PRINTF_ERROR(LOOPBACK_UDP_LOG_TAG "Receive Error: error=%d,sn=%d\n", ret, sn);
                    return ret;
                }
                size = (uint16_t)ret;
                PRINTF_NET(LOOPBACK_UDP_LOG_TAG "Data received: size=%d,from {ip=%d.%d.%d.%d,port=%d}\n",
                		size, destip[0], destip[1], destip[2], destip[3], destport);
                //HEXA_View_new((uint8_t *)"UDP Recv", buf, size, 32); // 210520_1

                sentsize = 0;
                while(sentsize != size)
                {
                    ret = MW_sendto(p_socket_h, sn, &buf[sentsize], (size - sentsize), destip, destport); // 210520
                    if(ret < 0)
                    {
                    	PRINTF_ERROR("[UDP LOOPBACK] Send Error: error=%d,sn=%d\n", ret, sn);
                        return ret;
                    }
                    sentsize += ret; // Don't care SOCKERR_BUSY, because it is zero.
                    PRINTF_NET("[UDP LOOPBACK] Sent Data: size=%d\n", sentsize);
                    //HEXA_View_new((uint8_t *)"UDP Send", buf, sentsize, 32); // 210520_1
                }
            }
#endif
            break;

        case SOCK_CLOSED:
            ret = MW_socket(p_socket_h, sn, Sn_MR_UDP, port, 0x00); // 210429_1
            if (ret != sn) {
            	PRINTF_ERROR("[UDP LOOPBACK] Socket Open Error: sn=%d,port=%d\n", sn, port);
                return ret;
            }
           	PRINTF_NET("[UDP LOOPBACK] Socket opened: sn=%d,port=%d\n", sn, port);
            break;

        default :
            break;
    }
#endif
    return 1;
}
#endif // _USE_UDP_LOOPBACK
#endif // LOOPBACK_MAIN_NOBLCOK

#endif // (_USE_UDP_LOOPBACK) || (_USE_TCP_LOOPBACK)



