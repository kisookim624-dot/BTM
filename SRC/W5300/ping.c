/*
 * File : ping.c
 * Reference : w5500_apc_ipraw_v110.zip
 */
#include "project_def.h"
#if (_USE_PING)
//#include "osObjects.h"                      // RTOS object definitions
#include "app_os_objects.h"
#include "ping.h"
#include "Project.h"
#include <stdio.h>
#include <string.h>

PINGMSGR PingRequest; // Variable for Ping Request
PINGMSGR PingReply;	  // Variable for Ping Reply

uint16_t RandomID     = 0x1234;
uint16_t RandomSeqNum = 0x4321;

uint8_t ping_reply_received = 0; 
uint8_t req = 0;
uint8_t rep = 0;

uint16_t htons( uint16_t hostshort);
uint8_t ping_request(uint8_t s, uint8_t *addr);
uint8_t ping_reply(uint8_t s,  uint8_t *addr, uint16_t rlen);
uint16_t checksum(uint8_t * dat_buf, uint16_t len);
static void wait_1ms(unsigned int cnt); // 210520


uint8_t ping_auto(uint8_t s, uint8_t *addr)
{
    uint8_t i, ret, cnt = 0;
    uint32_t len = 0;

    for(i = 0; i <= 3u; i++) {
        switch(getSn_SR(s))
        {
            case SOCK_CLOSED:
                w_close(s); // close the SOCKET

            #if defined (DEBUG)
                PRINTF_NET("\n> Ping Test Start !\r\n");
            #endif

            // Step 1. OPEN
                /* set ICMP Protocol */
                IINCHIP_WRITE(Sn_PROTOR(s), IPPROTO_ICMP); // set ICMP Protocol // 210521, W5300
                //IINCHIP_WRITE(Sn_PROTO(s), IPPROTO_ICMP);

                if(w_socket(s, Sn_MR_IPRAW, 3000, 0) != s) { // open the SOCKET with IPRAW mode, if fail then Error
                #if defined (DEBUG)
                    PRINTF_NET("\r\n socket %d fail r\n", s);
                #endif

                //#ifdef PING_DEBUG
					return SOCKET_ERROR;
                //#endif
				}

		        /* Check socket register */
				while(getSn_SR(s) != SOCK_IPRAW) { ; }

                wait_1ms(1000); // wait 1000ms
                wait_1ms(1000); // wait 1000ms
                break;

			case SOCK_IPRAW:
    			ping_request(s, addr);
    			req++;

    			while(1){
                // Step 3. RECEIVE
                    len = getSn_RX_RSR(s); // 210520
                    if (len > 0u)
    				//if ( (len = getSn_RX_RSR(s) ) > 0)
    				{
    					ping_reply(s, addr, (uint16_t)len);
    					rep++;
    					break;
    				}
    				else if(cnt > 100u)
    				{
                    #if defined (DEBUG)
    					PRINTF_NET( "Request Time out.\r\n");
                    #endif
    					cnt = 0;
    					break;
    				}
    				else
    				{
    					cnt++;
    					wait_1ms(50); // wait 50ms
    			    }
    	            // wait_time for 2 seconds, Break on fail
    			}
    			break;

			default:
				break;
		}

    //#ifdef PING_DEBUG
		if(req >= 3u)
	   	{
        // Step 4. CLOSE
            w_close(s); // close the SOCKET // 210525, IPRAW socket 이 필요하지 않을 경우 사용하면 됨

        #if defined (DEBUG)
	  		PRINTF_NET("> Ping Request = %d, PING_Reply = %d\r\n", req, rep);
        #endif

	  		if(rep == req) {
                ret = (uint8_t)SUCCESS;

            #if defined (DEBUG)
                PRINTF_NET("   --------- PING TEST OK ---------\r\n\n");
            #endif
            }
	  		else {
                ret = (uint8_t)REPLY_ERROR;

            #if defined (DEBUG)
                PRINTF_NET("   --------- PING TEST NG ---------\r\n\n");
            #endif
            }
            req = 0;
            rep = 0;
            return ret;
	  	}
    //#endif
	}
}

