/**
  ******************************************************************************
  * @file    Memory.c 
  * @author  Keun-Tae, Park
  * @email	 pgt@csin.kr
  * @version V0.1
  * @date    23-OCT-2013
  * @brief   Memory Library body
  ******************************************************************************
  * @attention
  *		V0.1		initial version
  *
  * <h2><center>&copy; COPYRIGHT 2013 CSIN TECH</center></h2>
  ******************************************************************************
  */ 

/* ------------------------------- Includes ----------------------------------*/
#include "project_def.h"
#include "MemLib.h"
/* Debug Includes ------------------------------------------------------------*/
/* Debug Includes End --------------------------------------------------------*/

/* ------------------------------- Includes End ------------------------------*/


/* ------------------------------- Private typedef ---------------------------*/
/* ------------------------------- Private typedef End -----------------------*/


/* ------------------------------- Private define ----------------------------*/
/* ------------------------------- Private define End ------------------------*/


/* ------------------------------- Private macro -----------------------------*/
/* ------------------------------- Private macro End -------------------------*/


/* ------------------------------- Private variables -------------------------*/
/* ------------------------------- Private variables End ---------------------*/

					
/* ------------------------------- Public variables --------------------------*/
/* ------------------------------- Public variables End ----------------------*/


/* ------------------------------- Private function prototypes ---------------*/
/* ------------------------------- Private function prototypes End -----------*/


/* ------------------------------- Public functions --------------------------*/

