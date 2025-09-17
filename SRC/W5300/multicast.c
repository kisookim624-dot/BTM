#include "project_def.h"
#if (_USE_MULTICAST_LOOPBACK)
#include "Project.h"
#include "multicast.h"
#include <stdio.h>
#include "MW_socket.h"
#include "MW_wizchip_conf.h"

int32_t multicast_loopback(uint8_t sn, uint8_t* buf, uint8_t* multicast_ip, uint16_t multicast_port)
{
    int32_t ret;
    uint16_t size, sentsize;
    uint16_t port = multicast_port; // 210520
    //uint16_t port = 3000;
    //uint8_t destip[4];
    //uint16_t destport, port = 3000;

    //uint16_t test_size; // temp

    switch(getSn_SR(sn))
    {
        case SOCK_UDP:
            size = getSn_RX_RSR(sn); // 210429_1
            if (size > 0u)
            {
                if(size > (uint16_t)TRDP_ETH_DATA_BUF_SIZE) { size = (uint16_t)TRDP_ETH_DATA_BUF_SIZE; }
                ret = w_recvfrom(sn, buf, size, multicast_ip, (uint16_t*)&multicast_port); // 210518
                //ret = recvfrom(sn, buf, size, destip, (uint16_t*)&destport); // read the received data
                if(ret <= 0)
                {
                #ifdef _MULTICAST_DEBUG_
                    PRINTF_NET("%d: recvfrom error. %ld\r\n", sn, ret);
                #endif
                    return ret;
                }
                size = (uint16_t)ret;

            #ifdef _MULTICAST_DEBUG_ // 210520_1
                PRINTF_NET("<Multicast Recv, %ld>\r\n", size);
                //HEXA_View_new((uint8_t *)"Multicast Recv", buf, size, 32);
            #endif

                //if (size < 12u) { // temp
                //    test_size = size;
                //}
                //else {
                //    test_size = size - 12;
                //}

                // send data
                sentsize = 0;
                //while(sentsize != test_size) // temp
                while(sentsize != size)
                {
                    //ret = sendto(sn, &buf[sentsize], (test_size - sentsize), multicast_ip, multicast_port); // temp
                    ret = w_sendto(sn, &buf[sentsize], (size - sentsize), multicast_ip, multicast_port); // 210520
                    //ret = sendto(sn, (buf + sentsize), (size - sentsize), multicast_ip, multicast_port);
                    //ret = sendto(sn, (buf + sentsize), (size - sentsize), destip, destport); // send the received data
                    if(ret < 0)
                    {
                    #ifdef _MULTICAST_DEBUG_
                        PRINTF_NET("%d: sendto error. %ld\r\n", sn, ret);
                    #endif
                        return ret;
                    }
                    sentsize += ret; // Don't care SOCKERR_BUSY, because it is zero.
                }

            #ifdef _MULTICAST_DEBUG_ // 210520_1
                PRINTF_NET("<Multicast Send, %ld>\r\n", sentsize);
                //HEXA_View_new((uint8_t *)"Multicast Send", buf, sentsize, 32);
            #endif
            }
            break;

        case SOCK_CLOSED:
        //#ifdef _MULTICAST_DEBUG_
        //    PRINTF_NET("%d:Multicast Loopback start\r\n", sn);
        //#endif

            setSn_DIPR(sn, multicast_ip);
            setSn_DPORT(sn, multicast_port);

            ret = w_socket(sn, Sn_MR_UDP, port, Sn_MR_MULTI); // 210506
            if (ret != sn) {
                return ret;
            }
        #ifdef _MULTICAST_DEBUG_
            //PRINTF_NET("> Sn_MR(%d) = 0x%04X\r\n", sn, getSn_MR(sn));

            PRINTF_NET("UDP Multicast Socket %d Opened\r\n", sn);
            PRINTF_NET(" Multicast Group IP   : %d.%d.%d.%d\r\n", multicast_ip[0], multicast_ip[1], multicast_ip[2], multicast_ip[3]);
            PRINTF_NET(" Multicast Group Port : %d\r\n", multicast_port);
        #endif
            break;

        default :
            break;
    }
    return 1;
}

#if 0 // 210513 disable
int32_t multicast_recv(uint8_t sn, uint8_t* buf, uint8_t* multicast_ip, uint16_t multicast_port)
{
    int32_t ret;
    uint16_t size, port = 3000;
    uint8_t destip[4];
    uint16_t destport;
#ifdef _MULTICAST_DEBUG_ // 210429_1
    int i;
#endif

    switch(getSn_SR(sn))
    {
        case SOCK_UDP :
            size = getSn_RX_RSR(sn); // 210429_1
            if (size > 0u)
            //if((size = getSn_RX_RSR(sn)) > 0)
            {
                if(size > TRDP_ETH_DATA_BUF_SIZE) { size = TRDP_ETH_DATA_BUF_SIZE; }
                ret = recvfrom(sn, buf, size, destip, (uint16_t*)&destport);
                if(ret <= 0)
                {
                #ifdef _MULTICAST_DEBUG_
                    PRINTF_NET("%d: recvfrom error. %ld\r\n", sn, ret);
                #endif
                    return ret;
                }
                size = (uint16_t)ret;
            #ifdef _MULTICAST_DEBUG_
                PRINTF_NET("\r\nrecv size : %d\r\n", size);
                for(i = 0; i < size; i++) {
            	    PRINTF_NET("%c", buf[i]);
                }
                PRINTF_NET("\r\n");
            #endif
            }
            break;

        case SOCK_CLOSED:
        #ifdef _MULTICAST_DEBUG_
            PRINTF_NET("%d:Multicast Recv start\r\n", sn);
        #endif
            setSn_DIPR(sn, multicast_ip);
            setSn_DPORT(sn, multicast_port);
            ret = w_socket(sn, Sn_MR_UDP, port, Sn_MR_MULTI); // 210429_1
            if (ret != sn) {
            //if((ret = w_socket(sn, Sn_MR_UDP, port, Sn_MR_MULTI)) != sn) {
                return ret;
            }
        #ifdef _MULTICAST_DEBUG_
            PRINTF_NET("UDP Multicast Socket %d Opened\r\n", sn);
            PRINTF_NET(" Multicast Group IP   : %d.%d.%d.%d\r\n", multicast_ip[0], multicast_ip[1], multicast_ip[2], multicast_ip[3]);
            PRINTF_NET(" Multicast Group Port : %d\r\n", multicast_port);
        #endif
            break;

        default :
            break;
    }
    return 1;
}
#endif
#endif // _USE_MULTICAST_LOOPBACK