uint8_t ping_count(uint8_t s, uint16_t pCount, uint8_t *addr)
{
    uint8_t i, ret, cnt = 0;
    uint32_t rlen;

    for (i = 0; i <= (uint8_t)pCount; i++) {
        /* Output count number */
    #if defined (DEBUG)
        if (i > 0u) {
            PRINTF_NET( "No. %d\r\n", i);
        }
    #endif

        switch(getSn_SR(s))
        {
            case SOCK_CLOSED:
                w_close(s); // close the SOCKET
				                                                  
                /* Create Socket */  
                IINCHIP_WRITE(Sn_PROTOR(s), IPPROTO_ICMP); // set ICMP Protocol // 210521, W5300
                //IINCHIP_WRITE(Sn_PROTO(s), IPPROTO_ICMP);

                if(w_socket(s, Sn_MR_IPRAW, 3000, 0) != s){ // open the SOCKET with IPRAW mode, if fail then Error
                #if defined (DEBUG)
                    PRINTF_NET("\r\n socket %d fail r\n", s);
                #endif

                //#ifdef PING_DEBUG
                    return SOCKET_ERROR;
                //#endif
                }

                /* Check socket register */
                while(getSn_SR(s) != SOCK_IPRAW) { ; }

                wait_1ms(1000); // wait 1000ms
                wait_1ms(1000); // wait 1000ms
                break;

            case SOCK_IPRAW:
                ping_request(s, addr);
                req++;

                while(1){
                    rlen = getSn_RX_RSR(s);
                    if (rlen > 0u) {
                    //if ( (rlen = getSn_RX_RSR(s) ) > 0){
                        ping_reply(s, addr, (uint16_t)rlen);
                        rep++;
                        if (ping_reply_received == 1u) { break; }
                    }

                    /* wait_time for 2 seconds, Break on fail*/
                    if (cnt > 100u) {
                    #if defined (DEBUG)
                        PRINTF_NET("Request Time out.\r\n");
                    #endif
                        cnt = 0;
                        break;

                    }else { 
                        cnt++; 	
                        wait_1ms(50); // wait 50ms
                    }
                }
				break;

           default:		
               break;
        }

    //#ifdef PING_DEBUG
        if(req >= pCount)
        {
            w_close(s); // close the SOCKET // 210525, ADS 장치에서 ping test 후 pc 에서 ping test 시 응답 이슈

        #if defined (DEBUG)
            PRINTF_NET("> Ping Request = %d, PING_Reply = %d\r\n", req, rep);
        #endif

            if(rep == req) {
                ret = (uint8_t)SUCCESS;

            #if defined (DEBUG)
                PRINTF_NET("   --------- PING TEST OK ---------\r\n\n");
            #endif
            }
            else {
                ret = (uint8_t)REPLY_ERROR;

            #if defined (DEBUG)
                PRINTF_NET("   --------- PING TEST NG ---------\r\n\n");
            #endif
            }

            req = 0;
            rep = 0;
            return ret;
        }
    //#endif
    }
}


