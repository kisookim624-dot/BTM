/**
  ******************************************************************************
  * @file    APP_Spi.c 
  * @author  Ki Soo, Kim
  * @email	 kskim@csin.kr
  * @version V0.1
  * @date    9-Sep-2025
  * @brief   Spi Com App APP
  ******************************************************************************
  * @attention
  *		V0.1		initial version
  *
  ******************************************************************************
  */
/************************************************ Include Start ***********************************************/
#include "main.h"
#include "BSP_Spi.h"
#include "APP_Spi.h"
#include "APP_Can.h"
#include "StrLib.h"
#include "UsrCmdlnp.h"
#include "APP_I2c.h"
#include "MemLib.h"
#include "rbuff.h"
#include "Crc.h"
#include "msg.h"
/************************************************ Include End ***********************************************/

/************************************************ Variable Start ***********************************************/
static uint8_t Spi_Verify(uint8_t pVal[], uint8_t spi_ch);
static uint8_t Balise_OverLap_Check(uint8_t pVal[], uint8_t chk[]);
/************************************************ Variable End ***********************************************/

/************************************************ Functions Start ***********************************************/

/************************************************ APP SPI Logic Start ***********************************************/
#if 0
/*---------------------------------------------------------------------------
|  FUNCTIONS  : SPARE_SPI1_Task
|  BRIEF      : Spare SPI Task(SPI CH1)
|  PARAMETERS : *arg
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void SPARE_SPI1_Task(void *arg)
{

}
#endif

/*---------------------------------------------------------------------------
|  FUNCTIONS  : TRM_TO_COM_SPI_Task
|  BRIEF      : TRM(FPGA DEC#A) -> COM SPI Task(SPI CH2, Slave)
|  PARAMETERS : *arg
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void TRM_TO_COM_SPI2_Task(void *arg)
{
	uint32_t evt;
	uint8_t spi_buf[256] = {0,};	
	uint8_t balise_chk_buf[116] = {0,};
	uint8_t rx_verify = 0;	
	uint8_t overlap_check = SPI_TO_CAN_SEND;

	UNUSED(arg);
	osDelay(RTX_DELAY(200U));

	for(;;)
	{
		
		evt = osEventFlagsWait(spi_evtHandle, SPI_CH2_EVT, osFlagsWaitAny, osWaitForever);
		if(evt == osFlagsErrorUnknown)
		{

		}
		else if (evt == osFlagsErrorTimeout)
		{

		}
		
		else if (evt == osFlagsErrorResource)
		{

		}
		else if (evt == osFlagsErrorParameter)
		{
		}
		else
		{
			if(EVENT_CHECK(evt, SPI_CH2_EVT))
			{
				memset(spi_buf, 0U, 256U);
				memcpy(spi_buf, rx_spi_2_rx_buf, SPI_TOTAL_SIZE);

				/* 순환 DMA는 곧바로 다음 프레임을 같은 버퍼에 덮어 씌우기 때문에 지우다 겹치면 데이터 깨진다. */
//				memset(rx_spi_2_rx_buf, 0U, 256U);

				rx_verify = Spi_Verify(spi_buf, SPI_CH2);
				if(rx_verify == SPI_PKT_SUCCESS)
				{
					/* 발리스 데이터 수신 시 */
					if((spi_buf[1] == TELEGRAM_LONG) || (spi_buf[1] == TELEGRAM_SHORT))
					{
						
//						PRINTF_BALISE_DBG("Telegram Data Check..\n");
						/* 발리스 데이터 수신 시  중복 텔레그램 데이터 확인 */
						overlap_check = Balise_OverLap_Check(spi_buf, balise_chk_buf);
						
						if(overlap_check == SPI_TO_CAN_SEND)
						{
							PRINTF_SPI_DBG("[%s]SPI_TD_SEND\n",(spi_buf[1] == TELEGRAM_LONG) ? "LONG" : "SHORT");
						}
						else
						{
							PRINTF_SPI_DBG("BOL\n");
						}
					}
					else
					{
						/* 발리스 데이터 수신이 끝날시 Check Buffer Clear */
						memset(balise_chk_buf, 0U, 116U);	
						overlap_check = SPI_TO_CAN_SEND;
						PRINTF_SPI_DBG("SPI_ND\n");
					}
					
					/* 텔레그램 데이터가 다를 경우 CAN으로 올리는 데이터 업데이트 */
					if(overlap_check == SPI_TO_CAN_SEND)
					{
						/* TRM Rcv Data -> ATP Can Tx Data */
						Spi_To_Can_MSG_Put(spi_buf);
					}
					I2C_LED_ON_OFF_Timer(I2C_LOC1, I2C_SPI2_RX, 30);
				}
				/* debugging */
				PRINTF_SPI_RX("[%d]<SPI2 RX>\n", HAL_GetTick());