/*---------------------------------------------------------------------------
|  FUNCTIONS  : Memory08_Copy
|  BRIEF      : 주어진 크기만큼 원시 메모리의 내용을 목적 메모리로 복사한다.
|  PARAMETERS : 목적 메모리, 원시 메모리, 크기
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Memory08_Copy(DATA08 dst[], DATA08 src[], SIZE32 size)
{
	SIZE32	idx = 0U;

	for(idx = 0U; idx < size; ++idx)
	{
		dst[idx] = src[idx];
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Memory08_Copy_TillZero
|  BRIEF      : 원시 메모리의 내용을 '\0'이 나올때까지 목적 메모리로 복사한다.
|  PARAMETERS : 목적 메모리, 원시 메모리
|  RETURNS    : 원시 메모리 주소
+----------------------------------------------------------------------------*/
DATA32 Memory08_Copy_TillZero(DATA08 szDst[], DATA08 szSrc[])
{
	IDX32	idxSrc = 0U;
	IDX32	idxDst = 0U;
	uint8_t tmpAscii = (uint8_t)'\0';

	//while(szSrc[idxSrc] != '\0')
	while(szSrc[idxSrc] != tmpAscii)
	{
		szDst[idxDst] = szSrc[idxSrc];
		idxSrc++;
		idxDst++;
	}
	
	return (DATA32)idxSrc;
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Memory08_Copy_TillZero
|  BRIEF      : 목적 메모리의 내용을 주어진 값으로 주어진 크기만큼 입력한다.
|  PARAMETERS : 목적 메모리, 값, 크기
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Memory08_Set(DATA08 dst[], INTG32 value, SIZE32 size)
{
	IDX32	idx;
	DATA08	value08 = (DATA08)value;

	for(idx = 0U; idx < size; idx++)
	{
		dst[idx] = value08;
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Memory08_Cmpr
|  BRIEF      : 목적 메모리와 원시 메모리의 내용을 주어진 크기만큼 비교한다.
|  PARAMETERS : 목적 메모리, 원시 메모리, 크기
|  RETURNS    : 목적 메모리가 크면 양수, 원시 메모리가 크면 음수, 같으면 0
+----------------------------------------------------------------------------*/
INTG32 Memory08_Cmpr(DATA08 dst[], DATA08 src[], SIZE32 size)
{
	INTG32 ret = 0;
	SIZE32	idx;

	for(idx = 0U; idx < size; idx++)
	{
		if(dst[idx] != src[idx])
		{
			ret = ((INTG32)dst[idx] - (INTG32)src[idx]);
			break;
		}
	}

	return ret;
}
void BUF_InitParam(sRingBufParm *SetBuf,DATA08 *buf,CNT32 len)
{
	DATA32 i = 0u;

	SetBuf->DataBufp = buf;
	SetBuf->BufLen = 0u;

	for(i = 0u;i < SetBuf->BufLen ; i++ )
	{
		SetBuf->DataBufp[i] = 0u;
	}

	SetBuf->GetTout = 0u; 
	SetBuf->WrIdx = 0u;
	SetBuf->RdIdx = 0u;
}

void BUF_InitCount(sRingBufParm *SetBuf)
{
	DATA32 i = 0u;

	for(i = 0u;i < SetBuf->BufLen ; i++ )
	{
		SetBuf->DataBufp[i] = 0u;
	}

	SetBuf->GetTout = 0u; 
	SetBuf->WrIdx = 0u;
	SetBuf->RdIdx = 0u;

	SetBuf->WrCnt = 0u;
	SetBuf->WrBusy = 0u;
	
}


DATA32 BUF_GetData(sRingBufParm *GetBuf,uint8_t *one_byte)
{
	uint32_t ret = 1U;
	
	if(GetBuf->RdIdx == GetBuf->WrIdx)
	{
		ret = 0U;
	}

	if(ret == 1U)
	{
		*one_byte = GetBuf->DataBufp[GetBuf->RdIdx];

		if(GetBuf->WrCnt > 0u)
		{
			GetBuf->WrCnt--;
		}
		
		GetBuf->RdIdx++;
		
		if( GetBuf->RdIdx >= GetBuf->BufLen)
		{
			GetBuf->RdIdx = 0u;
		}
	}

	return ret;
}


DATA32 BUF_SetData(sRingBufParm *SetBuf,DATA08 one_byte, DATA08 tout_ms)
{
	uint32_t ret = 1U;
	uint32_t idx = 0u;

	if((SetBuf->WrIdx + 1U) >= SetBuf->BufLen)
	{
		idx	= 0;
	}
	else
	{
		idx = SetBuf->WrIdx + 1U;
	}

	if((idx == SetBuf->RdIdx) && (SetBuf->WrCnt > 0u))
	{
#ifdef RING_BUFF_DISABLE
		BUF_InitCount(SetBuf);
#endif
		ret = 0U;
	}

	if(ret == 1U)
	{
		SetBuf->WrBusy = 0u;

		SetBuf->GetTout = tout_ms; 
		SetBuf->DataBufp[SetBuf->WrIdx] = one_byte;
		SetBuf->WrCnt++;
		SetBuf->WrBusy = 1u;
		SetBuf->WrIdx++;	
		
		if( SetBuf->WrIdx >= SetBuf->BufLen)
		{
			SetBuf->WrIdx = 0u;
		}
		SetBuf->WrBusy = 0u;
	}

	return ret;
}

DATA08 BUF_CalTimeOut(sRingBufParm *SetBuf)
{
	uint8_t ret = 0U;
	
	if(SetBuf->GetTout > 0u)
	{
		(SetBuf->GetTout)--;
		if(  SetBuf->GetTout == 0u )
		{
			ret = 1U;
		}
	}

	return ret;
}

DATA32
BIT_Reverse32(DATA32 data)
{
	data = (((data & 0xAAAAAAAAU) >> 1U) | ((data & 0x55555555U) << 1U));
	data = (((data & 0xCCCCCCCCU) >> 2U) | ((data & 0x33333333U) << 2U));
	data = (((data & 0xF0F0F0F0U) >> 4U) | ((data & 0x0F0F0F0FU) << 4U));
	data = (((data & 0xFF00FF00U) >> 8U) | ((data & 0x00FF00FFU) << 8U));
	
	return ((data >> 16U) | (data << 16U));
}


DATA16
BYTE_Reverse16(DATA16 data)
{
    DATA16 ret = 0;

    ret |= ((data & 0xff00U) >> 8);
    ret |= ((data & 0x00ffU)<<8);

	return ret;
}
void HEXA_View_new(uint8_t name[], uint8_t* buf, uint16_t size, uint16_t lineFeed) // 210520_1
{
    uint16_t idx;
    uint16_t cntOfLineFeed = lineFeed;

    mprintf("\r\n<%s, %ld>\r\n", name, size);
    mprintf(" NUM    ");
    for (idx = 0; idx < lineFeed; idx++)
    {
        mprintf("%2d ", idx);
    }
    mprintf("\r\n");

    mprintf("%05d : ", 0);

    for (idx = 0; idx < size; idx++)
    {
        if (cntOfLineFeed == 0U)
        {
            cntOfLineFeed = lineFeed;
            mprintf("\n%05d : ", idx);
        }
        mprintf("%02X ", buf[idx]);
        cntOfLineFeed--;
    }
    mprintf("\n");
}

/* ------------------------------- Public functions End ----------------------*/


/* ------------------------------- Private functions -------------------------*/
/* ------------------------------- Private functions End ---------------------*/


#ifdef DEBUG

/* Debug function prototypes -------------------------------------------------*/
/* Debug function prototypes End ---------------------------------------------*/


/* Debug variables -----------------------------------------------------------*/
/* Debug variables End -------------------------------------------------------*/


/* Debug functions -----------------------------------------------------------*/
/* Debug functions End -------------------------------------------------------*/
#endif

/******************* (C) COPYRIGHT 2013 CSIN TECH  *****END OF FILE****/