uint8_t ping_request(uint8_t s, uint8_t *addr)
{
    uint16_t i;
    int send_result;

    //Initailize flag for ping reply
    ping_reply_received = 0;

    /* make header of the ping-request  */
    PingRequest.Type   = PING_REQUEST;          // Ping-Request
    PingRequest.Code   = CODE_ZERO;             // Always '0'
    PingRequest.ID     = htons(RandomID++);     // set ping-request's ID to random integer value
    PingRequest.SeqNum = htons(RandomSeqNum++); // set ping-request's sequence number to ramdom integer value

	/* Fill in Data[]  as size of BIF_LEN (Default = 32)*/
  	for(i = 0 ; i < (uint16_t)BUF_LEN; i++) {
		PingRequest.Data[i] = (uint8_t)(i % 8u); //'0'~'8' number into ping-request's data
	}

//    PRINTF_NET("\r\n");
//    for (i = 0; i < BUF_LEN; i++) {
//        PRINTF_NET("%X ", PingRequest.Data[i]);
//    }
//    PRINTF_NET("=========================\r\n");

    /* Do checksum of Ping Request */
	PingRequest.CheckSum = 0;		            // value of checksum before calucating checksum of ping-request packet
	PingRequest.CheckSum = htons(checksum((uint8_t*)&PingRequest, sizeof(PingRequest))); // Calculate checksum

// Step 2. SEND
    /* sendto ping_request to destination */
    send_result = w_sendto(s, (uint8_t *)&PingRequest, sizeof(PingRequest), addr, 3000);

#if defined (DEBUG)
    if (send_result == 0) { // Send Ping-Request to the specified peer.
        PRINTF_NET("\r\n Fail to send ping-reply packet\r\n");
	}else{
        /* sendto ping_request to destination */
        //HEXA_View_new((uint8_t *)"Ping Request", (uint8_t *)&PingRequest, sizeof(PingRequest), 32); // 210525
        PRINTF_NET(" Send Ping Request to Destination IP:%d.%d.%d.%d,", addr[0], addr[1], addr[2], addr[3]);
        PRINTF_NET("  ID:%X, SeqNum:%X, CheckSum:%X\r\n", htons(PingRequest.ID), htons(PingRequest.SeqNum), htons(PingRequest.CheckSum));
	}
#endif

	return 0;
} // ping request