//				PRINTF_SPI_DBG("s2 %d\n", HAL_GetTick());
				HEXA_VIEW_SPI_RX((uint8_t *)&spi_buf, SPI_TOTAL_SIZE, 8);

			}
		}
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : TRM_TO_COM_SPI_Task
|  BRIEF      : TRM(FPGA DEC#B) -> COM SPI Task(SPI CH4, Slave)
|  PARAMETERS : *arg
|  RETURNS    : None
|  NOTES	  : FPGA #B 수신 받을 필요 없기 떄문에 미사용
+----------------------------------------------------------------------------*/
void TRM_TO_COM_SPI4_Task(void *arg)
{
#if 0
	uint32_t evt;
	uint8_t spi_buf[256] = {0,};
	uint8_t rx_verify = 0;
	
	UNUSED(arg);
	osDelay(RTX_DELAY(200U));

	for(;;)
	{
		evt = osEventFlagsWait(spi_evtHandle, SPI_CH4_EVT, osFlagsWaitAny, osWaitForever);
		if(evt == osFlagsErrorUnknown)
		{
		}
		else if (evt == osFlagsErrorTimeout)
		{
		}
		else if (evt == osFlagsErrorResource)
		{
		}
		else if (evt == osFlagsErrorParameter)
		{	
		}
		else
		{
			if(EVENT_CHECK(evt, SPI_CH4_EVT))
			{

				memset(spi_buf, 0U, 256U);
				memcpy(spi_buf, rx_spi_4_rx_buf, SPI_TOTAL_SIZE);
				
				rx_verify = Spi_Verify(spi_buf, SPI_CH4);

				if(rx_verify == SPI_PKT_SUCCESS)
				{
					I2C_LED_ON_OFF_Timer(I2C_LOC2, I2C_SPI4_RX, 30);

	//				Spi_To_Can2_MSG_Put(spi_buf);
				}
				/* debugging */
				PRINTF_SPI_RX("[%d]<SPI4 RX>\n", HAL_GetTick());
//				PRINTF_SPI_DBG("s4 %d\n", HAL_GetTick());
				HEXA_VIEW_SPI_RX((uint8_t *)&spi_buf, SPI_TOTAL_SIZE, 8);

			}
		}
	}
	
#endif	
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Spi_Verify
|  BRIEF      : SPI Verify Function
|  PARAMETERS : pVal[], spi_ch
|  RETURNS    : None
+----------------------------------------------------------------------------*/
uint8_t Spi_Verify(uint8_t pVal[], uint8_t spi_ch)
{
	static uint8_t seq[SPI_CH_TOTAL] = {0,};
	uint32_t calc_crc = 0;
	uint32_t rcv_crc = 0;
	uint8_t verfity = SPI_PKT_SUCCESS;
	
	/* Sequence Check */		
	if(seq[spi_ch] != pVal[0])
	{	
		PRINTF_ERROR("[SPI%d RX]Seq Error -> Calc -> %d Recv -> %d\n", (spi_ch == 0) ? 2 : 4, seq[spi_ch], pVal[0]);
		verfity = SPI_PKT_FAIL;
		seq[spi_ch] = pVal[0];
	}	
	seq[spi_ch] = (seq[spi_ch] < SEQ_MAX) ? (seq[spi_ch] + 1) : (SEQ_MIN);
	
	/* CRC Check */
	memcpy(&rcv_crc, &pVal[SPI_TOTAL_SIZE - 4U], 4U);
	calc_crc =  CalculateCRC32(&pVal[0], (SPI_TOTAL_SIZE - 4U));
	calc_crc =  BYTE_Reverse32(calc_crc);

	if(rcv_crc != calc_crc)	/* CRC 일치하지 않을경우.. */
	{
		verfity = SPI_PKT_FAIL;
		PRINTF_ERROR("[SPI%d RX] Cal = %08x Recv = %08x\n", (spi_ch == 0) ? 2 : 4, calc_crc, rcv_crc);
	}

	return verfity;
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Balise_OverLap_Check
|  BRIEF      : 발리스 수신 시, 같은데이터는 확인하여 버릴수 있도록 Setting 하는 함수
|  PARAMETERS : pVal[], chk[]
|  RETURNS    : None
+----------------------------------------------------------------------------*/
uint8_t Balise_OverLap_Check(uint8_t pVal[], uint8_t chk[])
{
#if 1
	uint8_t overlap_check = SPI_TO_CAN_NOSEND;
	const size_t offset = 8, total = SPI_TOTAL_SIZE - 4, len = total - offset; /* size -> 104 */

	/* 포인터 유효성 방어 로직 */
	if(!pVal || !chk)
	{
		PRINTF_SPI_DBG("no-p..\n");
		overlap_check  = SPI_TO_CAN_NOSEND;
	}
	else
	{
		/* 데이터 변경유무 판단 */
		if(memcmp(chk + offset, pVal + offset, len) != 0)
		{
			/* Check Buffer 갱신 -> 중복 데이터 넘김, 다른데이터 갱신 */
		 	memmove(chk + offset, pVal + offset, len);
			overlap_check = SPI_TO_CAN_SEND;
			PRINTF_SPI_DBG("overrap....\n");
		}
	}
	
#else
	uint8_t overlap_check = SPI_TO_CAN_NOSEND;
	uint8_t idx = 0;
	
	/* 수신받은 발리스 데이터가 같은지 확인.. */
	for(idx = 8; idx < 112; idx++)
	{
		if(chk[idx] != pVal[idx])
		{
			memcpy(&chk[8], &pVal[8], 104);
			overlap_check = SPI_TO_CAN_SEND;
			break;
		}
		else
		{
			continue;
		}
	}
#endif	
	return overlap_check;
}
/************************************************ APP SPI Logic End ***********************************************/