uint8_t ping_reply(uint8_t s, uint8_t *addr, uint16_t rlen)
{
    uint16_t tmp_checksum;
    uint16_t len;
    uint16_t i;
    uint8_t data_buf_[128];
    uint16_t port = 3000;
    //PINGMSGR PingReply;

    /* receive data from a destination */
    len = w_recvfrom(s, (uint8_t *)data_buf_, rlen, addr, &port);

    if(data_buf_[0] == (uint8_t)PING_REPLY) {
        PingReply.Type     = data_buf_[0];
        PingReply.Code     = data_buf_[1];
        PingReply.CheckSum = ((uint16_t)data_buf_[3] << 8) + (uint16_t)data_buf_[2];
        PingReply.ID       = ((uint16_t)data_buf_[5] << 8) + (uint16_t)data_buf_[4];
        PingReply.SeqNum   = ((uint16_t)data_buf_[7] << 8) + (uint16_t)data_buf_[6];

        for(i = 0; i < (len - 8u); i++)
        {
            PingReply.Data[i] = data_buf_[8u + i];
        }

        /* check Checksum of Ping Reply */
        tmp_checksum = ~checksum((uint8_t *)&data_buf_, len); // 210520
        //tmp_checksum = ~checksum(&data_buf,len);

    #if defined (DEBUG)
        if(tmp_checksum != (uint16_t)0xffff) {
            //HEXA_View_new((uint8_t *)"Ping Reply", (uint8_t *)&PingReply, sizeof(PingReply), 32); // 210525
            PRINTF_NET(" Reply from IP:%d.%d.%d.%d, ID:%X, SeqNum:%X, data size: %d bytes\r\n",
                addr[0], addr[1], addr[2], addr[3], htons(PingReply.ID), htons(PingReply.SeqNum), (rlen + 6u));
            PRINTF_NET("\r\n");
            //PRINTF_NET(" tmp_checksum = %X\r\n", tmp_checksum);
        }
        else{
            /* Output the Destination IP and the size of the Ping Reply Message */
            PRINTF_NET(" Reply from IP:%d.%d.%d.%d, ID:%X, SeqNum:%X, data size: %d bytes\r\n",
                addr[0], addr[1], addr[2], addr[3], htons(PingReply.ID), htons(PingReply.SeqNum), (rlen + 6u));
            PRINTF_NET("\r\n");

            /*  SET ping_reply_receiver to '1' and go out the while_loop (waitting for ping reply)*/
            //ping_reply_received = 1; // 210521 move, ping_count()
        }
    #endif
        ping_reply_received = 1; // 210521 move, ping_count()
    }
    else if(data_buf_[0] == (uint8_t)PING_REQUEST){
        PingReply.Code     = data_buf_[1];
        PingReply.Type     = data_buf_[2];
        PingReply.CheckSum = ((uint16_t)data_buf_[3] << 8) + (uint16_t)data_buf_[2];
        PingReply.ID       = ((uint16_t)data_buf_[5] << 8) + (uint16_t)data_buf_[4];
        PingReply.SeqNum   = ((uint16_t)data_buf_[7] << 8) + (uint16_t)data_buf_[6];

        for(i = 0; i < (len - 8u); i++)
        {
            PingReply.Data[i] = data_buf_[8u + i];
        }
        /* check Checksum of Ping Reply */
        tmp_checksum = PingReply.CheckSum;
        PingReply.CheckSum = 0;
        PingReply.CheckSum = htons(checksum((uint8_t *)&PingReply, len)); // 210520
        //PingReply.CheckSum = htons(checksum(&PingReply,len));

    #if defined (DEBUG)
        if(tmp_checksum != PingReply.CheckSum){
            PRINTF_NET("\n CheckSum is incorrect %X shold be %X\n", tmp_checksum, htons(PingReply.CheckSum));
        }
        //else{
            //printf( "\r\n Checksum is correct  \r\n") ;					
        //}

        /*  Output the Destination IP and the size of the Ping Reply Message*/
        PRINTF_NET(" Request from %d.%d.%d.%d  ID:%X SeqNum:%X  :data size %d bytes\r\n",
            addr[0], addr[1], addr[2], addr[3], PingReply.ID, PingReply.SeqNum, (rlen + 6u));
    #endif

        /*  SET ping_reply_receiver to '1' and go out the while_loop (waitting for ping reply)*/		   
        ping_reply_received = 1;
    }
#if defined (DEBUG)
    else{      
        PRINTF_NET(" Unkonwn msg.\n");
    }
#endif

    return 0;
}// ping_reply


uint16_t checksum(uint8_t * dat_buf, uint16_t len)
{
    uint16_t sum, tsum, i, j;
    uint32_t lsum;

    j = len >> 1;
    lsum = 0;
    tsum = 0;

    for (i = 0; i < j; i++)
    {
        tsum = dat_buf[i * 2u];
        tsum = tsum << 8;
        tsum += dat_buf[(i * 2u) + 1u];
        lsum += tsum;
    }
    if ((len % 2u) != 0u)
    //if (len % 2u)
    {
        tsum = dat_buf[i * 2u];
        lsum += ((uint32_t)tsum << 8);
    }
    sum = (uint16_t)lsum;
    sum = ~(sum + (uint16_t)(lsum >> 16));

    return sum;
}

uint16_t htons( uint16_t hostshort)
{
#if 1
//#ifdef LITTLE_ENDIAN
	uint16_t netshort=0;
	netshort = (hostshort & 0xFF) << 8;

	netshort |= ((hostshort >> 8)& 0xFF);
	return netshort;
#else
	return hostshort;
#endif
}

/*****************************************************************************************
	Function name: wait_1us
	Input		:	cnt; Delay duration = cnt * 1u seconds
	Output	:	non
	Description
	: A delay function for waiting cnt*1u second.
*****************************************************************************************/
/*
void wait_1us(unsigned int cnt)
{
	unsigned int i;

	for(i = 0; i<cnt; i++) {

		}
}
*/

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



#endif // _USE_PING
